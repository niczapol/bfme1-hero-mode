#pragma once
#include <algorithm>
#include <cmath>
#include "hero_math.h"

// Third-person camera collision and distance limits.
namespace hero_camera_arm {
constexpr float no_hit = 2.0f;
// Sweep a cube along the path from focus to eye. Test the triangle normal,
// cube axes and edge cross products. Project in double precision so that
// contacts near distant parts of the map retain their clearance.
inline float triangle_contact(hero::Vec3 from, hero::Vec3 to, hero::Vec3 a, hero::Vec3 b,
                              hero::Vec3 c, float padding) {
    struct D {
        double x, y, z;
    };
    auto sub = [](hero::Vec3 p, hero::Vec3 q) {
        return D{double(p.x) - q.x, double(p.y) - q.y, double(p.z) - q.z};
    };
    auto cross = [](D p, D q) {
        return D{p.y * q.z - p.z * q.y, p.z * q.x - p.x * q.z, p.x * q.y - p.y * q.x};
    };
    auto dot = [](D p, D q) { return p.x * q.x + p.y * q.y + p.z * q.z; };
    const D edges[] = {sub(b, a), sub(c, b), sub(a, c)}, unit[] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    const D points[] = {sub(a, from), sub(b, from), sub(c, from)}, delta = sub(to, from);
    double enter = 0, leave = 1;
    auto axis = [&](D n) {
        if (dot(n, n) < 1e-24)
            return true;
        const double x = dot(points[0], n), y = dot(points[1], n), z = dot(points[2], n);
        const double radius = double(padding) * (std::fabs(n.x) + std::fabs(n.y) + std::fabs(n.z));
        const double low = std::min({x, y, z}) - radius, high = std::max({x, y, z}) + radius,
                     speed = dot(delta, n);
        if (std::fabs(speed) < 1e-20)
            return low <= 0 && high >= 0;
        double t0 = low / speed, t1 = high / speed;
        if (t0 > t1)
            std::swap(t0, t1);
        enter = std::max(enter, t0);
        leave = std::min(leave, t1);
        return enter <= leave;
    };
    for (auto n : unit)
        if (!axis(n))
            return no_hit;
    if (!axis(cross(edges[0], edges[1])))
        return no_hit;
    for (auto e : edges)
        for (auto u : unit)
            if (!axis(cross(e, u)))
                return no_hit;
    return float(enter);
}

enum class Kind { None, Terrain, SolidObject, FadeableObject };

inline bool valid_fraction(float t) {
    return std::isfinite(t) && ((t >= 0.0f && t <= 1.0f) || t == no_hit);
}

struct Blockers {
    float terrain = no_hit;
    float solid_object = no_hit;
    float fadeable_object = no_hit;
    bool valid = true;

    // An invalid fraction invalidates the collection for this frame.
    bool include(Kind kind, float t) {
        float *slot = nullptr;
        switch (kind) {
        case Kind::Terrain:
            slot = &terrain;
            break;
        case Kind::SolidObject:
            slot = &solid_object;
            break;
        case Kind::FadeableObject:
            slot = &fadeable_object;
            break;
        default:
            valid = false;
            return false;
        }
        if (!valid_fraction(t)) {
            valid = false;
            return false;
        }
        *slot = std::min(*slot, t);
        return true;
    }
};

struct Policy {
    float clearance = 4.0f;
    float minimum_distance = 8.0f; // Report when the camera feels too close.
    float near_clip = 10.0f;       // Compare the final distance with the near plane.
};

struct Result {
    float safe_distance = 0.0f;
    Kind limiting = Kind::None;
    bool minimum_conflict = false;
    bool focus_inside_near_plane = false;
    bool valid = false;
};

inline bool nonnegative_finite(float value) {
    return std::isfinite(value) && value >= 0.0f;
}

// Collect terrain, solid geometry and fadeable surfaces separately along
// one segment. A fading object can hide a second, solid obstacle.
inline Result solve(float requested_distance, const Blockers &blockers, bool fade_enabled,
                    Policy policy = {}) {
    if (!nonnegative_finite(requested_distance) || !blockers.valid ||
        !valid_fraction(blockers.terrain) || !valid_fraction(blockers.solid_object) ||
        !valid_fraction(blockers.fadeable_object) || !nonnegative_finite(policy.clearance) ||
        !nonnegative_finite(policy.minimum_distance) || !nonnegative_finite(policy.near_clip))
        return {};

    float nearest = no_hit;
    Kind limiting = Kind::None;
    const auto consider = [&](float t, Kind kind) {
        // Stable ties prefer terrain, then solid, then fadeable.
        if (t <= 1.0f && t < nearest) {
            nearest = t;
            limiting = kind;
        }
    };
    consider(blockers.terrain, Kind::Terrain);
    consider(blockers.solid_object, Kind::SolidObject);
    if (!fade_enabled)
        consider(blockers.fadeable_object, Kind::FadeableObject);
    const float safe = limiting == Kind::None
                           ? requested_distance
                           : std::max(0.0f, requested_distance * nearest - policy.clearance);
    return {safe, limiting, safe < policy.minimum_distance, safe < policy.near_clip, true};
}
// Callers must check Result::valid before applying a transform.
} // namespace hero_camera_arm

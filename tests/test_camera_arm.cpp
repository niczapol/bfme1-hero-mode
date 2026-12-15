#include "hero_camera_arm.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <cstdio>
#include <limits>
using namespace hero_camera_arm;
static bool close(float a, float b) {
    return std::fabs(a - b) < 0.0001f;
}
static void expect_invalid(const Result &r) {
    assert(!r.valid && r.safe_distance == 0 && r.limiting == Kind::None);
}
int main() {
    Blockers clear;
    auto r = solve(85, clear, true);
    assert(r.valid && r.safe_distance == 85 && r.limiting == Kind::None);
    assert(!r.minimum_conflict && !r.focus_inside_near_plane);

    // Regression: nearer fadeable structure must not erase terrain behind it.
    Blockers b;
    assert(b.include(Kind::FadeableObject, .2f));
    assert(b.include(Kind::Terrain, .8f));
    r = solve(100, b, true);
    assert(r.valid && close(r.safe_distance, 76) && r.limiting == Kind::Terrain);
    r = solve(100, b, false);
    assert(close(r.safe_distance, 16) && r.limiting == Kind::FadeableObject);
    assert(b.include(Kind::SolidObject, .5f));
    r = solve(100, b, true);
    assert(close(r.safe_distance, 46) && r.limiting == Kind::SolidObject);
    assert(b.include(Kind::Terrain, .1f));
    assert(b.include(Kind::Terrain, .9f)); // Retain nearest in each channel.
    r = solve(100, b, true);
    assert(close(r.safe_distance, 6) && r.limiting == Kind::Terrain);
    assert(r.minimum_conflict && r.focus_inside_near_plane);
    b = {};
    b.include(Kind::FadeableObject, .01f);
    assert(solve(100, b, true).safe_distance == 100);
    assert(solve(100, b, false).safe_distance == 0);

    // Endpoint/tie and comfort boundary behavior; physical cap wins over min8.
    b = {};
    b.include(Kind::Terrain, 0);
    r = solve(85, b, true);
    assert(r.valid && r.safe_distance == 0);
    b = {};
    b.include(Kind::Terrain, 1);
    assert(close(solve(85, b, true).safe_distance, 81));
    b = {};
    b.include(Kind::Terrain, .5f);
    b.include(Kind::SolidObject, .5f);
    b.include(Kind::FadeableObject, .5f);
    assert(solve(100, b, false).limiting == Kind::Terrain);
    r = solve(8, clear, true);
    assert(!r.minimum_conflict && r.focus_inside_near_plane);
    r = solve(10, clear, true);
    assert(!r.focus_inside_near_plane);
    r = solve(0, clear, true);
    assert(r.valid && r.minimum_conflict);
    r = solve(100, b, false, {0, 0, 0});
    assert(r.safe_distance == 50 && !r.minimum_conflict);

    const float nan = std::numeric_limits<float>::quiet_NaN();
    const float inf = std::numeric_limits<float>::infinity();
    for (float bad : {-1.0f, nan, inf, -inf}) {
        expect_invalid(solve(bad, clear, true));
        expect_invalid(solve(85, clear, true, {bad, 8, 10}));
        expect_invalid(solve(85, clear, true, {4, bad, 10}));
        expect_invalid(solve(85, clear, true, {4, 8, bad}));
    }
    for (float bad : {-1.0f, 1.01f, 1.5f, 3.0f, nan, inf}) {
        for (Kind k : {Kind::Terrain, Kind::SolidObject, Kind::FadeableObject}) {
            b = {};
            assert(!b.include(k, bad));
            expect_invalid(solve(85, b, true));
        }
        b = {};
        b.terrain = bad;
        expect_invalid(solve(85, b, true));
        b = {};
        b.solid_object = bad;
        expect_invalid(solve(85, b, true));
        b = {};
        b.fadeable_object = bad;
        expect_invalid(solve(85, b, true));
    }
    b = {};
    assert(!b.include(Kind::None, .5f));
    expect_invalid(solve(85, b, true));
    b = {};
    assert(b.include(Kind::Terrain, no_hit));
    assert(solve(85, b, false).safe_distance == 85);

    // Finite stress: never exceed segment/terrain/solid caps, even below min8.
    unsigned cases = 0;
    for (unsigned d = 0; d <= 200; ++d) {
        float previous = -1;
        for (unsigned i = 0; i <= 100; ++i) {
            const float t = float(i) / 100;
            b = {};
            b.include(Kind::Terrain, t);
            b.include(Kind::FadeableObject, .01f);
            r = solve(float(d), b, true);
            assert(r.valid && std::isfinite(r.safe_distance));
            assert(r.safe_distance >= 0 && r.safe_distance <= float(d));
            assert(r.safe_distance <= float(d) * t);
            assert(r.safe_distance >= previous);
            previous = r.safe_distance;
            b.include(Kind::SolidObject, t * .5f);
            const auto closer = solve(float(d), b, true);
            assert(closer.safe_distance <= r.safe_distance);
            assert(closer.safe_distance <= float(d) * t * .5f);
            ++cases;
        }
    }
    std::printf("Camera arm policy: PASS (%u stress cases)\n", cases);
}

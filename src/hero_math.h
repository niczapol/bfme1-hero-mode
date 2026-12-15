#pragma once
#include <cmath>

namespace hero {
struct Vec3 {
    float x, y, z;
};
struct Matrix {
    float v[3][4];
};
inline Vec3 operator+(Vec3 a, Vec3 b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}
inline Vec3 operator-(Vec3 a, Vec3 b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}
inline Vec3 operator*(Vec3 a, float s) {
    return {a.x * s, a.y * s, a.z * s};
}
inline float dot(Vec3 a, Vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline Vec3 movement(float yaw, float forward, float right) {
    float length = std::sqrt(forward * forward + right * right);
    if (length < 0.001f)
        return {};
    forward /= length;
    right /= length;
    return {std::cos(yaw) * forward + std::sin(yaw) * right,
            std::sin(yaw) * forward - std::cos(yaw) * right, 0};
}
inline Vec3 direction(float yaw, float pitch) {
    return {std::cos(yaw) * std::cos(pitch), std::sin(yaw) * std::cos(pitch), std::sin(pitch)};
}
// WW3D cameras look along local -Z; matrix columns are right, up, back.
inline Matrix camera(Vec3 focus, float yaw, float pitch, float distance) {
    Vec3 forward = direction(yaw, pitch);
    Vec3 right = {std::sin(yaw), -std::cos(yaw), 0};
    Vec3 up = {-std::cos(yaw) * std::sin(pitch), -std::sin(yaw) * std::sin(pitch), std::cos(pitch)};
    Vec3 eye = focus - forward * distance;
    return {{{right.x, up.x, -forward.x, eye.x},
             {right.y, up.y, -forward.y, eye.y},
             {right.z, up.z, -forward.z, eye.z}}};
}
} // namespace hero

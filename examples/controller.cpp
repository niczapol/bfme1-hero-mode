// Run with the camera yaw in degrees and the distance to a wall behind the hero.
#include "hero_camera_arm.h"
#include "hero_input_routing.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

static bool parse(const char *s, float &value) {
    char *end = nullptr;
    value = std::strtof(s, &end);
    return end != s && *end == '\0' && std::isfinite(value);
}

int main(int argc, char **argv) {
    float yawDegrees = 0, wallDistance = 40;
    if (argc > 3 || (argc >= 2 && !parse(argv[1], yawDegrees)) ||
        (argc == 3 && !parse(argv[2], wallDistance)) || std::abs(yawDegrees) > 360 ||
        wallDistance < 0 || wallDistance > 1000) {
        std::fprintf(stderr, "Usage: controller [yaw-degrees -360..360] [wall-distance 0..1000]\n");
        return 2;
    }
    constexpr float requested = 85;
    constexpr float padding = 2;
    const float yaw = yawDegrees * (3.14159265f / 180);
    const auto diagonal = hero::movement(yaw, 1, 1);
    const auto forward = hero::direction(yaw, 0);
    const auto right = hero::movement(yaw, 0, 1);
    const hero::Vec3 up{0, 0, 1}, focus{0, 0, 20};
    const auto wall = focus - forward * wallDistance;
    const auto eye = focus - forward * requested;

    // Use the same swept volume for the demo wall as for scene triangles.
    using namespace hero_camera_arm;
    const float hit = triangle_contact(focus, eye, wall - right * 60 - up * 60,
                                       wall + right * 60 - up * 60, wall + up * 60, padding);
    Blockers blockers;
    if (!blockers.include(Kind::SolidObject, hit))
        return 1;
    const auto result = solve(requested, blockers, false);
    if (!result.valid)
        return 1;
    const auto camera = hero::camera(focus, yaw, 0, result.safe_distance);
    std::printf("Camera yaw %.1f degrees | W+D direction (%.3f, %.3f)\n", yawDegrees, diagonal.x,
                diagonal.y);
    std::printf("Wall distance %.1f | Camera distance %.1f of %.1f | Eye (%.1f, %.1f, %.1f)\n",
                wallDistance, result.safe_distance, requested, camera.v[0][3], camera.v[1][3],
                camera.v[2][3]);

    hero_input::Context input{};
    input.ground_intent = true;
    const auto ground = hero_input::left(input);
    input.custom_hud = true;
    const auto button = hero_input::left(input);
    if (ground != hero_input::Owner::Ability || button != hero_input::Owner::Hud)
        return 1;
    std::puts("Targeting a skill | Click on terrain -> ability | Click on hero panel -> HUD");
    return 0;
}

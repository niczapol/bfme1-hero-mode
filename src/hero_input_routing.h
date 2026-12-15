#pragma once
namespace hero_input {
enum class Owner { Consume, Native, Hud, Ability, Attack };
struct Context {
    bool native_command{}, native_drag{}, ui_modifier{}, ground_intent{}, object_intent{};
    bool custom_hud{}, native_panel{};
};
inline Owner left(const Context &c) {
    if (c.native_command || c.native_drag)
        return Owner::Native;
    if ((c.ui_modifier || c.ground_intent) && c.custom_hud)
        return Owner::Hud;
    if (c.ui_modifier && c.native_panel)
        return Owner::Native;
    if (c.ground_intent || c.object_intent)
        return Owner::Ability;
    return c.ui_modifier ? Owner::Consume : Owner::Attack;
}
inline Owner right(const Context &c) {
    return c.native_command ? Owner::Native : Owner::Consume;
}
inline bool native_motion(const Context &c) {
    return c.native_command || c.native_drag || (c.ui_modifier && c.native_panel && !c.custom_hud);
}
} // namespace hero_input

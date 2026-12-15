# BFME Hero Mode

**English** · [Русский](README.ru.md) · [Downloads](https://github.com/niczapol/bfme1-hero-mode/releases) · [C++ source](src)

Hero Mode adds third-person control of heroes to *The Lord of the Rings: The Battle for Middle-earth* (2004). Select a hero and press **F8** to take control. Press **F8** again to return to the strategy view. The battle continues in both modes.

<p align="center"><img src="media/legolas.gif" width="704" alt="Moving a hero and turning the third-person camera during a battle"></p>

## Features

- Move relative to the camera and turn the view with the mouse.
- Fight in melee, aim ranged attacks and use the selected hero’s abilities.
- Give orders to nearby troops while controlling a hero.
- Track health, cooldowns and squad commands on a dedicated hero HUD.

When you switch modes, the minimap, portrait and ability icons move into their new positions.

<p align="center"><img src="media/mode-switch.gif" width="624" alt="The camera moves behind the hero and the interface rearranges, then returns to the strategy layout"></p>

## In development

- **60 FPS rendering** · roughly **60% complete** by project estimate. Current work focuses on animation and frame pacing in large battles.
- **Movement** · heroes can still get stuck in crowds, on stairs and along wall edges.
- **Installation** · the first target is Windows with BFME 1.03 and the [KALLIS texture pack](https://www.moddb.com/downloads/kallis-bfme-texture-pack).

## Downloads

[**Releases**](https://github.com/niczapol/bfme1-hero-mode/releases) is where playable builds will be published. The current technical preview includes the compiled module and a compatibility checker. You can also [run the controller example](examples) without the game.

## Controls

| Input | Action |
| --- | --- |
| **F8** | Switch between strategy and direct control |
| **W A S D** · **Mouse** | Move and turn the camera |
| **Left click** · **1–6** | Attack and use abilities |
| **F** · **G** · **C** | Follow, hold position or attack |

## Implementation

The Windows mod uses C++ and Win32. Its renderer samples intermediate poses between simulation updates to smooth motion while preserving the pace of the battle.

The public code covers [camera collision](src/hero_camera_arm.h), [movement](src/hero_math.h), [mouse input](src/hero_input_routing.h) and [BFME file validation](compatibility). The [camera tests](tests/test_camera_arm.cpp) check distance limits across 20,301 combinations of camera distance and terrain contact.

**Developer** · [niczapol](https://github.com/niczapol)<br>
**HD graphics** · der-Kalli, MrStafflink, RiderOfRohan and the BFME 1 HD Edition team

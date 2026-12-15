# BFME Hero Mode

**English** · [Русский](README.ru.md) · [Releases](https://github.com/niczapol/bfme1-hero-mode/releases) · [C++ source](src)

Hero Mode adds third-person hero controls to *The Lord of the Rings: The Battle for Middle-earth* (2004).

Select a hero and press **F8**. The camera moves in and the minimap, portrait and ability buttons shift into the hero HUD. Press **F8** again to return to army control.

<p align="center"><img src="media/f8.gif" width="672" alt="F8 switches to third-person control and back as the minimap, portrait and ability buttons move between layouts"></p>

## Features

- Move relative to the camera and turn the view with the mouse.
- Fight in melee, aim ranged attacks and use the selected hero’s abilities.
- Give orders to nearby troops while controlling a hero.
- Track health, cooldowns and squad commands on a dedicated hero HUD.

<p align="center"><img src="media/legolas.gif" width="672" alt="Moving a hero and turning the camera during a battle"></p>

## In development

- **60 FPS rendering** · roughly **60% complete** by project estimate. Current work focuses on animation and frame pacing in large battles.
- **Movement** · heroes can still get stuck in crowds, on stairs and along wall edges.
- **Installation** · the first target is Windows with BFME 1.03 and the [KALLIS texture pack](https://www.moddb.com/downloads/kallis-bfme-texture-pack).

## Builds

[Releases](https://github.com/niczapol/bfme1-hero-mode/releases) contains the 7c2 technical build with the compiled module and its configuration. A playable build with an installer is in development.

## Controls

| Input | Action |
| --- | --- |
| **F8** | Switch between strategy and direct control |
| **W A S D** · **Mouse** | Move and turn the camera |
| **Left click** · **1–6** | Attack and use abilities |
| **F** · **G** · **C** | Follow, hold position or attack |

## Development

Hero Mode uses C++ and Win32. The renderer samples intermediate poses between simulation updates to smooth motion while preserving the pace of the battle.

[Controller source](src) · [Compatibility checker](compatibility)

**Developer** · [niczapol](https://github.com/niczapol)<br>
**HD graphics** · der-Kalli, MrStafflink, RiderOfRohan and the BFME 1 HD Edition team

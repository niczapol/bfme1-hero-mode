<h1 align="center">BFME · Hero Mode</h1>

<p align="center">
  <strong>Command the army. Take the wall as Legolas. Switch back with F8.</strong><br>
  A third-person gameplay mod for the original <em>The Lord of the Rings: The Battle for Middle-earth</em> (2004).
</p>

<p align="center">
  <strong>English</strong> &nbsp;·&nbsp; <a href="README.ru.md">По-русски</a> &nbsp;·&nbsp;
  <a href="https://raw.githubusercontent.com/niczapol/bfme-hero-mode-showcase/main/media/gameplay.mp4">Gameplay reel · MP4 · 12 s</a> &nbsp;·&nbsp;
  <a href="#builds">Downloads</a>
</p>

<p align="center">
  <a href="media/controls.jpg"><img src="media/legolas.gif" width="704" alt="Legolas turns and runs across the battlements at Helm’s Deep with the Hero Mode HUD visible"></a>
</p>

At Helm’s Deep you can watch the ladders approach from above, pick a hero, and fight from the battlements. The battle keeps running while you aim, move and issue orders from the ground. Press **F8** again to command the whole army.

| Strategy view | The same siege in Hero Mode |
|:--:|:--:|
| [![Infantry and ladders approaching Helm’s Deep in the original RTS view](media/strategy.jpg)](media/strategy.jpg) | [![Legolas on the wall with a reticle, abilities and troop commands](media/legolas.jpg)](media/legolas.jpg) |
| **Legolas · Fighting on the wall** | **Aragorn · Melee prototype** |
| [![Enemy infantry crest the wall beside Legolas](media/battlements.jpg)](media/battlements.jpg) | [![Aragorn fighting in a crowd in an earlier combat test](media/aragorn.jpg)](media/aragorn.jpg) |

*Captured in development builds. Select a screenshot for the full-resolution image. The GIF is a short preview. Frame rates vary by scene.*

## How it plays

| Input | In the game |
| --- | --- |
| **F8** | Take control of the selected hero or return to the strategy camera. |
| **W A S D** · **Mouse** | Move relative to the camera and turn the view independently. |
| **Left click** · **1–6** | Attack or use the current hero’s abilities. Aim ranged attacks with the reticle. |
| **F** · **G** · **C** | Order nearby troops to follow, hold position or attack. |

The [hero HUD](media/controls.jpg) puts the portrait, health, ability icons, cooldowns and troop orders along the bottom of the screen. The minimap stays visible. Available actions depend on the hero and their current state.

[Latest build · RTS capture from 7c2](media/strategy-7c2.jpg) &nbsp; · &nbsp; [Offline gallery · 9 MB ZIP](https://github.com/niczapol/bfme-hero-mode-showcase/releases/download/preview-7c2.1/HeroMode-Gameplay-Gallery.zip) — unzip, open `gallery.html` and press **F8** to compare views.

## Engineering

**C++ · Win32 · x86 · Python · W3D animation · DDS texture atlases**

- **Control handoff.** The controller tracks which hero owns the input and gives control back to the strategy interface on exit. Wall and stair movement must distinguish the upper path from terrain underneath it.
- **Rendering.** The 60 FPS prototype renders intermediate poses between normal simulation updates. The goal is smoother motion without speeding up the battle. The current experiment handles the controlled hero alongside up to 16 eligible characters on screen.
- **Asset pipeline.** Build tools assemble HUD atlases, models and animations from local game files and mod resources. Native comparisons check pose output and the next normal update.

## Status

| Feature | Progress |
| --- | --- |
| Third-person control, camera, combat and HUD | Implemented and playable in development builds. Hero and form coverage varies. |
| 60 FPS rendering | **About 60% complete** by engineering estimate. Stable frame pacing in large battles is still open. |
| Movement in crowds | In progress. Tight formations, stairs and wall edges can still interrupt movement. |
| Installation on another PC | In progress. The current target is Windows with BFME 1.03 and the KALLIS HD pack. |

The percentage is an estimate for the rendering workstream. Actual FPS varies by scene and hardware.

## Builds

**[7c2 experimental preview](https://github.com/niczapol/bfme-hero-mode-showcase/releases/tag/preview-7c2.1)** · [All releases](https://github.com/niczapol/bfme-hero-mode-showcase/releases)

- [Gameplay gallery and video · 9 MB ZIP](https://github.com/niczapol/bfme-hero-mode-showcase/releases/download/preview-7c2.1/HeroMode-Gameplay-Gallery.zip) work without the game. Unzip the archive and open `gallery.html` in a browser.
- [Windows module and compatibility check · 1.7 MB ZIP](https://github.com/niczapol/bfme-hero-mode-showcase/releases/download/preview-7c2.1/HeroMode-7c2-Experimental-SDK-Preview.zip) includes the compiled DLL, configuration and a read-only tool for checking BFME 1.03 files. English and Russian instructions are included.

**This preview cannot install or launch the mod.** Work continues on packaging the assets and launcher. GitHub’s **Source code** archives only contain this showcase. The game, HD pack and mod source are separate.

## Credits

An independent fan project by [niczapol](https://github.com/niczapol). The HD setup uses [der-Kalli’s Kallis BfME texture pack](https://www.moddb.com/downloads/kallis-bfme-texture-pack), including work by MrStafflink, RiderOfRohan and the BFME 1 HD Edition team. All game artwork and trademarks belong to their respective owners. This project is unaffiliated with the original publishers and rights holders.

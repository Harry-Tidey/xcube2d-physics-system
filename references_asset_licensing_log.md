# References & Asset Licensing Log

## Third-Party Assets

| File Path | Asset / Pack Title | Author | Source URL | Licence | Notes |
|---|---|---|---|---|---|
| `res/assets/Battle Theme IV.mp3` | High Quality 16-bit RPG Music | HydroGene | https://hydrogene.itch.io/high-quality-16-bit-music | CC0 1.0 Universal (Public Domain) | Looped via `AudioEngine::playMP3` |
| `res/assets/Green_Nebula_06-1024x1024.png` | Seamless Space Backgrounds | Screaming Brain Studios | https://screamingbrainstudios.itch.io/seamless-space-backgrounds | CC0 1.0 Universal (Public Domain) | Background texture rendered via `GraphicsEngine::drawTexture` |
| `res/fonts/[FONT_FILENAME].ttf` | [Font Name] | [Author / Foundry] | https://fonts.google.com/specimen/[Font+Name] | SIL Open Font License 1.1 (OFL) *(verify in downloaded `OFL.txt`)* | HUD font loaded via `ResourceManager::loadFont` (`TTF_OpenFont`) |

*All asset URLs accessed December 2026.*

## Frameworks & Libraries

* **X-CUBE 2D Game Engine** — Provided base 2D C++ teaching engine (stock files unmodified; custom physics subsystem isolated in `src/physics/` and `src/engine/custom/`).
* **SDL3 / SDL3_image / SDL3_ttf / SDL3_mixer** — Simple DirectMedia Layer, zlib Licence (https://libsdl.org/).

## Technical Literature

* Jakobsen, T. (2001). *Advanced Character Physics*. Game Developers Conference (GDC).
* Müller, M., Heidelberger, B., Hennix, M., & Ratcliff, J. (2007). Position Based Dynamics. *Journal of Visual Communication and Image Representation*, 18(2), 109–118.
* Macklin, M., Müller, M., & Chentanez, N. (2016). XPBD: Position-Based Simulation of Compliant Constrained Dynamics. *Proceedings of Motion in Games (MIG '16)*, 49–54.
* Müller, M., Macklin, M., Chentanez, N., Jeschke, S., & Kim, T.-Y. (2020). Detailed Rigid Body Simulation with Extended Position Based Dynamics. *Computer Graphics Forum*, 39(8), 101–112.
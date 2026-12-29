# Skate & Seek: Nightfall — OpenGL 3D Game (IM32303)

A playable 3D OpenGL (`<GL/glut.h>`) skateboarding adventure built in **Code::Blocks (MinGW C++)** that evolves all core elements from **Lab Task 1** and **Lab Task 2** into a complete, rubric-aligned 3D game.

## How to Open & Run in Code::Blocks
1. Double-click `OpenGLGame.cbp` (or open it via **File → Open** in Code::Blocks).
2. Press **F9** (**Build and Run**).
3. All textures are procedurally generated in `Textures.cpp` via OpenGL `glTexImage2D` + mipmaps — **no external image files or extra libraries required**.

## Project Structure (Organized Modular Architecture)
- `main.cpp` — GLUT window setup, callback registration, delta-time loop, and rendering pipeline.
- `GameTypes.h` — Shared structs, enums, constants, and `GameContext`.
- `Textures.h / Textures.cpp` — 18 procedural 2D textures (brick, stucco, siding, roof shingles, wood doors, day/night windows, asphalt roads, grass, skateboard grip tape & maple ply, tech cubes, phantom rune cubes, 2D HUD panels & minimap radar).
- `Lighting.h / Lighting.cpp` — Smooth shading, Day sunlight (`GL_LIGHT0` + sky fill `GL_LIGHT2`), Night moonlight, and Lab 2-inspired Search Spotlight (`GL_LIGHT1`) with cone-reveal math and volumetric beam rendering.
- `WorldObjects.h / WorldObjects.cpp` — 3D textured houses (Lab 1 evolution), 3D skateboard with spinning wheels/banking/ollie (Lab 1 evolution), 3D animated clouds & night stars (Lab 1 evolution), Lab 2 layered cube towers, collectible & hidden phantom cubes, patrolling red hazard cubes, and particle bursts.
- `GameLogic.h / GameLogic.cpp` — Smooth continuous keyboard input, skateboard physics, Ollie jump + kickflip, AABB wall-sliding collision, spotlight reveal logic, camera system (Follow / Lab 2 Free / Overhead + `X` reset), scoring, combo multiplier, and win/loss conditions.
- `HUD.h / HUD.cpp` — 2D orthographic textured HUD banners, live 2D minimap radar, health hearts, boost bar, timer, Start Menu, Pause, Victory, and Game Over screens.

## Game Goal & Rules
- **Goal:** Collect all **10 Day Cubes** (Blue `+100`, Green `+150`, Yellow `+200`) and all **6 Hidden Night Phantom Cubes** (`+300` each) before the 3-minute countdown ends.
- **Night Search Mechanic:** Press **`N`** to switch into **Night Search Mode** and sweep your **Spotlight (`F`)** over shadowy areas (hinted on your minimap radar and by faint ghostly wireframes) to materialize hidden **Phantom Cubes** so you can skate through and collect them!
- **Hazards & Tricks:** Avoid or **Ollie-Jump (`SPACE`)** cleanly over patrolling **Red Hazard Cubes** (you have 3 Hearts). Chain pickups quickly to build up to a **4x Combo Multiplier**!

## Controls
| Key | Action |
|---|---|
| `W / A / S / D` | Skate forward, steer left, reverse/brake, steer right |
| `SPACE` | Ollie Jump + 360° Kickflip (also starts game on menu) |
| `E` or `Shift` | Speed Boost (uses recharging boost bar) |
| `N` | Toggle **Day Mode** ↔ **Night Search Mode** |
| `F` | Toggle **Spotlight ON / OFF** (Lab Task 2) |
| `T` | Toggle Spotlight Cone **42° Focused** ↔ **72° Wide** (Lab Task 2) |
| `1 / 2 (or L) / 3` | Spotlight Source: **Board Headlamp** / **Left Tower** / **Right Tower** (Lab Task 2) |
| `Arrow Keys` | Orbit camera (Follow Cam) or fly/turn camera (Free Cam, Lab Task 2) |
| `C` | Cycle Camera Mode (Third-Person Follow / Free Explore / Overhead) |
| `X` | **Reset Camera** (Lab Task 2) |
| `P` | Pause / Resume |
| `R` | Restart Game |
| `Q` / `ESC` | Quit |

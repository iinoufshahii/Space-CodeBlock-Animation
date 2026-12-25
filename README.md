# Space Exploration: a C++ OpenGL animation

A 2D animated space scene built with C++, OpenGL and GLUT in Code::Blocks.
A spaceship waits on a red planet. Press Space to start the space-scene animation; the ship
shifts upward slightly as stars, asteroids, planets, a satellite, enemy ships and cosmic aliens
move through the scene.

<p align="center">
  <img src="docs/demo.gif" alt="Demo: intro titles and the animated space scene" width="360">
</p>

Made for the Graphic Animation course (MMD2205) in July 2024 by
**Riqkesh, Odilon, Razan and Nouf**.

## Controls

| Key | What it does |
|---|---|
| Space | Start the space-scene animation; the ship shifts upward slightly |
| A / D | Move the ship left / right |
| Esc | Quit |

## What's in the scene

- **Intro titles:** the course name, "SPACE EXPLORATION" and the team names, which float upward.
- **Launch site:** a red planet with craters, mountains, a glowing moon and an orbiting space station.
- **Deep space:** 2,000 twinkling stars, 100 jagged asteroids, shaded planets, a spinning satellite,
  three enemy ships and two wobbly pink aliens.
- Everything is drawn from basic OpenGL shapes (triangles, quads, polygons and points).
  The scene uses no image assets; the demo GIF is included in `docs/`.

## Run it

### Windows with Code::Blocks (the original setup)
1. Install Code::Blocks with MinGW, plus GLUT (`glut32` library and `GL/glut.h`).
2. Open `SpaceFinal.cbp`.
3. Build and run (F9).

## Project layout

| Path | What it is |
|---|---|
| `main.cpp` | The whole animation |
| `SpaceFinal.cbp` | Code::Blocks project file |
| `drafts/Space/` | The earlier first draft, kept for reference |

## Branches

- `main`: the released version
- `staging`: being tested before release
- `develop`: new work lands here first, through pull requests from `feature/...` branches

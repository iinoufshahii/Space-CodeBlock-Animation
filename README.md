# Space Exploration: a C++ OpenGL animation and dodge game

![Build and run](https://github.com/iinoufshahii/Space-CodeBlock-Animation/actions/workflows/build.yml/badge.svg)

A 2D animated space scene built with C++, OpenGL and GLUT in Code::Blocks.
A spaceship waits on a red planet. Press Space and it launches, climbing past mountains,
a glowing moon and a space station into deep space, where stars, asteroids, planets,
a satellite, enemy ships and cosmic aliens drift by. Then the enemy ships attack, and you
steer to dodge them for as long as you can.

<p align="center">
  <img src="docs/demo-game.gif" alt="Gameplay: the spaceship launches and dodges diving enemy ships while the score climbs" width="320">
</p>

<details>
<summary>The original animation (before it became a game)</summary>
<p align="center">
  <img src="docs/demo.gif" alt="Demo: intro titles, spaceship launch and the flight into deep space" width="360">
</p>
</details>

Made for the Graphic Animation course (MMD2205) in July 2024 by
**Riqkesh, Odilon, Razan and Nouf**.

## Controls

| Key | What it does |
|---|---|
| Space | Launch the spaceship |
| A / D or ← / → | Steer the ship left / right (hold to keep moving) |
| R | Play again after game over |
| Esc | Quit |

## How to play

Once the ship reaches cruising height, enemy ships start diving at you from the top.
Steer left and right to dodge them. Every enemy that gets past you scores a point,
and they come faster as your score climbs. A hit costs one of your three lives (the ship
blinks for a moment while it recovers). Lose all three and it's game over: press **R**
to try again and beat your best score.

Run `./space --demo` to let the ship fly and dodge by itself.

## What's in the scene

- **Intro titles:** the course name, "SPACE EXPLORATION" and the team names, which float upward.
- **Launch site:** a red planet with craters, mountains, a glowing moon and an orbiting space station.
- **Deep space:** 2,000 twinkling stars, 100 jagged asteroids, shaded planets, a spinning satellite,
  three enemy ships and two wobbly pink aliens.
- Everything is drawn from basic OpenGL shapes (triangles, quads, polygons and points).
  The animation itself loads no image files (the GIF above is only a recording for this page).

## Run it

### Windows with Code::Blocks (the original setup)
1. Install Code::Blocks with MinGW, plus GLUT (`glut32` library and `GL/glut.h`).
2. Open `SpaceFinal.cbp`.
3. Build and run (F9).

### Linux, or any machine with g++ and freeglut
```bash
sudo apt-get install g++ freeglut3-dev
g++ -Wall -O2 -o space main.cpp -lglut -lGLU -lGL
./space
```

Every pull request is also built and run automatically on GitHub (see `.github/workflows/build.yml`),
which saves screenshots of the intro, the launch and deep space, plus a demo GIF of the
self-flying pilot dodging enemies.

## Project layout

| Path | What it is |
|---|---|
| `main.cpp` | The whole animation |
| `SpaceFinal.cbp` | Code::Blocks project file |
| `drafts/Space/` | The earlier first draft, kept for reference |
| `.github/workflows/build.yml` | Automatic build-and-run check |

## Branches

- `main`: the released version
- `staging`: being tested before release
- `develop`: new work lands here first, through pull requests from `feature/...` branches

# Retro Snake

A classic snake game written in C++20 with [raylib](https://www.raylib.com/).

Guide the snake around the grid, eat food to grow, and avoid the walls and your own tail.

## Features

- Grid-based movement with a queued turn, so quick key presses can't reverse the snake into itself
- Score and high score display
- Pause and resume
- Game over panel with the final score
- Sound effects for eating and crashing

## Controls

| Key | Action |
| --- | --- |
| Arrow keys | Steer the snake |
| P | Pause |
| R | Resume, or play again after game over |

## Requirements

- CMake 3.24 or newer
- A C++20 compiler (GCC or Clang)
- Git (CMake downloads and builds raylib 5.5 on the first configure)
- On Ubuntu, the X11 and OpenGL development packages raylib needs:

```bash
sudo apt install build-essential cmake git libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev
```

## Build and run

```bash
cmake -S . -B build
cmake --build build
cd build
./retro_snake
```

The build copies `Graphics/` and `Sounds/` next to the executable, so run it from inside `build/`.

## Project layout

```
.
├── CMakeLists.txt
├── main-tutorial.cpp
├── Graphics/
│   └── food.png
└── Sounds/
    ├── eat.mp3
    └── wall.mp3
```

## Credits

Built with [raylib](https://github.com/raysan5/raylib).
Inspiration [github reference](https://github.com/educ8s/Cpp-Retro-Snake-Game-with-raylib/tree/main)
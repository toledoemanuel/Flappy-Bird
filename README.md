# SkyFlight

SkyFlight is a 2D arcade flying game developed in C++17 using raylib. Guide a yellow bird through a forest, avoid wooden obstacles, collect coins, and try to beat your high score as the difficulty gradually increases.

This project was developed as a hands-on introduction to game programming, object-oriented design, and software engineering practices.

![SkyFlight main menu](docs/screenshots/main_menu.png)

## Features

- Physics-based flight with gravity and keyboard-controlled upward impulses.
- Animated bird sprite with wing movement and rotation based on vertical velocity.
- Randomly generated wooden obstacles and collision detection.
- Progressive difficulty: obstacle speed increases with the score, while horizontal spacing and vertical openings decrease over time.
- Coin collection unlocked at 10 points, with a 35% spawn probability for each new obstacle pair.
- Floating coin animations and a fading **+3** score notification upon collection.
- Persistent high score stored locally.
- Original lo-fi background music with adjustable volume.
- Sound effects when the bird flaps after pressing **Space**, collects a coin, or hits a wooden obstacle.
- Main menu, instructions screen, pause menu, and game-over screen.
- Reusable mouse-interactive buttons with hover effects and keyboard shortcuts.

## Screenshots

| Gameplay | Coin collection |
| :---: | :---: |
| ![A bird flying through forest obstacles](docs/screenshots/gameplay.png) | ![Collectible coins between obstacles](docs/screenshots/coin.png) |

| Pause menu | Game over |
| :---: | :---: |
| ![Pause menu with music volume controls](docs/screenshots/pause_menu.png) | ![Game-over screen with score and restart options](docs/screenshots/game_over.png) |

## How to play

Press **Space** to fly upward and navigate through the gaps between obstacles. Each obstacle pair you successfully pass awards one point. Once your score reaches 10, new obstacles may contain coins, which award three additional points when collected.

The longer you survive, the closer the obstacles become and the narrower their openings get. Their movement also becomes faster as your score increases.

### Controls

| Input | Action |
| --- | --- |
| Space | Fly upward |
| Enter | Start a game from the main menu |
| P | Pause or resume the game |
| R | Restart from the pause or game-over screen |
| M | Return to the main menu from pause, instructions, or game over |
| Left / Right arrow | Decrease / increase music volume while paused |
| Left mouse button | Select menu buttons and adjust music volume |
| Esc | Close the game |

## Technologies

| Technology | Purpose |
| --- | --- |
| C++17 | Game logic and object-oriented architecture |
| raylib | Graphics, input, audio, textures, and collision detection |
| CMake | Build configuration |
| Ninja | Build execution |
| MSYS2 / MinGW-w64 (UCRT64) | Windows C++ development environment |

## Project structure

```text
SkyFlight/
├── assets/
│   ├── textures/       # Background, obstacle, bird, and coin textures
│   └── sounds/         # Background music and sound effects
├── docs/
│   └── screenshots/    # Images used in this README
├── include/            # Header files and class declarations
├── src/                # C++ implementations and main entry point
├── .gitignore
├── CMakeLists.txt
└── README.md
```

### Architecture

The source and header trees share the same folders: `core/`, `entities/`, `graphics/`, `ui/`, and `audio/`. The score implementation lives in `src/core/Score.cpp` and its header in `include/core/Score.h`. The entry point is `src/main.cpp`.

| Class | Responsibility |
| --- | --- |
| `Game` | Game loop, state transitions, and coordination of gameplay and screens |
| `Gameplay` | Obstacle spawning, difficulty, collisions, and scoring rules |
| `Player` | Flight physics, movement, collision geometry, and sprite animation |
| `Obstacle` | Obstacle geometry, movement, passing detection, and optional coins |
| `Coin` | Vertical animation, collection detection, and rendering |
| `Score` | Current score, high score, and persistence |
| `Renderer` | Background and gameplay scene rendering |
| `TextureManager` | Texture loading and cleanup |
| `ScorePopupManager` | Floating score popup animation and drawing |
| `MainMenu`, `InstructionsScreen`, `PauseMenu`, `GameOverScreen` | Screen layout, drawing, and input |
| `HUD` | In-game score display |
| `AudioManager` | Loading, playback, and cleanup for music and sound effects, plus music volume control |
| `Button` | Reusable button rendering, hover effects, and click detection |

The game loop separates updates from rendering. An enumerated game state controls transitions between the main menu, instructions, gameplay, pause, and game over.

## Build and run

### Requirements

- A C++17-compatible compiler
- raylib
- CMake (3.16 or newer)
- Ninja

### Windows (MSYS2 UCRT64)

Install [MSYS2](https://www.msys2.org/), open its **UCRT64** terminal, and install the required packages:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```

Make sure `C:\msys64\ucrt64\bin` is in your Windows PATH.

Download or clone this repository and open a PowerShell terminal in its root directory. Configure the project:

```powershell
cmake -S . -B build -G Ninja "-DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe" "-DCMAKE_PREFIX_PATH=C:/msys64/ucrt64"
```

Build it:

```powershell
cmake --build build
```

Run the game:

```powershell
.\build\game.exe
```

> Run the executable from the repository root so the relative paths to textures and audio assets resolve correctly. Adjust the MSYS2 path in these commands if your installation is in a different location.

## Learning objectives

This project provided practical experience with:

- Encapsulation, composition, and separation of responsibilities.
- Real-time game loops and frame-rate-independent movement using delta time.
- Game state management and event-driven input.
- Dynamic containers, `std::optional`, and standard library algorithms.
- Collision detection, sprite animation, and procedural obstacle generation.
- Texture and audio resource management.
- Local data persistence, debugging, and build automation.

## Future improvements

- Introduce automated tests for score and difficulty rules.
- Persist music volume across application sessions.
- Add portable release builds for easier installation.

## Author

**Emanuel Toledo** — Computer Science undergraduate at the Federal University of Juiz de Fora (UFJF), Brazil.

Developed as a personal learning and portfolio project, with AI assistance during development and asset creation.

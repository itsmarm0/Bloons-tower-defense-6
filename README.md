# C++ Tower Defense Prototype

An academic C++17 and SFML project exploring real-time game programming through a grid-based tower-defense simulation. The project separates map handling, game state, enemy movement, wave scheduling, tower behaviour, projectile rendering and interface management into dedicated modules.

The repository contains the original academic fan-project implementation. This maintenance update improves its general-purpose C++ systems; it is not an official game or a reproduction distributed with proprietary game assets.

## Technical features

- Grid map loading with rectangular-grid validation and clear error messages
- Breadth-first search (BFS) distance field for deterministic routing to the exit
- Bounds-checked tower placement and consistent row/column coordinates
- Timer-based movement, wave spawning and enemy interactions
- Polymorphic tower implementations, targeting and visual projectiles
- Centralized tower prices and cached interface textures
- Automated, graphics-independent map tests

## Build and run

Requirements: a C++17 compiler, GNU Make, and compatible SFML **2.x** development headers and libraries (graphics, window, system and audio modules). The existing project uses the SFML 2 API; SFML 3 would require a separate migration.

From the repository root:

```bash
make
./bin/tower_defense
```

On Windows, use a compatible C++ toolchain and SFML 2.x library installation. The Makefile assumes a GNU-style build environment. Adjust include/library paths to match your installation if SFML is not on the compiler's default search path. Run from the repository root so relative asset paths resolve.

Select a tower from the side panel and click an empty buildable cell. Escape closes the game. The first wave begins automatically. The HUD shows available funds (labelled Score in the original interface), lives and wave progression.

## Run the tests

The map module uses only the C++ standard library, so these tests run **without SFML**:

```bash
make test
```

The twelve fixtures cover route traversal, branching paths, rectangular-map dimensions, bounds checking, Windows line endings, missing/duplicate start and finish markers, unrecognized cells, empty rows and unreachable exits. The existing repository map was also checked separately and successfully reached its exit.

## Project layout

| Path | Purpose |
|---|---|
| `include/` | Class interfaces and configuration |
| `src/` | Game, map, rendering, movement and UI implementations |
| `assets/` | Existing map and visual resources |
| `tests/map_tests.cpp` | Independent map validation and routing tests |
| `Makefile` | Build and test targets |

Map format: S = entrance, F = exit, O = route, - = buildable cell. Coordinates throughout map logic use (row, column). Incoming positions follow a shortest valid route to the exit, rather than the original direction-first heuristic.

## Maintenance notes

The updated map code is verified with GCC 14 and the test suite passes. The full SFML graphical build and gameplay require testing on a computer with SFML 2.x installed. The rendering, movement and UI changes have been reviewed but not exercised in an actual SFML window for this update.

No new third-party graphics or audio are included. The previous background music is disabled by default. Review the provenance and permissions of the existing fonts, sprites, maps and music before redistributing them; use your own or appropriately licensed assets for an independent portfolio release.

Original academic project by Maryam Mohammadi.

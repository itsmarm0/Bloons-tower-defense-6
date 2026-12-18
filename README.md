# C++ Tower Defense Game Prototype

A grid-based tower defense game prototype developed using C++17 and SFML, exploring real-time gameplay programming, pathfinding, object-oriented design, and modular game architecture.

Originally developed as a university project, the game was later revisited to improve its routing system, code organization, resource management, and reliability.

## Project Overview

The player places defensive towers across a grid-based map to prevent waves of enemies from reaching the exit.

The project focuses on implementing core tower defense mechanics while exploring how different gameplay systems interact within a real-time game environment.

## Features

- Grid-based map and tower placement system
- Enemy pathfinding using Breadth-First Search (BFS)
- Automated enemy wave spawning
- Multiple tower implementations using polymorphism
- Tower targeting and projectile rendering
- Timer-based enemy movement and interactions
- Currency, lives, and wave management
- Interactive tower selection panel and HUD
- Texture caching and centralized tower pricing
- Automated map validation and pathfinding tests

## Gameplay

Enemies enter the map and follow a predefined network of paths toward the exit.

The player selects towers from the side panel and places them on available grid cells. Towers target enemies automatically, while the interface displays available funds, remaining lives, and wave progression.

### Controls

| Input | Action |
|---|---|
| Left Mouse Button | Select and place towers |
| Escape | Exit the game |

Enemy waves begin automatically when the game starts.

## Technologies Used

| Technology | Purpose |
|---|---|
| C++17 | Core game programming |
| SFML 2.x | Graphics, rendering, input, and audio |
| GNU Make | Build automation |
| C++ Standard Library | Data structures, algorithms, and utility functions |
| Breadth-First Search | Enemy pathfinding |

## Technical Implementation

The project is organized into dedicated modules responsible for map management, enemy movement, tower behaviour, wave scheduling, rendering, and interface management.

### Pathfinding

Enemy routing uses a Breadth-First Search (BFS) distance field to calculate shortest valid paths toward the exit.

This replaces the original direction-based routing approach with a more predictable system that supports branching paths and detects unreachable destinations.

### Tower System

Towers are implemented using object-oriented programming and polymorphism, allowing different tower behaviours to share a common architecture.

The system manages tower placement, targeting, projectile rendering, and pricing.

### Map Management

The map system loads and validates grid-based layouts, checks placement boundaries, and maintains consistent row and column coordinates.

Maps use a simple character-based format:

| Symbol | Description |
|---|---|
| `S` | Enemy entrance |
| `F` | Exit |
| `O` | Enemy path |
| `-` | Buildable cell |

### Resource Management

Interface textures are cached to reduce unnecessary resource loading. Tower prices are centralized to simplify configuration and future gameplay balancing.

### Game State and Interface

Dedicated systems manage enemy waves, available funds, remaining lives, tower selection, and interface updates.

## Getting Started

### Requirements

- C++17-compatible compiler
- SFML 2.x
- GNU Make

The project uses the SFML 2 API and is not currently compatible with SFML 3 without migration.

### Build and Run

From the repository root:

```bash
make
./bin/tower_defense
```

Windows users will need a compatible C++ toolchain and SFML installation. Include and library paths may need to be adjusted depending on the local development environment.

Run the executable from the repository root to ensure relative asset paths resolve correctly.

## Repository Structure

| Directory / File | Description |
|---|---|
| `include/` | Class interfaces and configuration |
| `src/` | Gameplay systems, map logic, rendering, and UI |
| `assets/` | Map files and visual resources |
| `tests/map_tests.cpp` | Automated map and pathfinding tests |
| `Makefile` | Build and test configuration |

## Testing

The project includes twelve automated test fixtures covering:

- Shortest-path traversal
- Branching paths
- Rectangular map dimensions
- Grid boundary validation
- Invalid map configurations
- Missing or duplicate entrance and exit markers
- Unreachable destinations
- Cross-platform line ending compatibility

The map and pathfinding tests are independent of SFML and can be executed using:

```bash
make test
```

The updated map implementation was successfully tested using GCC 14, including validation of the existing game map.

## Development Highlights

Revisiting this project provided an opportunity to improve the original implementation while maintaining its core gameplay mechanics.

The main improvements focused on replacing heuristic enemy routing with BFS, strengthening map validation, improving coordinate consistency, organizing shared configuration, and introducing automated tests.

The project demonstrates practical experience in C++ programming, object-oriented design, data structures, algorithms, debugging, and real-time game systems.

## Current Status

The map and pathfinding systems have been tested successfully. The updated graphical implementation requires further build and gameplay testing in an environment with SFML 2.x installed.

## Future Improvements

- Additional tower types and upgrade systems
- Expanded enemy behaviours
- Improved wave progression and difficulty balancing
- Sprite animations and visual effects
- Interactive map editor
- Improved menus and interface design
- Expanded gameplay testing
- Migration to SFML 3

## Project Disclaimer

This is an independent academic fan project created for educational purposes. It is not affiliated with or endorsed by any commercial game developer.

Existing third-party assets should be reviewed for licensing and distribution permissions before any public release.

## Author

**Maryam Mohammadi**

[GitHub](https://github.com/itsmarm0)

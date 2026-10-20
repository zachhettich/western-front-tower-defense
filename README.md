# The Western Front

A tower defence game written in C++ with wxWidgets, built as a team project at Western University (Jan to Apr 2026).

Enemies come in waves along a fixed path. The player places towers on a grid to stop them before they reach the exit. Defeating enemies earns money, which can be spent on new towers or on upgrading and selling existing ones. If enemies get through, the player loses health, and the game ends when health reaches zero.

## Features

- Grid-based map with valid and invalid build tiles
- Several tower types with automatic targeting and projectiles
- Multiple enemy types, including fast, armoured and tank units
- Wave manager that sends enemies in successive waves
- Money system for buying, upgrading and selling towers
- Side panel UI for selecting and managing towers

## Design

The code is split into small classes for the map (`TileMap`, `Tile`, `Level`), enemies and pathing (`EnemyPathing`, `WaveManager`), combat (`TowerCombat`, `Projectile`) and game state (`PlayerState`, `GameState`). A UML diagram is included in the repo, and generated class documentation is in `docs/html`.

## Building and running

You need CMake and wxWidgets installed.

```bash
mkdir build
cd build
cmake ..
make
./group36
```

## How to play

1. Pick a tower type from the side panel.
2. Click a valid tile on the grid to place it. Towers attack enemies in range on their own.
3. Earn money by defeating enemies, then place more towers or click an existing tower to upgrade or sell it.
4. Survive every wave. If your health hits zero, the game ends.

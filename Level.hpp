/**
 * @brief Manages the overall game level, including gameplay logic and state.
 * 
 * The Level class is responsible for coordinating all major systems in the game:
 * - Player state (HP, money)
 * - Tower placement, selection, selling, and upgrading
 * - Enemy waves and progression
 * - Combat system (towers, enemies, projectiles)
 * - Map and path handling
 * 
 * It acts as the central controller for the game logic during gameplay.
 * 
 * @author Ngoc Han Pham, Jalin Anthony Xavier Springer, Gurshaan Singh Deol
 */
#ifndef LEVEL_H
#define LEVEL_H

#include <memory>
#include <vector>
#include "EnemyPathing.hpp"
#include "GameState.hpp"
#include "PlayerState.hpp"
#include "Projectile.hpp"
#include "TileMap.hpp"
#include "TowerCombat.hpp"
#include "WaveManager.hpp"

class Level {
public:
    static constexpr int GRID_ROWS = 10;
    static constexpr int GRID_COLS = 14;
    static constexpr float BASE_CELL_SIZE = 48.0f;
    /**
     * @brief Represents a tower placed on the grid.
     * 
     * Stores the grid position and the associated tower object.
     */
    struct PlacedTower {
        int row {0};
        int col {0};
        std::shared_ptr<td::Tower> tower;
    };

    Level();
    /**
     * @brief Initializes the level state.
     * 
     * Sets up the map, path, and initial game state.
     */
    void init();
    /**
     * @brief Updates the level state each frame.
     * 
     * Handles enemy updates, combat resolution, and game state transitions.
     * 
     * @param dt Time elapsed since last update (in seconds)
     */
    void update(float dt);

    /**
     * @brief Updates the level state each frame.
     * 
     * Handles enemy updates, combat resolution, and game state transitions.
     * 
     * @param dt Time elapsed since last update (in seconds)
     */
    bool startWave();
    /**
     * @brief Places a tower on the grid.
     * 
     * @param row Grid row
     * @param col Grid column
     * @param type Type of tower to place
     * @return true if placement was successful, false otherwise
     */
    bool placeTower(int row, int col, td::TowerType type);
    /**
     * @brief Selects a tower at the given grid position.
     * 
     * @param row Grid row
     * @param col Grid column
     * @return true if a tower was found and selected
     */
    bool selectTowerAt(int row, int col);
    /**
     * @brief Clears the currently selected tower.
     */
    void clearSelectedTower();
    /**
     * @brief Sells the currently selected tower.
     * 
     * Refunds money to the player and removes the tower.
     * 
     * @return true if a tower was successfully sold
     */
    bool sellSelectedTower();
    /**
     * @brief Upgrades the currently selected tower.
     * 
     * Increases tower stats at a cost.
     * 
     * @return true if upgrade was successful
     */
    bool upgradeSelectedTower();

    /**
     * @brief Gets the currently selected tower.
     * 
     * @return Pointer to the selected tower, or nullptr if none selected
     */
    td::Tower* getSelectedTower() const;
    /**
     * @brief Checks if a tower is currently selected.
     * 
     * @return true if a tower is selected
     */
    bool hasSelectedTower() const;
    /**
     * @brief Checks if a tower is currently selected.
     * 
     * @return true if a tower is selected
     */
    int getSelectedTowerRefund() const;

    /**
     * @brief Checks if a tile is part of the path.
     * 
     * @param row Grid row
     * @param col Grid column
     * @return true if the tile is a path tile
     */
    bool isPathTile(int row, int col) const;
    /**
     * @brief Checks if a tile can be used for tower placement.
     * 
     * @param row Grid row
     * @param col Grid column
     * @return true if placement is allowed
     */
    bool isPlaceable(int row, int col) const;

    int getMoney() const;
    int getHp() const;
    int getWaveNumber() const;
    int getTotalWaves() const;
    bool isWaveActive() const;
    bool isGameOver() const;
    GameState getState() const;

    const PlayerState& getPlayer() const;
    const TileMap& getMap() const;
    const Path& getPath() const;
    const std::vector<PlacedTower>& getPlacedTowers() const;
    const std::vector<std::shared_ptr<td::Enemy>>& getEnemies() const;
    const std::vector<std::shared_ptr<td::Projectile>>& getProjectiles() const;
    const std::vector<td::ExplosionEffect>& getExplosions() const;

private:
    TileMap map_;
    Path path_;
    WaveManager waveMgr_;
    PlayerState player_;
    td::CombatSystem combat_;
    std::vector<PlacedTower> placedTowers_;
    GameState state_;
    int selectedTowerIndex_;

    void initializePathTiles();
    td::Vec2 gridToWorldCenter(int row, int col) const;
};

#endif
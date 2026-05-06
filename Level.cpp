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
 * @author Ngoc Han Pham, Jalin Anthony Xavier Springer, Gurshan Singh Deol
 */

#include "Level.hpp"

namespace {
constexpr int kStartingHp = 20;
constexpr int kStartingMoney = 650;
}
/**
 * @brief Constructs the Level object with initial values.
 * 
 * Initializes the grid, player state, and sets the game state to Menu.
 * Also initializes the selected tower index to -1 (no selection).
 */
Level::Level()
    : map_(GRID_COLS, GRID_ROWS),
      player_(kStartingHp, kStartingMoney),
      state_(GameState::Menu),
      selectedTowerIndex_(-1) {
}
/**
 * @brief Initializes the level for gameplay.
 * 
 * Sets up the path, initializes the wave manager, configures map tiles,
 * and transitions the game state to Playing.
 */
void Level::init() {
    path_ = Path::makePrototypePath();
    waveMgr_.init();
    initializePathTiles();
    state_ = GameState::Playing;
    selectedTowerIndex_ = -1;
}
/**
 * @brief Updates the game state each frame.
 * 
 * Handles:
 * - Combat updates (enemies, towers, projectiles)
 * - Reward collection
 * - HP reduction from leaked enemies
 * - Wave progression
 * - Game over or victory conditions
 * 
 * @param dt Delta time since last frame
 */
void Level::update(float dt) {
    if (state_ != GameState::Playing) {
        return;
    }

    combat_.update(dt, path_);
    player_.addMoney(combat_.collectRewards());

    const int leakedDamage = combat_.collectLeaks();
    if (leakedDamage > 0) {
        player_.loseHp(leakedDamage);
    }

    waveMgr_.update(dt, combat_, path_);

    if (player_.isDead()) {
        state_ = GameState::Defeat;
    } else if (waveMgr_.allComplete() && combat_.getEnemies().empty()) {
        state_ = GameState::Victory;
    }
}
/**
 * @brief Starts a new enemy wave.
 * 
 * @return true if the wave started successfully, false otherwise
 */
bool Level::startWave() {
    if (state_ != GameState::Playing) {
        return false;
    }

    waveMgr_.startWave(combat_);
    return true;
}
/**
 * @brief Places a tower on the grid.
 * 
 * Checks placement validity, deducts cost, and adds the tower
 * to both the combat system and internal tracking.
 * 
 * @param row Grid row
 * @param col Grid column
 * @param type Type of tower to place
 * @return true if placement was successful
 */
bool Level::placeTower(int row, int col, td::TowerType type) {
    if (state_ != GameState::Playing || !map_.isPlaceable(col, row)) {
        return false;
    }

    std::shared_ptr<td::Tower> tower;
    const td::Vec2 worldPos = gridToWorldCenter(row, col);

    switch (type) {
        case td::TowerType::Gun:
            tower = std::make_shared<td::GunTower>(worldPos);
            break;
        case td::TowerType::Cannon:
            tower = std::make_shared<td::CannonTower>(worldPos);
            break;
        case td::TowerType::LongRange:
            tower = std::make_shared<td::LongRangeTower>(worldPos);
            break;
        case td::TowerType::Tack:
            tower = std::make_shared<td::TackTower>(worldPos);
            break;
    }

    if (!tower) {
        return false;
    }

    if (!player_.spend(tower->getCost())) {
        return false;
    }

    if (!map_.placeTower(col, row)) {
        player_.addMoney(tower->getCost());
        return false;
    }

    combat_.addTower(tower);
    placedTowers_.push_back({row, col, tower});
    selectedTowerIndex_ = static_cast<int>(placedTowers_.size()) - 1;
    return true;
}
/**
 * @brief Selects a tower at a given grid position.
 * 
 * @param row Grid row
 * @param col Grid column
 * @return true if a tower was found and selected
 */
bool Level::selectTowerAt(int row, int col) {
    for (int i = 0; i < static_cast<int>(placedTowers_.size()); ++i) {
        if (placedTowers_[i].row == row && placedTowers_[i].col == col) {
            selectedTowerIndex_ = i;
            return true;
        }
    }

    selectedTowerIndex_ = -1;
    return false;
}
/**
 * @brief Clears the currently selected tower.
 */
void Level::clearSelectedTower() {
    selectedTowerIndex_ = -1;
}
/**
 * @brief Sells the currently selected tower.
 * 
 * Refunds money, removes the tower from the map and combat system.
 * 
 * @return true if a tower was successfully sold
 */
bool Level::sellSelectedTower() {
    if (!hasSelectedTower()) {
        return false;
    }

    const PlacedTower towerInfo = placedTowers_[selectedTowerIndex_];
    player_.addMoney(towerInfo.tower->getSellValue());
    map_.removeTower(towerInfo.col, towerInfo.row);
    combat_.removeTower(towerInfo.tower);

    placedTowers_.erase(placedTowers_.begin() + selectedTowerIndex_);
    selectedTowerIndex_ = -1;
    return true;
}
/**
 * @brief Upgrades the selected tower.
 * 
 * Deducts upgrade cost and increases tower stats if possible.
 * 
 * @return true if upgrade was successful
 */
bool Level::upgradeSelectedTower() {
    td::Tower* tower = getSelectedTower();
    if (!tower || !tower->canUpgrade()) {
        return false;
    }

    const int upgradeCost = tower->getUpgradeCost();
    if (!player_.spend(upgradeCost)) {
        return false;
    }

    tower->upgrade();
    return true;
}
/**
 * @brief Gets the currently selected tower.
 * 
 * @return Pointer to selected tower, or nullptr if none selected
 */
td::Tower* Level::getSelectedTower() const {
    if (!hasSelectedTower()) {
        return nullptr;
    }
    return placedTowers_[selectedTowerIndex_].tower.get();
}
/**
 * @brief Checks if a tower is currently selected.
 * 
 * @return true if a tower is selected
 */
bool Level::hasSelectedTower() const {
    return selectedTowerIndex_ >= 0 && selectedTowerIndex_ < static_cast<int>(placedTowers_.size());
}
/**
 * @brief Gets refund value of selected tower.
 * 
 * @return Refund amount, or 0 if no tower selected
 */
int Level::getSelectedTowerRefund() const {
    const td::Tower* tower = getSelectedTower();
    return tower ? tower->getSellValue() : 0;
}

bool Level::isPathTile(int row, int col) const {
    return map_.isPath(col, row);
}

bool Level::isPlaceable(int row, int col) const {
    return map_.isPlaceable(col, row);
}

int Level::getMoney() const {
    return player_.getMoney();
}

int Level::getHp() const {
    return player_.getHp();
}

int Level::getWaveNumber() const {
    return waveMgr_.getWaveNumber();
}

int Level::getTotalWaves() const {
    return waveMgr_.getTotalWaves();
}

bool Level::isWaveActive() const {
    return waveMgr_.isWaveActive(combat_);
}

bool Level::isGameOver() const {
    return state_ == GameState::Defeat || state_ == GameState::Victory;
}

GameState Level::getState() const {
    return state_;
}

const PlayerState& Level::getPlayer() const {
    return player_;
}

const TileMap& Level::getMap() const {
    return map_;
}

const Path& Level::getPath() const {
    return path_;
}

const std::vector<Level::PlacedTower>& Level::getPlacedTowers() const {
    return placedTowers_;
}

const std::vector<std::shared_ptr<td::Enemy>>& Level::getEnemies() const {
    return combat_.getEnemies();
}

const std::vector<std::shared_ptr<td::Projectile>>& Level::getProjectiles() const {
    return combat_.getProjectiles();
}

const std::vector<td::ExplosionEffect>& Level::getExplosions() const {
    return combat_.getExplosions();
}

void Level::initializePathTiles() {
    for (int row = 0; row < GRID_ROWS; ++row) {
        for (int col = 0; col < GRID_COLS; ++col) {
            map_.setTileType(col, row, TileType::Troop);
        }
    }

    const int r1 = GRID_ROWS / 2;
    const int r2 = GRID_ROWS / 4;
    const int r3 = (3 * GRID_ROWS) / 4;
    const int c1 = GRID_COLS / 4;
    const int c2 = (2 * GRID_COLS) / 3;

    for (int col = 0; col <= c1; ++col) {
        map_.setTileType(col, r1, TileType::Path);
    }
    for (int row = r2; row <= r1; ++row) {
        map_.setTileType(c1, row, TileType::Path);
    }
    for (int col = c1; col <= c2; ++col) {
        map_.setTileType(col, r2, TileType::Path);
    }
    for (int row = r2; row <= r3; ++row) {
        map_.setTileType(c2, row, TileType::Path);
    }
    for (int col = c2; col < GRID_COLS; ++col) {
        map_.setTileType(col, r3, TileType::Path);
    }
}

td::Vec2 Level::gridToWorldCenter(int row, int col) const {
    return td::Vec2{
        (static_cast<float>(col) + 0.5f) * BASE_CELL_SIZE,
        (static_cast<float>(row) + 0.5f) * BASE_CELL_SIZE
    };
}
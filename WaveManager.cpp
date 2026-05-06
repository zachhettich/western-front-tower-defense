/**
 * @author Abigail Kate L'Estrange, Zachary Alexander Hettich, Gurshaan Singh Deol
 * @brief Implementation of WaveManager class for enemy wave logic
 *
 * This file contains the implementation of the WaveManager class
 * It is responsible for initializing, spawning, and managing waves of enemies
 */

#include "WaveManager.hpp"

/**
 * @brief Initializes the enemy waves
 *
 * Clears existing waves and sets up wave configurations
 *
 * @return void
 */
void WaveManager::init() {
    waves.clear();

    // Wave 1: Still easy, but slightly more soldiers
    waves.push_back({{
        {td::EnemyType::Soldier, 8}
    }, 0.5f});
    
    // Wave 2: More soldiers, faster spawn
    waves.push_back({{
        {td::EnemyType::Soldier, 15}
    }, 0.35f});
    
    // Wave 3: Introduce FastWalker in larger numbers, mixed with soldiers
    waves.push_back({{
        {td::EnemyType::Soldier, 10},
        {td::EnemyType::FastWalker, 5}
    }, 0.5f});
    
    // Wave 4: Introduce ArmouredWalker, more soldiers
    waves.push_back({{
        {td::EnemyType::Soldier, 15},
        {td::EnemyType::ArmouredWalker, 4}
    }, 0.35f});
    
    // Wave 5: Good mix, increased numbers and faster spawns
    waves.push_back({{
        {td::EnemyType::Soldier, 12},
        {td::EnemyType::FastWalker, 8},
        {td::EnemyType::ArmouredWalker, 5}
    }, 0.28f});
    
    // Wave 6: First Tank, supported by a significant number of other enemies
    waves.push_back({{
        {td::EnemyType::Soldier, 20},
        {td::EnemyType::FastWalker, 10},
        {td::EnemyType::Tank, 1}
    }, 0.3f});
    
    // Wave 7: Heavy FastWalker swarm with some armoured support
    waves.push_back({{
        {td::EnemyType::FastWalker, 25},
        {td::EnemyType::ArmouredWalker, 7}
    }, 0.2f});
    
    // Wave 8: Multiple Tanks and ArmouredWalkers, sustained pressure
    waves.push_back({{
        {td::EnemyType::Tank, 3},
        {td::EnemyType::Soldier, 15},
        {td::EnemyType::ArmouredWalker, 7}

    }, 1.0f});

    // Wave 9: Intense mix, high numbers of all but Tanks
    waves.push_back({{
        {td::EnemyType::Soldier, 25},
        {td::EnemyType::FastWalker, 15},
        {td::EnemyType::ArmouredWalker, 12},
        {td::EnemyType::Tank, 2}
    }, 0.25f});

    // Wave 10: Ultimate challenge - many strong enemies, very fast spawns
    waves.push_back({{
        {td::EnemyType::Tank, 1},
        {td::EnemyType::Soldier, 30},
        {td::EnemyType::Tank, 2},
        {td::EnemyType::FastWalker, 20},
        {td::EnemyType::ArmouredWalker, 15},
        {td::EnemyType::Tank, 5},

    }, 0.30f});
    
    reset();
}

/**
 * @brief Resets wave manager state
 *
 * Resets all internal counters and flags to restart wave progression
 *
 * @return void
 */
void WaveManager::reset() {
    waveNumber = 0;
    spawning = false;
    waveStarted = false;
    spawnTimer = 0.0f;
    groupNumber = 0;
    spawnedInGroup = 0;
}

/**
 * @brief Checks conditions and starts next wave if they're met
 *
 * Checks conditions so to start next wave: 
 * no current spawning, no living enemies, next wave exists
 *
 * @param combat Reference to the combat system managing active enemies
 * @return void
 */
void WaveManager::startWave(const td::CombatSystem& combat) {
    if (spawning || waveNumber >= static_cast<int>(waves.size())) return;
    
    if (!combat.getEnemies().empty()) return;
    
    spawning = true;
    waveStarted = true;
    spawnTimer = 0.0f;
    groupNumber = 0;
    spawnedInGroup = 0;
}

/**
 * @brief Updates wave spawning logic
 *
 * Spawning enemies based on the current wave configuration
 * Progress to the next wave if all enemies are killed
 *
 * @param dt Delta time since last update
 * @param combat Reference to combat system for adding enemies
 * @param path Path enemies will follow
 * @return void
 */
void WaveManager::update(float dt, td::CombatSystem& combat, const Path& path) {
    if (waveNumber >= static_cast<int>(waves.size())) return;

    Wave& wave = waves[waveNumber];

    // If currently spawning, keep spawning enemies
    if (spawning) {
        spawnTimer += dt;

        if (groupNumber < static_cast<int>(wave.groups.size())) {
            SpawnInfo& group = wave.groups[groupNumber];

            if (spawnTimer >= wave.spawnDelay && spawnedInGroup < group.count) {
                spawnTimer = 0.0f;

                std::shared_ptr<td::Enemy> enemy;
                PathPoint start = path.getPositionAt(0.0f);

                td::Vec2 spawnPos;
                spawnPos.x = start.x;
                spawnPos.y = start.y;

                switch (group.type) {
                    case td::EnemyType::Soldier:
                        enemy = std::make_shared<td::EnemySoldier>(spawnPos);
                        break;
                    case td::EnemyType::Tank:
                        enemy = std::make_shared<td::EnemyTank>(spawnPos);
                        break;
                    case td::EnemyType::ArmouredWalker:
                        enemy = std::make_shared<td::EnemyArmouredWalker>(spawnPos);
                        break;
                    case td::EnemyType::FastWalker:
                        enemy = std::make_shared<td::EnemyFastWalker>(spawnPos);
                        break;
                }

                combat.addEnemy(enemy);
                spawnedInGroup++;
            }

            if (spawnedInGroup >= group.count) {
                groupNumber++;
                spawnedInGroup = 0;
            }
        }

        // Finished spawning all groups for this wave
        if (groupNumber >= static_cast<int>(wave.groups.size())) {
            spawning = false;
        }
    }

    // Only advance to next wave after all enemies are gone
    if (waveStarted && !spawning && combat.getEnemies().empty()) {
        waveNumber++;
        waveStarted = false;
        groupNumber = 0;
        spawnedInGroup = 0;
        spawnTimer = 0.0f;
    }
}

/**
 * @brief Checks if enemies are currently spawning
 *
 * @return true If spawning is in progress
 * @return false Otherwise
 */
bool WaveManager::isSpawning() const {
    return spawning;
}

/**
 * @brief Determines if wave is currently active
 *
 * Wave is active if enemies are spawning or still are alive
 *
 * @param combat Reference to combat system
 * @return true If wave is active
 * @return false Otherwise
 */
bool WaveManager::isWaveActive(const td::CombatSystem& combat) const {
    return spawning || !combat.getEnemies().empty();
}

/**
 * @brief Checks if the current wave has ended
 *
 * Checks conditions for ended wave:
 * Started previously, no enemies are spawning, no enemies remain alive
 *
 * @param combat Reference to combat system
 * @return true If wave is finished
 * @return false Otherwise
 */
bool WaveManager::isWaveFinished(const td::CombatSystem& combat) const {
    return !waveStarted && !spawning && combat.getEnemies().empty() && waveNumber > 0;
}

/**
 * @brief Checks if all waves are completed
 *
 * @return true If all waves are complete
 * @return false Otherwise
 */
bool WaveManager::allComplete() const {
    return waveNumber >= static_cast<int>(waves.size()) && !spawning;
}

/**
 * @brief Gets the current wave number
 *
 * @return int Current wave number
 */
int WaveManager::getWaveNumber() const {
    if (waves.empty()) return 0;
    if (waveNumber >= static_cast<int>(waves.size())) {
        return static_cast<int>(waves.size());
    }
    return waveNumber + 1;
}

/**
 * @brief Gets the total number of waves
 *
 * @return int Total wave count
 */
int WaveManager::getTotalWaves() const {
    return static_cast<int>(waves.size());
}

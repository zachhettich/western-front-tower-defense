/**
 * @author Abigail Kate L'Estrange, Zachary Alexander Hettich, Gurshaan Singh Deol
 * @brief Definition of WaveManager class for enemy wave logic
 *
 * This file contains the definition of the WaveManager class,
 * which is responsible for managing the progression and spawning
 * of enemy waves in the game.
 */

#ifndef WAVEMANAGER_HPP
#define WAVEMANAGER_HPP

#include <memory>
#include <vector>
#include "EnemyPathing.hpp"
#include "TowerCombat.hpp"

/**
 * @brief Manages the spawning and progression of enemy waves.
 *
 * The WaveManager class handles the configuration, initiation, and
 * updating of enemy waves. It tracks the current wave number,
 * manages enemy spawning based on defined groups and delays,
 * and determines when a wave is complete or all waves are finished.
 */
class WaveManager {
private:
    /**
     * @brief Structure to define information for spawning a group of enemies.
     */
    struct SpawnInfo {
        td::EnemyType type; /**< The type of enemy to spawn. */
        int count;          /**< The number of enemies of this type to spawn. */
    };

    /**
     * @brief Structure to define a single wave of enemies.
     */
    struct Wave {
        std::vector<SpawnInfo> groups; /**< A list of enemy groups to spawn in this wave. */
        float spawnDelay;              /**< The delay between spawning individual enemies within a group. */
    };

    std::vector<Wave> waves;        /**< Collection of all defined waves. */
    int waveNumber = 0;             /**< Current wave number (0-indexed). */
    bool spawning = false;          /**< Flag indicating if enemies are currently being spawned. */
    bool waveStarted = false;       /**< Flag indicating if the current wave has officially started. */
    float spawnTimer = 0.0f;        /**< Timer to control enemy spawn intervals. */
    int groupNumber = 0;            /**< Current group index within the active wave. */
    int spawnedInGroup = 0;         /**< Number of enemies spawned in the current group. */

public:
    /**
     * @brief Initializes the enemy waves.
     *
     * Clears existing waves and sets up wave configurations.
     */
    void init();

    /**
     * @brief Resets wave manager state.
     *
     * Resets all internal counters and flags to restart wave progression.
     */
    void reset();

    /**
     * @brief Checks conditions and starts the next wave if they're met.
     *
     * Conditions for starting the next wave include:
     * no current spawning, no living enemies, and the next wave exists.
     *
     * @param combat Reference to the combat system managing active enemies.
     */
    void startWave(const td::CombatSystem& combat);

    /**
     * @brief Updates wave spawning logic.
     *
     * Spawns enemies based on the current wave configuration.
     * Progresses to the next wave if all enemies are killed.
     *
     * @param dt Delta time since last update.
     * @param combat Reference to combat system for adding enemies.
     * @param path Path enemies will follow.
     */
    void update(float dt, td::CombatSystem& combat, const Path& path);

    /**
     * @brief Checks if enemies are currently spawning.
     *
     * @return true If spawning is in progress.
     * @return false Otherwise.
     */
    bool isSpawning() const;

    /**
     * @brief Determines if a wave is currently active.
     *
     * A wave is active if enemies are spawning or still alive.
     *
     * @param combat Reference to combat system.
     * @return true If a wave is active.
     * @return false Otherwise.
     */
    bool isWaveActive(const td::CombatSystem& combat) const;

    /**
     * @brief Checks if the current wave has ended.
     *
     * Conditions for an ended wave:
     * Started previously, no enemies are spawning, and no enemies remain alive.
     *
     * @param combat Reference to combat system.
     * @return true If the wave is finished.
     * @return false Otherwise.
     */
    bool isWaveFinished(const td::CombatSystem& combat) const;

    /**
     * @brief Checks if all waves are completed.
     *
     * @return true If all waves are complete.
     * @return false Otherwise.
     */
    bool allComplete() const;

    /**
     * @brief Gets the current wave number.
     *
     * @return int Current wave number (1-indexed).
     */
    int getWaveNumber() const;

    /**
     * @brief Gets the total number of waves.
     *
     * @return int Total wave count.
     */
    int getTotalWaves() const;
};

#endif
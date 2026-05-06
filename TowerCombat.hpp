/**
 * @file TowerCombat.hpp
 * @author Jalin Springer, Gurshaan Singh Deol
 * @brief Defines the core combat entities and systems for the tower defense game.
 *
 * This file contains the declarations for all combat-related classes,
 * including the base Enemy and Tower classes, their concrete implementations
 * (e.g., Soldier, GunTower), and the main CombatSystem that manages the
 * simulation. It also defines related data structures and enums.
 */

#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "CombatTypes.hpp"
#include "EnemyPathing.hpp"

namespace td {

class Projectile;

/**
 * @brief Represents a temporary visual effect for an explosion.
 */
struct ExplosionEffect {
    Vec2 position {};      /**< The center position of the explosion. */
    float radius {0.0f};   /**< The radius of the explosion effect. */
    float remainingTime {0.0f}; /**< The duration for which the effect is visible. */
};

/**
 * @brief Enumerates the different types of enemies.
 */
enum class EnemyType {
    Soldier,        /**< A standard, basic enemy. */
    Tank,           /**< A slow, heavily armored enemy. */
    ArmouredWalker, /**< A moderately tough enemy. */
    FastWalker      /**< A quick, lightly armored enemy. */
};

/**
 * @brief Enumerates the different types of towers.
 */
enum class TowerType {
    Gun,        /**< A rapid-fire, single-target tower. */
    Cannon,     /**< A slow-firing tower with splash damage. */
    LongRange,  /**< A high-damage, long-range tower with piercing shots. */
    Tack        /**< A short-range tower that attacks in all directions. */
};

/**
 * @brief Base class for all enemy types in the game.
 *
 * Manages an enemy's health, position, movement, and other core attributes.
 */
class Enemy {
public:
    /**
     * @brief Constructs a generic enemy.
     * @param type The enemy type identifier.
     * @param position The starting world position.
     * @param maxHp The maximum health.
     * @param speed The movement speed along the path.
     * @param reward The gold reward for defeating the enemy.
     * @param leakDamage The damage dealt to the player if the enemy reaches the end.
     */
    Enemy(EnemyType type, Vec2 position, int maxHp, float speed, int reward, int leakDamage);
    virtual ~Enemy() = default;

    /**
     * @brief Updates the enemy's state, primarily its movement.
     * @param dt Time elapsed since the last frame.
     */
    virtual void update(float dt);

    /**
     * @brief Reduces the enemy's health by a given amount.
     * @param amount The amount of damage to inflict.
     */
    void takeDamage(int amount);

    /**
     * @brief Checks if the enemy's health is at or below zero.
     * @return True if the enemy is dead, false otherwise.
     */
    bool isDead() const;

    /**
     * @brief Gets the enemy's progress along the path.
     * @return The distance traveled along the path.
     */
    float getProgress() const;

    /**
     * @brief Gets the enemy's type.
     * @return The EnemyType enum value.
     */
    EnemyType getType() const;

    /**
     * @brief Gets the enemy's current world position.
     * @return A constant reference to the position vector.
     */
    const Vec2& getPosition() const;

    /**
     * @brief Gets the enemy's current health.
     * @return The current HP value.
     */
    int getHp() const;

    /**
     * @brief Gets the enemy's maximum health.
     * @return The maximum HP value.
     */
    int getMaxHp() const;

    /**
     * @brief Gets the enemy's movement speed.
     * @return The speed in units per second.
     */
    float getSpeed() const;

    /**
     * @brief Gets the reward for defeating this enemy.
     * @return The amount of gold granted.
     */
    int getReward() const;

    /**
     * @brief Gets the damage this enemy deals if it leaks.
     * @return The amount of player health to deduct.
     */
    int getLeakDamage() const;

    /**
     * @brief Sets the enemy's world position.
     * @param newPosition The new position vector.
     */
    void setPosition(Vec2 newPosition);

    /**
     * @brief Sets the enemy's progress along the path.
     * @param newProgress The new progress value.
     */
    void setProgress(float newProgress);

protected:
    EnemyType type_;        /**< The type of the enemy. */
    Vec2 position_;         /**< The current world position. */
    int hp_;                /**< The current health. */
    int maxHp_;             /**< The maximum health. */
    float speed_;           /**< The movement speed. */
    int reward_;            /**< The gold reward on death. */
    int leakDamage_;        /**< The damage dealt on leak. */
    float progress_ {0.0f}; /**< The distance traveled along the path. */
};

/**
 * @brief A standard, basic enemy.
 */
class EnemySoldier final : public Enemy {
public:
    /**
     * @brief Constructs a Soldier enemy.
     * @param position The spawn position.
     */
    explicit EnemySoldier(Vec2 position);
};

/**
 * @brief A slow, heavily armored enemy.
 */
class EnemyTank final : public Enemy {
public:
    /**
     * @brief Constructs a Tank enemy.
     * @param position The spawn position.
     */
    explicit EnemyTank(Vec2 position);
};

/**
 * @brief A moderately tough enemy.
 */
class EnemyArmouredWalker final : public Enemy {
public:
    /**
     * @brief Constructs an Armoured Walker enemy.
     * @param position The spawn position.
     */
    explicit EnemyArmouredWalker(Vec2 position);
};

/**
 * @brief A quick, lightly armored enemy.
 */
class EnemyFastWalker final : public Enemy {
public:
    /**
     * @brief Constructs a Fast Walker enemy.
     * @param position The spawn position.
     */
    explicit EnemyFastWalker(Vec2 position);
};

/**
 * @brief Base class for all tower types in the game.
 *
 * Manages a tower's targeting, attacking, upgrades, and other core attributes.
 */
class Tower {
public:
    /**
     * @brief Constructs a generic tower.
     * @param type The tower type identifier.
     * @param position The world position where the tower is placed.
     * @param range The attack range.
     * @param damage The damage per attack.
     * @param fireRate The number of attacks per second.
     * @param cost The initial purchase cost.
     */
    Tower(TowerType type, Vec2 position, float range, int damage, float fireRate, int cost);
    virtual ~Tower() = default;

    /**
     * @brief Updates the tower's state, handling targeting and attacking.
     * @param dt Time elapsed since the last frame.
     * @param enemies A list of all active enemies.
     * @param projectiles A list to add new projectiles to.
     */
    void update(float dt,
                std::vector<std::shared_ptr<Enemy>>& enemies,
                std::vector<std::shared_ptr<Projectile>>& projectiles);

    /**
     * @brief Upgrades the tower to the next level, improving its stats.
     */
    void upgrade();

    /**
     * @brief Calculates the gold returned when selling the tower.
     * @return The sell value.
     */
    int getSellValue() const;

    /**
     * @brief Calculates the cost to upgrade the tower to the next level.
     * @return The upgrade cost.
     */
    int getUpgradeCost() const;

    /**
     * @brief Checks if the tower can be upgraded further.
     * @return True if the tower is not at its maximum level.
     */
    bool canUpgrade() const;

    /**
     * @brief Gets the tower's type.
     * @return The TowerType enum value.
     */
    TowerType getType() const;

    /**
     * @brief Gets the tower's world position.
     * @return A constant reference to the position vector.
     */
    const Vec2& getPosition() const;

    /**
     * @brief Gets the tower's attack range.
     * @return The range in world units.
     */
    float getRange() const;

    /**
     * @brief Gets the tower's damage per attack.
     * @return The damage value.
     */
    int getDamage() const;

    /**
     * @brief Gets the tower's rate of fire.
     * @return The number of attacks per second.
     */
    float getFireRate() const;

    /**
     * @brief Gets the tower's current upgrade level.
     * @return The current level (1-3).
     */
    int getLevel() const;

    /**
     * @brief Gets the tower's current cost basis (initial cost + upgrade costs).
     * @return The total cost invested.
     */
    int getCost() const;

    /**
     * @brief Gets the tower's current target.
     * @return A shared pointer to the target enemy, or nullptr if no target.
     */
    std::shared_ptr<Enemy> getTarget() const;

    /**
     * @brief Clears the current target if it is no longer valid (e.g., dead or out of range).
     */
    void clearInvalidTarget();

protected:
    /**
     * @brief Pure virtual function for performing an attack. Each tower type implements this differently.
     * @param enemies A list of all active enemies.
     * @param projectiles A list to add new projectiles to.
     */
    virtual void attack(std::vector<std::shared_ptr<Enemy>>& enemies,
                        std::vector<std::shared_ptr<Projectile>>& projectiles) = 0;

    /**
     * @brief Finds and acquires the best target from the list of enemies.
     * @param enemies A list of all active enemies.
     * @return A shared pointer to the chosen target, or nullptr if none are valid.
     */
    std::shared_ptr<Enemy> acquireTarget(const std::vector<std::shared_ptr<Enemy>>& enemies) const;

    /**
     * @brief Checks if the tower's attack cooldown has finished.
     * @return True if the tower can attack, false otherwise.
     */
    bool canAttack() const;

    /**
     * @brief Checks if a given enemy is a valid target (alive and in range).
     * @param enemy The enemy to check.
     * @return True if the target is valid, false otherwise.
     */
    bool isTargetValid(const std::shared_ptr<Enemy>& enemy) const;

    /**
     * @brief Deals direct damage to an enemy.
     * @param enemy The target enemy.
     * @param amount The amount of damage to deal.
     */
    void dealDamage(const std::shared_ptr<Enemy>& enemy, int amount) const;

    TowerType type_;                /**< The type of the tower. */
    Vec2 position_;                 /**< The world position of the tower. */
    float range_;                   /**< The attack range. */
    int damage_;                    /**< The damage per attack. */
    float fireRate_;                /**< The number of attacks per second. */
    float cooldownRemaining_ {0.0f};/**< The time remaining before the next attack. */
    int level_ {1};                 /**< The current upgrade level. */
    int cost_;                      /**< The current cost basis. */
    std::shared_ptr<Enemy> target_; /**< The current target enemy. */
};

/**
 * @brief A rapid-fire, single-target tower.
 */
class GunTower final : public Tower {
public:
    /**
     * @brief Constructs a Gun Tower.
     * @param position The placement position.
     */
    explicit GunTower(Vec2 position);

protected:
    /**
     * @brief Fires a single bullet projectile at the target.
     * @param enemies A list of all active enemies.
     * @param projectiles A list to add new projectiles to.
     */
    void attack(std::vector<std::shared_ptr<Enemy>>& enemies,
                std::vector<std::shared_ptr<Projectile>>& projectiles) override;
};

/**
 * @brief A slow-firing tower that deals splash damage.
 */
class CannonTower final : public Tower {
public:
    /**
     * @brief Constructs a Cannon Tower.
     * @param position The placement position.
     */
    explicit CannonTower(Vec2 position);

protected:
    /**
     * @brief Fires an explosive projectile at the target.
     * @param enemies A list of all active enemies.
     * @param projectiles A list to add new projectiles to.
     */
    void attack(std::vector<std::shared_ptr<Enemy>>& enemies,
                std::vector<std::shared_ptr<Projectile>>& projectiles) override;

private:
    float splashRadius_ {48.0f}; /**< The radius of the splash damage. */
};

/**
 * @brief A high-damage, long-range tower with piercing shots.
 */
class LongRangeTower final : public Tower {
public:
    /**
     * @brief Constructs a Long Range Tower.
     * @param position The placement position.
     */
    explicit LongRangeTower(Vec2 position);

protected:
    /**
     * @brief Fires a high-speed, piercing projectile at the target.
     * @param enemies A list of all active enemies.
     * @param projectiles A list to add new projectiles to.
     */
    void attack(std::vector<std::shared_ptr<Enemy>>& enemies,
                std::vector<std::shared_ptr<Projectile>>& projectiles) override;
};

/**
 * @brief A short-range tower that attacks in all directions simultaneously.
 */
class TackTower final : public Tower {
public:
    /**
     * @brief Constructs a Tack Tower.
     * @param position The placement position.
     */
    explicit TackTower(Vec2 position);

protected:
    /**
     * @brief Fires a burst of projectiles in a radial pattern.
     * @param enemies A list of all active enemies.
     * @param projectiles A list to add new projectiles to.
     */
    void attack(std::vector<std::shared_ptr<Enemy>>& enemies,
                std::vector<std::shared_ptr<Projectile>>& projectiles) override;
};

/**
 * @brief Manages all active combat entities and the main game loop for combat.
 *
 * This class holds lists of all enemies, towers, and projectiles. It is responsible
 * for updating each entity, handling interactions, and cleaning up destroyed objects.
 */
class CombatSystem {
public:
    /**
     * @brief Adds a new enemy to the simulation.
     * @param enemy A shared pointer to the enemy to add.
     */
    void addEnemy(const std::shared_ptr<Enemy>& enemy);

    /**
     * @brief Adds a new tower to the simulation.
     * @param tower A shared pointer to the tower to add.
     */
    void addTower(const std::shared_ptr<Tower>& tower);

    /**
     * @brief Removes a tower from the simulation.
     * @param tower A shared pointer to the tower to remove.
     */
    void removeTower(const std::shared_ptr<Tower>& tower);

    /**
     * @brief Updates the entire combat simulation by one frame.
     * @param dt Time elapsed since the last frame.
     * @param path The path that enemies follow.
     */
    void update(float dt, const Path& path);

    /**
     * @brief Collects and resets the pending gold rewards from defeated enemies.
     * @return The total gold collected.
     */
    int collectRewards();

    /**
     * @brief Collects and resets the pending leak damage from escaped enemies.
     * @return The total damage to be applied to the player.
     */
    int collectLeaks();

    /**
     * @brief Removes all dead enemies from the simulation.
     */
    void removeDeadEnemies();

    /**
     * @brief Gets a list of all active enemies.
     * @return A constant reference to the vector of enemies.
     */
    const std::vector<std::shared_ptr<Enemy>>& getEnemies() const;

    /**
     * @brief Gets a list of all active towers.
     * @return A constant reference to the vector of towers.
     */
    const std::vector<std::shared_ptr<Tower>>& getTowers() const;

    /**
     * @brief Gets a list of all active projectiles.
     * @return A constant reference to the vector of projectiles.
     */
    const std::vector<std::shared_ptr<Projectile>>& getProjectiles() const;

    /**
     * @brief Gets a list of all active explosion visual effects.
     * @return A constant reference to the vector of explosion effects.
     */
    const std::vector<ExplosionEffect>& getExplosions() const;

private:
    std::vector<std::shared_ptr<Enemy>> enemies_;       /**< List of active enemies. */
    std::vector<std::shared_ptr<Tower>> towers_;        /**< List of active towers. */
    std::vector<std::shared_ptr<Projectile>> projectiles_; /**< List of active projectiles. */
    std::vector<ExplosionEffect> explosions_;           /**< List of active explosion effects. */
    int pendingRewards_ {0};                            /**< Accumulated gold from defeated enemies. */
    int pendingLeaks_ {0};                              /**< Accumulated damage from escaped enemies. */
};

/**
 * @brief Converts an EnemyType enum to its string representation.
 * @param type The enemy type.
 * @return A string name for the enemy type.
 */
std::string toString(EnemyType type);

/**
 * @brief Converts a TowerType enum to its string representation.
 * @param type The tower type.
 * @return A string name for the tower type.
 */
std::string toString(TowerType type);

/**
 * @brief Prints the current state of the combat system to the console for debugging.
 * @param system The combat system to inspect.
 * @param tick The current simulation tick or frame number.
 */
void printCombatState(const CombatSystem& system, std::size_t tick);

} // namespace td
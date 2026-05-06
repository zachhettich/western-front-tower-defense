/**
 * @author Abigail Kate L'Estrange, Zachary Alexander Hettich, Jalin Anthony Xavier Springer
 * @brief Defines the Projectile class used for handling tower attacks
 *
 * Projectiles fired by towers: they detect collisions with enemies and apply damage
 * Different projectile types work differently and deal different damage
 */
#ifndef PROJECTILE_HPP
#define PROJECTILE_HPP

#include <memory>
#include <vector>
#include "CombatTypes.hpp"

namespace td {

    class Enemy;

    /**
     * @brief Enumeration of projectile types.
     *
     * Defines different projectile actions:
     * Basic single-target projectile
     * Explosive projectile with area damage
     * Projectile with extended range
     * Projectile that can hit multiple enemies
     */
    enum class ProjectileType {
        Gun,
        Cannon,
        LongRange,
        Piercing
    };

    /**
     * @brief Represents a projectile fired by a tower
     *
     * Handles movement, collision detection, damage, effects
     */
    class Projectile {
    public:
        /**
         * @brief Makes a projectile
         *
         * Creates a projectile with type, position, movement direction
         *
         * @param type Type of projectile
         * @param position Initial position of the projectile
         * @param direction Direction vector of movement
         * @param speed Movement speed
         * @param damage Damage dealt to enemies
         * @param radius Collision radius
         * @param pierce Number of enemies the projectile can hit
         * @param explosionRadius Radius of explosion
         */
        Projectile(ProjectileType type,
                   Vec2 position,
                   Vec2 direction,
                   float speed,
                   int damage,
                   float radius,
                   int pierce = 1,
                   float explosionRadius = 0.0f);

        /**
         * @brief Updates the projectile state
         *
         * Moves projectile, checks collisions, effects
         *
         * @param dt Delta time since last update
         * @param enemies List of active enemies
         */
        void update(float dt, std::vector<std::shared_ptr<Enemy>>& enemies);

        /**
         * @brief Checks if the projectile is still active
         *
         * @return true if projectile is alive
         * @return false otherwise
         */
        bool isAlive() const;
        /**
         * @brief Gets current position of projectile
         *
         * @return const Vec2& Reference to projectile position
         */
        const Vec2& getPosition() const;
        /**
         * @brief Gets projectile type
         *
         * @return ProjectileType Type of projectile
         */
        ProjectileType getType() const;

        /**
         * @brief Checks if the projectile exploded
         *
         * @return true if an explosion occurred
         * @return false otherwise
         */
        bool didExplode() const;
        /**
         * @brief Gets position of explosion
         *
         * @return const Vec2& explosion position
         */
        const Vec2& getExplosionPosition() const;
        /**
         * @brief Gets explosion radius
         *
         * @return float Explosion radius
         */
        float getExplosionRadius() const;

    private:
        /**
         * @brief Moves projectile based on its velocity
         *
         * @param dt Delta time
         */
        void move(float dt);
        /**
         * @brief Checks for collisions with enemies
         *
         * Applies damage and handles type logic
         *
         * @param enemies list of active enemies
         */
        void checkHit(std::vector<std::shared_ptr<Enemy>>& enemies);
        /**
         * @brief Triggers an explosion effect
         *
         * Applies area damage to enemies within radius
         *
         * @param enemies list of active enemies
         */
        void explode(std::vector<std::shared_ptr<Enemy>>& enemies);
        /**
         * @brief Determines if the projectile hits the enemy
         *
         * @param enemy enemy to check collision against
         * @return true if the enemy is hit
         * @return false otherwise
         */
        bool hitEnemy(const std::shared_ptr<Enemy>& enemy) const;

    private:
        ProjectileType type_;

        Vec2 position_;
        Vec2 direction_;

        float speed_;
        int damage_;

        float radius_;
        int pierce_;
        float explosionRadius_;

        bool alive_ = true;
        float remainingLife_ = 3.0f;

        bool exploded_ = false;
        Vec2 explosionPosition_ {};
        float spawnedExplosionRadius_ = 0.0f;

        std::vector<std::shared_ptr<Enemy>> hitEnemies_;
    };

}

#endif
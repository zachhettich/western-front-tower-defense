/**
 * @author Abigail Kate L'Estrange, Zachary Alexander Hettich, Jalin Anthony Xavier Springer
 * @brief Implementation of the Projectile class
 *
 * Projectiles fired by towers: they detect collisions with enemies and apply damage
 * Different projectile types work differently and deal different damage
 */
#include "Projectile.hpp"
#include "TowerCombat.hpp"

#include <algorithm>
#include <cmath>

namespace td {

/**
 * @brief Constructs projectile with specified properties
 *
 * Initializes attributes like movement, damage, collision radius
 *
 * @param type Type of projectile
 * @param position Initial position
 * @param direction Direction of movement
 * @param speed Movement speed
 * @param damage Damage dealt on hit
 * @param radius Collision radius
 * @param pierce Number of enemies the projectile can hit
 * @param explosionRadius Explosion radius for area damage
 */
Projectile::Projectile(ProjectileType type,
                       Vec2 position,
                       Vec2 direction,
                       float speed,
                       int damage,
                       float radius,
                       int pierce,
                       float explosionRadius)
    : type_(type),
      position_(position),
      direction_(direction),
      speed_(speed),
      damage_(damage),
      radius_(radius),
      pierce_(pierce),
      explosionRadius_(explosionRadius) {}

/**
 * @brief Updates projectile state
 *
 * Handles life, movement, and collision detection
 *
 * @param dt Delta time since last update
 * @param enemies list of active enemies
 */
void Projectile::update(float dt, std::vector<std::shared_ptr<Enemy>>& enemies) {
    if (!alive_) {
        return;
    }

    remainingLife_ -= dt;
    if (remainingLife_ <= 0.0f) {
        alive_ = false;
        return;
    }

    move(dt);
    checkHit(enemies);
}

/**
 * @brief Moves projectile based on direction and speed
 *
 * Updates the projectile's position
 *
 * @param dt Delta time
 */
void Projectile::move(float dt) {
    position_.x += direction_.x * speed_ * dt;
    position_.y += direction_.y * speed_ * dt;
}

/**
 * @brief Checks whether the projectile hits a given enemy
 *
 * Uses collision detection by distance between projectile and enemy
 *
 * @param enemy enemy to test collision against
 * @return true if collision occurs
 * @return false otherwise
 */
bool Projectile::hitEnemy(const std::shared_ptr<Enemy>& enemy) const {
    if (!enemy || enemy->isDead()) {
        return false;
    }

    constexpr float enemyRadius = 12.0f;
    const float distSq = distanceSquared(position_, enemy->getPosition());
    const float r = radius_ + enemyRadius;
    return distSq <= r * r;
}

/**
 * @brief Checks collisions with enemies and applies damage
 *
 * Prevents multiple hits on the same enemy, applies damage
 *
 * @param enemies list of active enemies
 */
void Projectile::checkHit(std::vector<std::shared_ptr<Enemy>>& enemies) {
    for (auto& enemy : enemies) {
        if (!hitEnemy(enemy)) {
            continue;
        }

        bool alreadyHit = false;
        for (const auto& hit : hitEnemies_) {
            if (hit == enemy) {
                alreadyHit = true;
                break;
            }
        }

        if (alreadyHit) {
            continue;
        }

        hitEnemies_.push_back(enemy);
        enemy->takeDamage(damage_);

        if (type_ == ProjectileType::Cannon) {
            explode(enemies);
            alive_ = false;
            return;
        }

        pierce_--;
        if (pierce_ <= 0) {
            alive_ = false;
            return;
        }
    }
}

/**
 * @brief Triggers an explosion affecting enemies in radius
 *
 * Applies damage to enemies within the explosion radius
 *
 * @param enemies list of active enemies
 */
void Projectile::explode(std::vector<std::shared_ptr<Enemy>>& enemies) {
    exploded_ = true;
    explosionPosition_ = position_;
    spawnedExplosionRadius_ = explosionRadius_;

    const float explosionSq = explosionRadius_ * explosionRadius_;

    for (auto& enemy : enemies) {
        if (!enemy || enemy->isDead()) {
            continue;
        }

        const float distSq = distanceSquared(position_, enemy->getPosition());
        if (distSq <= explosionSq) {
            enemy->takeDamage(damage_);
        }
    }
}

/**
 * @brief Checks if projectile is still alive
 *
 * @return true if the projectile is alive
 * @return false otherwise
 */
bool Projectile::isAlive() const {
    return alive_;
}

/**
 * @brief Gets current position of projectile
 *
 * @return const Vec2& Reference to position
 */
const Vec2& Projectile::getPosition() const {
    return position_;
}

/**
 * @brief Gets projectile type
 *
 * @return ProjectileType Type of projectile
 */
ProjectileType Projectile::getType() const {
    return type_;
}

/**
 * @brief Checks if projectile exploded
 *
 * @return true if explosion occurred
 * @return false otherwise
 */
bool Projectile::didExplode() const {
    return exploded_;
}

/**
 * @brief Gets position of explosion
 *
 * @return const Vec2& Explosion position
 */
const Vec2& Projectile::getExplosionPosition() const {
    return explosionPosition_;
}

/**
 * @brief Gets the explosion radius
 *
 * @return float Explosion radius
 */
float Projectile::getExplosionRadius() const {
    return spawnedExplosionRadius_;
}

}
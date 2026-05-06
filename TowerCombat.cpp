#include "TowerCombat.hpp"
#include "Projectile.hpp"

namespace td {
    /**
     * @author Jalin Anthony Xavier Springer, Gurshaan Singh Deol
     * @brief Implementation of the Tower Combat
     *
     * Implements the combat engine. targeting/attacking/upgrading, reward and leak handling, projectile spawning hookup,
     * enemy movement along the path, and cleanup of dead/leaked enemies.
     */
/**
 * @brief Constructs a generic enemy.
 *
 * Initializes the enemy's type, starting position, health, speed, reward,
 * and leak damage. Progress starts at zero and increases as the enemy moves
 * along the path.
 *
 * @param type The enemy type identifier.
 * @param position The starting world position of the enemy.
 * @param maxHp The maximum and initial health of the enemy.
 * @param speed The movement speed of the enemy in world units per second.
 * @param reward The reward granted when this enemy is destroyed.
 * @param leakDamage The amount of player HP removed if this enemy reaches the end.
 */
Enemy::Enemy(EnemyType type, Vec2 position, int maxHp, float speed, int reward, int leakDamage)
    : type_(type), position_(position), hp_(maxHp), maxHp_(maxHp), speed_(speed), reward_(reward), leakDamage_(leakDamage) {}

/**
 * @brief Advances the enemy along the path.
 *
 * This increases the enemy's progress value based on its speed and the
 * elapsed frame time. Actual screen/world positioning is updated later
 * by the combat system using the path curve.
 *
 * @param dt Time elapsed since the previous frame in seconds.
 */
void Enemy::update(float dt) {
    progress_ += speed_ * dt;
}

/**
 * @brief Applies damage to the enemy.
 *
 * Damage is ignored if the amount is non-positive or the enemy is already dead.
 * Health is clamped so it never goes below zero.
 *
 * @param amount The amount of damage to apply.
 */
void Enemy::takeDamage(int amount) {
    if (amount <= 0 || isDead()) {
        return;
    }
    hp_ = std::max(0, hp_ - amount);
}

/**
 * @brief Checks whether the enemy has been defeated.
 *
 * @return True if the enemy's health is zero or below, false otherwise.
 */
bool Enemy::isDead() const {
    return hp_ <= 0;
}

/**
 * @brief Returns the enemy's current progress along the path.
 *
 * @return The progress value in world/path units.
 */
float Enemy::getProgress() const {
    return progress_;
}

/**
 * @brief Returns the enemy type.
 *
 * @return The enum value representing the enemy type.
 */
EnemyType Enemy::getType() const {
    return type_;
}

/**
 * @brief Returns the enemy's current world position.
 *
 * @return Constant reference to the enemy's position vector.
 */
const Vec2& Enemy::getPosition() const {
    return position_;
}

/**
 * @brief Returns the enemy's current health.
 *
 * @return Current HP value.
 */
int Enemy::getHp() const {
    return hp_;
}

/**
 * @brief Returns the enemy's maximum health.
 *
 * @return Maximum HP value.
 */
int Enemy::getMaxHp() const {
    return maxHp_;
}

/**
 * @brief Returns the enemy's movement speed.
 *
 * @return Speed in world units per second.
 */
float Enemy::getSpeed() const {
    return speed_;
}

/**
 * @brief Returns the reward value granted on kill.
 *
 * @return Reward amount.
 */
int Enemy::getReward() const {
    return reward_;
}

/**
 * @brief Returns the amount of leak damage this enemy causes.
 *
 * @return Leak damage dealt to the player if the enemy escapes.
 */
int Enemy::getLeakDamage() const {
    return leakDamage_;
}

/**
 * @brief Sets the enemy's world position.
 *
 * Used by the combat system to place the enemy on the rendered path based
 * on its progress value.
 *
 * @param newPosition The updated world position.
 */
void Enemy::setPosition(Vec2 newPosition) {
    position_ = newPosition;
}

/**
 * @brief Sets the enemy's path progress directly.
 *
 * @param newProgress The new progress value.
 */
void Enemy::setProgress(float newProgress) {
    progress_ = newProgress;
}

/**
 * @brief Constructs a standard soldier enemy.
 *
 * Soldier enemies are light, basic enemies with moderate speed and low leak damage.
 *
 * @param position The spawn position of the soldier.
 */
EnemySoldier::EnemySoldier(Vec2 position)
    : Enemy(EnemyType::Soldier, position, 60, 90.0f, 5, 1) {}

/**
 * @brief Constructs a tank enemy.
 *
 * Tank enemies are slow, durable enemies with high leak damage and larger reward.
 *
 * @param position The spawn position of the tank.
 */
EnemyTank::EnemyTank(Vec2 position)
    : Enemy(EnemyType::Tank, position, 2000, 40.0f, 70, 5) {}

/**
 * @brief Constructs an armoured walker enemy.
 *
 * Armoured walkers are mid-tier enemies with solid health and moderate movement speed.
 *
 * @param position The spawn position of the armoured walker.
 */
EnemyArmouredWalker::EnemyArmouredWalker(Vec2 position)
    : Enemy(EnemyType::ArmouredWalker, position, 400, 70.0f, 18, 3) {}

/**
 * @brief Constructs a fast walker enemy.
 *
 * Fast walkers trade survivability for speed and are intended to pressure defenses.
 *
 * @param position The spawn position of the fast walker.
 */
EnemyFastWalker::EnemyFastWalker(Vec2 position)
    : Enemy(EnemyType::FastWalker, position, 80, 150.0f, 8, 1) {}

/**
 * @brief Constructs a generic tower.
 *
 * Initializes the common tower attributes such as type, position, attack range,
 * damage, fire rate, and cost.
 *
 * @param type The tower type identifier.
 * @param position The world position where the tower is placed.
 * @param range The effective attack range in world units.
 * @param damage The damage dealt per hit.
 * @param fireRate The number of attacks per second.
 * @param cost The purchase cost of the tower.
 */
Tower::Tower(TowerType type, Vec2 position, float range, int damage, float fireRate, int cost)
    : type_(type), position_(position), range_(range), damage_(damage), fireRate_(fireRate), cost_(cost) {}

/**
 * @brief Updates the tower for the current frame.
 *
 * Handles cooldown reduction, validates or reacquires a target, and performs
 * an attack if a valid target is in range and the tower is ready to fire.
 *
 * @param dt Time elapsed since the previous frame in seconds.
 * @param enemies List of active enemies available for targeting.
 * @param projectiles List of active projectiles to which new projectiles may be added.
 */
void Tower::update(float dt,
                   std::vector<std::shared_ptr<Enemy>>& enemies,
                   std::vector<std::shared_ptr<Projectile>>& projectiles) {
    if (cooldownRemaining_ > 0.0f) {
        cooldownRemaining_ = std::max(0.0f, cooldownRemaining_ - dt);
    }

    if (!isTargetValid(target_)) {
        target_.reset();
    }

    if (!target_) {
        target_ = acquireTarget(enemies);
    }

    if (!target_ || !canAttack()) {
        return;
    }

    attack(enemies, projectiles);
    cooldownRemaining_ = 1.0f / fireRate_;

    if (!isTargetValid(target_)) {
        target_.reset();
    }
}

/**
 * @brief Upgrades the tower by one level.
 *
 * Upgrading improves the tower's range, damage, and fire rate, and also
 * increases its internal cost basis for later resale and upgrade cost calculations.
 * Nothing happens if the tower is already at maximum level.
 */
void Tower::upgrade() {
    if (!canUpgrade()) {
        return;
    }

    ++level_;
    range_ += 0.5f;
    damage_ += 8;
    fireRate_ += 0.2f;
    cost_ += getUpgradeCost();
}

/**
 * @brief Returns the tower's sell value.
 *
 * @return 70% of the tower's current cost, rounded to the nearest integer.
 */
int Tower::getSellValue() const {
    return static_cast<int>(std::round(cost_ * 0.7f));
}

/**
 * @brief Returns the cost required to upgrade the tower.
 *
 * @return 60% of the tower's current cost, rounded to the nearest integer.
 */
int Tower::getUpgradeCost() const {
    return static_cast<int>(std::round(cost_ * 0.6f));
}

/**
 * @brief Checks whether the tower can still be upgraded.
 *
 * @return True if the tower level is below the max level, false otherwise.
 */
bool Tower::canUpgrade() const {
    return level_ < 3;
}

/**
 * @brief Returns the tower type.
 *
 * @return The enum value representing the tower type.
 */
TowerType Tower::getType() const {
    return type_;
}

/**
 * @brief Returns the tower's position.
 *
 * @return Constant reference to the tower's world position.
 */
const Vec2& Tower::getPosition() const {
    return position_;
}

/**
 * @brief Returns the tower's range.
 *
 * @return The attack range in world units.
 */
float Tower::getRange() const {
    return range_;
}

/**
 * @brief Returns the tower's base damage.
 *
 * @return The damage value.
 */
int Tower::getDamage() const {
    return damage_;
}

/**
 * @brief Returns the tower's fire rate.
 *
 * @return Number of attacks per second.
 */
float Tower::getFireRate() const {
    return fireRate_;
}

/**
 * @brief Returns the tower's current level.
 *
 * @return Upgrade level.
 */
int Tower::getLevel() const {
    return level_;
}

/**
 * @brief Returns the current cost basis of the tower.
 *
 * @return Current cost value.
 */
int Tower::getCost() const {
    return cost_;
}

/**
 * @brief Returns the tower's currently selected target.
 *
 * @return Shared pointer to the active target, or null if none exists.
 */
std::shared_ptr<Enemy> Tower::getTarget() const {
    return target_;
}

/**
 * @brief Clears the current target if it is no longer valid.
 *
 * A target becomes invalid if it is dead or has moved out of range.
 */
void Tower::clearInvalidTarget() {
    if (!isTargetValid(target_)) {
        target_.reset();
    }
}

/**
 * @brief Finds the closest valid enemy within range.
 *
 * The tower scans all active enemies and selects the closest living enemy
 * whose distance is within the tower's attack radius.
 *
 * @param enemies List of active enemies to examine.
 * @return Shared pointer to the selected enemy, or null if none are in range.
 */
std::shared_ptr<Enemy> Tower::acquireTarget(const std::vector<std::shared_ptr<Enemy>>& enemies) const {
    std::shared_ptr<Enemy> closest;
    float bestDistanceSq = std::numeric_limits<float>::max();

    for (const auto& enemy : enemies) {
        if (!enemy || enemy->isDead()) {
            continue;
        }

        const float distSq = distanceSquared(position_, enemy->getPosition());
        if (distSq > range_ * range_) {
            continue;
        }

        if (distSq < bestDistanceSq) {
            bestDistanceSq = distSq;
            closest = enemy;
        }
    }

    return closest;
}

/**
 * @brief Checks whether the tower is ready to fire.
 *
 * @return True if the cooldown has expired, false otherwise.
 */
bool Tower::canAttack() const {
    return cooldownRemaining_ <= 0.0f;
}

/**
 * @brief Checks whether a given enemy is still a valid target.
 *
 * A target is valid if it exists, is alive, and remains inside the tower's range.
 *
 * @param enemy The candidate target.
 * @return True if the enemy is targetable, false otherwise.
 */
bool Tower::isTargetValid(const std::shared_ptr<Enemy>& enemy) const {
    if (!enemy || enemy->isDead()) {
        return false;
    }
    return distanceSquared(position_, enemy->getPosition()) <= range_ * range_;
}

/**
 * @brief Deals immediate damage to a target enemy.
 *
 * @param enemy The enemy receiving damage.
 * @param amount The amount of damage applied.
 */
void Tower::dealDamage(const std::shared_ptr<Enemy>& enemy, int amount) const {
    if (enemy) {
        enemy->takeDamage(amount);
    }
}

/**
 * @brief Constructs a gun tower.
 *
 * Gun towers are low-cost rapid-fire towers with moderate range.
 *
 * @param position The placement position of the tower.
 */
GunTower::GunTower(Vec2 position)
    : Tower(TowerType::Gun, position, 140.0f, 20, 1.25f, 100) {}

/**
 * @brief Fires a bullet-like projectile at the current target.
 *
 * @param enemies Unused direct reference to enemies for this tower type.
 * @param projectiles Active projectile list receiving the newly spawned projectile.
 */
void GunTower::attack(std::vector<std::shared_ptr<Enemy>>&,
                      std::vector<std::shared_ptr<Projectile>>& projectiles) {
    if (!target_) {
        return;
    }

    Vec2 dir{
        target_->getPosition().x - position_.x,
        target_->getPosition().y - position_.y
    };

    const float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len <= 0.0f) {
        return;
    }

    dir.x /= len;
    dir.y /= len;

    projectiles.push_back(std::make_shared<Projectile>(
        ProjectileType::Gun,
        position_,
        dir,
        320.0f,
        damage_,
        5.0f,
        1,
        0.0f
    ));
}

/**
 * @brief Constructs a cannon tower.
 *
 * Cannon towers are slower but fire explosive projectiles with splash damage.
 *
 * @param position The placement position of the tower.
 */
CannonTower::CannonTower(Vec2 position)
    : Tower(TowerType::Cannon, position, 170.0f, 30, 0.7f, 180) {}

/**
 * @brief Fires an explosive cannon projectile toward the current target.
 *
 * @param enemies Unused direct reference to enemies for this tower type.
 * @param projectiles Active projectile list receiving the cannon shell.
 */
void CannonTower::attack(std::vector<std::shared_ptr<Enemy>>&,
                         std::vector<std::shared_ptr<Projectile>>& projectiles) {
    if (!target_) {
        return;
    }

    Vec2 dir{
        target_->getPosition().x - position_.x,
        target_->getPosition().y - position_.y
    };

    const float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len <= 0.0f) {
        return;
    }

    dir.x /= len;
    dir.y /= len;

    projectiles.push_back(std::make_shared<Projectile>(
        ProjectileType::Cannon,
        position_,
        dir,
        220.0f,
        damage_,
        7.0f,
        1,
        splashRadius_
    ));
}

/**
 * @brief Constructs a long-range tower.
 *
 * Long-range towers have very high reach, heavier damage, and piercing shots.
 *
 * @param position The placement position of the tower.
 */
LongRangeTower::LongRangeTower(Vec2 position)
    : Tower(TowerType::LongRange, position, 300.0f, 70, 0.55f, 260) {}

/**
 * @brief Fires a powerful piercing projectile at the current target.
 *
 * @param enemies Unused direct reference to enemies for this tower type.
 * @param projectiles Active projectile list receiving the newly spawned shot.
 */
void LongRangeTower::attack(std::vector<std::shared_ptr<Enemy>>&,
                            std::vector<std::shared_ptr<Projectile>>& projectiles) {
    if (!target_) {
        return;
    }

    Vec2 dir{
        target_->getPosition().x - position_.x,
        target_->getPosition().y - position_.y
    };

    const float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len <= 0.0f) {
        return;
    }

    dir.x /= len;
    dir.y /= len;

    projectiles.push_back(std::make_shared<Projectile>(
        ProjectileType::LongRange,
        position_,
        dir,
        600.0f,
        damage_,
        4.0f,
        2,
        0.0f
    ));
}

/**
 * @brief Constructs a tack tower.
 *
 * Tack towers have short range and fire multiple piercing shots outward
 * in every direction.
 *
 * @param position The placement position of the tower.
 */
TackTower::TackTower(Vec2 position)
    : Tower(TowerType::Tack, position, 80.0f, 25, 0.9f, 160) {}

/**
 * @brief Fires eight piercing projectiles radially outward.
 *
 * This attack imitates a tack-style burst by spawning projectiles in the
 * four cardinal and four diagonal directions.
 *
 * @param enemies Unused direct reference to enemies for this tower type.
 * @param projectiles Active projectile list receiving the burst projectiles.
 */
void TackTower::attack(std::vector<std::shared_ptr<Enemy>>&,
                       std::vector<std::shared_ptr<Projectile>>& projectiles) {
    static const Vec2 dirs[8] = {
        { 1.0f,  0.0f},
        {-1.0f,  0.0f},
        { 0.0f,  1.0f},
        { 0.0f, -1.0f},
        { 0.7071f,  0.7071f},
        { 0.7071f, -0.7071f},
        {-0.7071f,  0.7071f},
        {-0.7071f, -0.7071f}
    };

    for (const auto& dir : dirs) {
        projectiles.push_back(std::make_shared<Projectile>(
            ProjectileType::Piercing,
            position_,
            dir,
            240.0f,
            damage_,
            4.0f,
            100,
            0.0f
        ));
    }
}

/**
 * @brief Adds an enemy to the combat system.
 *
 * @param enemy Shared pointer to the enemy to add.
 */
void CombatSystem::addEnemy(const std::shared_ptr<Enemy>& enemy) {
    enemies_.push_back(enemy);
}

/**
 * @brief Adds a tower to the combat system.
 *
 * @param tower Shared pointer to the tower to add.
 */
void CombatSystem::addTower(const std::shared_ptr<Tower>& tower) {
    towers_.push_back(tower);
}

/**
 * @brief Updates all combat entities for the current frame.
 *
 * This updates enemy progress and position, processes tower targeting and attacks,
 * updates all projectiles, spawns temporary explosion effects, removes expired
 * entities, and accumulates rewards and leak damage.
 *
 * @param dt Time elapsed since the previous frame in seconds.
 * @param path The path used to convert enemy progress into world positions.
 */
void CombatSystem::update(float dt, const Path& path) {
    const float pathLength = path.getLength();

    for (auto& enemy : enemies_) {
        if (enemy && !enemy->isDead()) {
            enemy->update(dt);

            if (enemy->getProgress() < pathLength) {
                PathPoint p = path.getPositionAt(enemy->getProgress());
                enemy->setPosition({p.x, p.y});
            }
        }
    }

    for (auto& tower : towers_) {
        if (tower) {
            tower->update(dt, enemies_, projectiles_);
        }
    }

    for (auto& projectile : projectiles_) {
        if (projectile) {
            projectile->update(dt, enemies_);
        }
    }

    for (const auto& projectile : projectiles_) {
        if (projectile && projectile->didExplode()) {
            explosions_.push_back({
                projectile->getExplosionPosition(),
                projectile->getExplosionRadius(),
                0.18f
            });
        }
    }

    projectiles_.erase(
        std::remove_if(
            projectiles_.begin(),
            projectiles_.end(),
            [](const std::shared_ptr<Projectile>& p) {
                return !p || !p->isAlive();
            }),
        projectiles_.end());

    for (auto& explosion : explosions_) {
        explosion.remainingTime -= dt;
    }

    explosions_.erase(
        std::remove_if(
            explosions_.begin(),
            explosions_.end(),
            [](const ExplosionEffect& e) {
                return e.remainingTime <= 0.0f;
            }),
        explosions_.end());

    for (const auto& enemy : enemies_) {
        if (enemy && enemy->isDead()) {
            pendingRewards_ += enemy->getReward();
        }
    }

    for (const auto& enemy : enemies_) {
        if (enemy && !enemy->isDead() && enemy->getProgress() >= pathLength) {
            pendingLeaks_ += enemy->getLeakDamage();
        }
    }

    enemies_.erase(
        std::remove_if(
            enemies_.begin(),
            enemies_.end(),
            [&](const std::shared_ptr<Enemy>& enemy) {
                return !enemy || enemy->isDead() || enemy->getProgress() >= pathLength;
            }),
        enemies_.end());

    for (auto& tower : towers_) {
        if (tower) {
            tower->clearInvalidTarget();
        }
    }
}

/**
 * @brief Returns and clears the accumulated money reward total.
 *
 * @return The total reward earned since the previous collection.
 */
int CombatSystem::collectRewards() {
    const int rewards = pendingRewards_;
    pendingRewards_ = 0;
    return rewards;
}

/**
 * @brief Returns and clears the accumulated leak damage total.
 *
 * @return The total amount of player damage caused by leaked enemies.
 */
int CombatSystem::collectLeaks() {
    const int leaks = pendingLeaks_;
    pendingLeaks_ = 0;
    return leaks;
}

/**
 * @brief Removes defeated enemies from the active enemy list.
 *
 * This is a utility cleanup function.
 */
void CombatSystem::removeDeadEnemies() {
    enemies_.erase(
        std::remove_if(
            enemies_.begin(),
            enemies_.end(),
            [](const std::shared_ptr<Enemy>& enemy) {
                return !enemy || enemy->isDead();
            }),
        enemies_.end());
}

/**
 * @brief Removes a tower from the combat system.
 *
 * @param tower Shared pointer to the tower to remove.
 */
void CombatSystem::removeTower(const std::shared_ptr<Tower>& tower) {
    towers_.erase(
        std::remove(towers_.begin(), towers_.end(), tower),
        towers_.end()
    );
}

/**
 * @brief Returns the list of active enemies.
 *
 * @return Constant reference to the active enemy vector.
 */
const std::vector<std::shared_ptr<Enemy>>& CombatSystem::getEnemies() const {
    return enemies_;
}

/**
 * @brief Returns the list of active towers.
 *
 * @return Constant reference to the active tower vector.
 */
const std::vector<std::shared_ptr<Tower>>& CombatSystem::getTowers() const {
    return towers_;
}

/**
 * @brief Returns the list of active projectiles.
 *
 * @return Constant reference to the projectile vector.
 */
const std::vector<std::shared_ptr<Projectile>>& CombatSystem::getProjectiles() const {
    return projectiles_;
}

/**
 * @brief Returns the list of active explosion effects.
 *
 * @return Constant reference to the explosion effect vector.
 */
const std::vector<ExplosionEffect>& CombatSystem::getExplosions() const {
    return explosions_;
}

/**
 * @brief Converts an enemy type enum to a readable string.
 *
 * @param type The enemy type enum value.
 * @return Human-readable enemy type name.
 */
std::string toString(EnemyType type) {
    switch (type) {
        case EnemyType::Soldier: return "Soldier";
        case EnemyType::Tank: return "Tank";
        case EnemyType::ArmouredWalker: return "ArmouredWalker";
        case EnemyType::FastWalker: return "FastWalker";
    }
    return "UnknownEnemy";
}

/**
 * @brief Converts a tower type enum to a readable string.
 *
 * @param type The tower type enum value.
 * @return Human-readable tower type name.
 */
std::string toString(TowerType type) {
    switch (type) {
        case TowerType::Gun: return "GunTower";
        case TowerType::Cannon: return "CannonTower";
        case TowerType::LongRange: return "LongRangeTower";
        case TowerType::Tack: return "TackTower";
    }
    return "UnknownTower";
}

/**
 * @brief Prints the current combat state to standard output.
 *
 * Outputs enemy status, tower status, projectile count, and explosion count.
 * Useful for debugging or console-based simulation tests.
 *
 * @param system The combat system to inspect.
 * @param tick The current simulation tick number.
 */
void printCombatState(const CombatSystem& system, std::size_t tick) {
    std::cout << "Tick " << tick << '\n';
    std::cout << "Enemies:\n";
    for (const auto& enemy : system.getEnemies()) {
        std::cout << "  - " << toString(enemy->getType())
                  << " hp=" << enemy->getHp() << '/' << enemy->getMaxHp()
                  << " pos=(" << enemy->getPosition().x << ", " << enemy->getPosition().y << ")"
                  << " progress=" << enemy->getProgress() << '\n';
    }

    std::cout << "Towers:\n";
    for (const auto& tower : system.getTowers()) {
        std::cout << "  - " << toString(tower->getType())
                  << " level=" << tower->getLevel()
                  << " dmg=" << tower->getDamage()
                  << " range=" << tower->getRange();

        if (tower->getTarget()) {
            std::cout << " target=" << toString(tower->getTarget()->getType())
                      << "@(" << tower->getTarget()->getPosition().x << ", "
                      << tower->getTarget()->getPosition().y << ")";
        } else {
            std::cout << " target=None";
        }
        std::cout << '\n';
    }

    std::cout << "Projectiles: " << system.getProjectiles().size() << '\n';
    std::cout << "Explosions: " << system.getExplosions().size() << '\n';
    std::cout << "-----------------------------\n";
}

} // namespace td
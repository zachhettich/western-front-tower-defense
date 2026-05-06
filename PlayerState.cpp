/**
 * @brief Represents the player's current state in the game.
 * 
 * Manages HP and available money.
 * It provides functions to modify these values and check if the player
 * has been defeated.
 * 
 * @author Ngoc Han Pham
 */

#include "PlayerState.hpp"
/**
 * @brief Default constructor for PlayerState.
 * 
 * Initializes the player with default values:
 * - HP = 10
 * - Money = 100
 */
PlayerState::PlayerState() : hp(10), money(100) {
}
/**
 * @brief Constructs PlayerState with custom values.
 * 
 * @param startingHp Initial health points
 * @param startingMoney Initial money amount
 */
PlayerState::PlayerState(int startingHp, int startingMoney)
    : hp(startingHp), money(startingMoney) {
}
/**
 * @brief Reduces the player's health by a given amount.
 * 
 * Ensures that HP does not drop below 0.
 * 
 * @param amount The amount of damage taken
 */
void PlayerState::loseHp(int amount) {
    hp -= amount;
    if (hp < 0) {
        hp = 0;
    }
}
/**
 * @brief Adds money to the player's balance.
 * 
 * Only positive amounts are added.
 * 
 * @param amount The amount of money to add
 */
void PlayerState::addMoney(int amount) {
    if (amount > 0) {
        money += amount;
    }
}
/**
 * @brief Attempts to spend a specified amount of money.
 * 
 * Deducts money only if sufficient funds are available.
 * 
 * @param amount The amount to spend
 * @return true if the transaction is successful, false otherwise
 */
bool PlayerState::spend(int amount) {
    if (money >= amount) {
        money -= amount;
        return true;
    }
    return false;
}
/**
 * @brief Checks whether the player is dead.
 * 
 * @return true if HP is less than or equal to 0, false otherwise
 */
bool PlayerState::isDead() const {
    return hp <= 0;
}
/**
 * @brief Gets the current health points.
 * 
 * @return The player's HP
 */
int PlayerState::getHp() const {
    return hp;
}
/**
 * @brief Gets the current amount of money.
 * 
 * @return The player's money
 */
int PlayerState::getMoney() const {
    return money;
}
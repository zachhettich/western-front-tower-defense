/**
 * @brief Represents the player's current state in the game.
 * 
 * Manages HP and available money.
 * It provides functions to modify these values and check if the player
 * has been defeated.
 * 
 * @author Ngoc Han Pham
 */
#ifndef PLAYERSTATE_H
#define PLAYERSTATE_H

class PlayerState {
private:
    int hp;
    int money;

public:
/**
 * @brief Default constructor.
 * 
 * Initializes the player with default HP and money values.
 */
    PlayerState();

    /**
     * @brief Constructs a PlayerState with specified values.
     * 
     * @param startingHp Initial health points of the player
     * @param startingMoney Initial amount of money
     */
    PlayerState(int startingHp, int startingMoney);
    
    /**
     * @brief Reduces the player's health.
     * 
     * Decreases HP by the specified amount. HP will not go below 0.
     * 
     * @param amount The amount of damage taken
     */
    void loseHp(int amount);
    /**
     * @brief Adds money to the player.
     * 
     * Increases the player's available currency.
     * 
     * @param amount The amount of money to add
     */
    void addMoney(int amount);
    /**
     * @brief Adds money to the player.
     * 
     * Increases the player's available currency.
     * 
     * @param amount The amount of money to add
     */
    bool spend(int amount);

    /**
     * @brief Checks if the player is dead.
     * 
     * @return true if HP is 0 or less, false otherwise
     */
    bool isDead() const;
    /**
     * @brief Gets the current HP.
     * 
     * @return The player's health points
     */
    int getHp() const;
    /**
     * @brief Gets the current amount of money.
     * 
     * @return The player's available money
     */
    int getMoney() const;
};

#endif
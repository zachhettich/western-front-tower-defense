/**
 * @file main.cpp
 * @author Jalin Anthony Xavier Springer, Gurshaan Singh Deol
 * @brief Main entry point for the tower defense combat simulation test.
 *
 * This file contains a simple simulation to test the core game mechanics,
 * including enemy pathing, tower combat, player state management, and
 * the main game loop. It sets up a basic scenario with a few towers and
 * enemies and runs the simulation for a fixed number of ticks.
 */

#include "EnemyPathing.hpp"
#include "PlayerState.hpp"
#include "TowerCombat.hpp"
#include <iostream>
#include <memory>

/**
 * @brief Main function to run the tower defense simulation.
 *
 * Initializes the combat system, player state, and enemy path.
 * It then creates and places a few towers and enemies to begin the simulation.
 * The main loop updates the combat system, processes rewards and leaks,
 * and prints the state of the game at each tick. The simulation ends
 * when all enemies are cleared or the player's health reaches zero.
 *
 * @return 0 on successful execution.
 */
int main() {
    using namespace td;

    // Initialize core game systems
    CombatSystem combat;
    PlayerState player(10, 100); // Start with 10 HP and 100 money

    // Define the path for enemies to follow
    Path path = Path::makePrototypePath();

    // Create and place towers
    auto gunTower = std::make_shared<GunTower>(Vec2{120.0f, 120.0f});
    auto cannonTower = std::make_shared<CannonTower>(Vec2{240.0f, 120.0f});
    cannonTower->upgrade(); // Upgrade the cannon tower once

    combat.addTower(gunTower);
    combat.addTower(cannonTower);

    // Get the starting point of the path to spawn enemies
    PathPoint start = path.getPositionAt(0.0f);

    // Spawn a few enemies at the start of the path
    combat.addEnemy(std::make_shared<EnemySoldier>(Vec2{start.x, start.y}));
    combat.addEnemy(std::make_shared<EnemySoldier>(Vec2{start.x, start.y}));
    combat.addEnemy(std::make_shared<EnemyTank>(Vec2{start.x, start.y}));

    // Define a fixed time step for the simulation
    constexpr float dt = 0.5f;

    // Main simulation loop
    for (std::size_t tick = 1; tick <= 20; ++tick) {
        // Update all combat entities
        combat.update(dt, path);
        printCombatState(combat, tick);

        // Collect and apply rewards for defeated enemies
        const int rewards = combat.collectRewards();
        if (rewards > 0) {
            player.addMoney(rewards);
            std::cout << "Player earned " << rewards << " money from kills.\n";
            std::cout << "Player bank is now " << player.getMoney() << ".\n";
            std::cout << "=============================\n";
        }

        // Collect and apply damage from leaked enemies
        const int leaks = combat.collectLeaks();
        if (leaks > 0) {
            player.loseHp(leaks);
            std::cout << "Player lost " << leaks << " HP from leaks.\n";
            std::cout << "Player HP is now " << player.getHp() << ".\n";
            std::cout << "=============================\n";
        }

        // Check for win condition
        if (combat.getEnemies().empty()) {
            std::cout << "All enemies cleared. Tower combat module passed the simulation.\n";
            break;
        }

        // Check for lose condition
        if (player.isDead()) {
            std::cout << "Player died. Simulation ended.\n";
            break;
        }
    }

    return 0;
}
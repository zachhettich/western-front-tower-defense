#ifndef GAMESTATE_H
#define GAMESTATE_H
/**
 * @brief Represents the current state of the game.
 * 
 * This enumeration is used to control the flow of the game,
 * such as whether the game is running, paused, or finished.
 * 
 * @author Ngoc Han Pham
 */
enum class GameState {
    Menu,
    Playing,
    Paused,
    Victory,
    Defeat
};

#endif
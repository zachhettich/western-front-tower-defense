/**
 * @author Abigail Kate L'Estrange
 * @brief Defines the TileType enumeration used to categorize map tiles.
 *
 * Contains the TileType enum class, used to distinguish between types of tiles in the game
 * The tile types influence gameplay behavior such as movement and placement
 */
#ifndef TILETYPE_H
#define TILETYPE_H

/**
 * @brief List of possible tile types in the game
 *
 * Defines the different types of possible tiles
 * Troop: Tiles where units or towers may be placed
 * Path: Tiles that enemies traverse
 * Scenery: Decorative or non-interactive tiles
 */
enum class TileType
{
    Troop,
    Path,
    Scenery
};

#endif

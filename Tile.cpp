/**
 * @author Abigail L'Estrange
 * @brief Implementation of the Tile class
 *
 * Represents an individual grid tile in the game map. It provides functionality for
 * managing tile properties such as type and occupancy.
 *
 * Tiles are used by the TileMap to determine placement rules and pathing.
 */
#include "Tile.hpp"

/**
 * @brief Constructs a Tile with specified position and type
 *
 * Initializes the tile with given grid coordinates and tile type
 * The tile is set to unoccupied by default
 *
 * @param x X-coordinate in the grid
 * @param y Y-coordinate in the grid
 * @param tileType the type of the tile
 */
Tile::Tile(int x, int y, TileType tileType)
{
    gridX = x;
    gridY = y;
    type = tileType;
    occupied = false;
}

/**
 * @brief Gets the type of the tile
 *
 * @return TileType the current tile type
 */
TileType Tile::getType() const
{
    return type;
}

/**
 * @brief Checks if the tile is occupied
 *
 * @return true if the tile has a tower
 * @return false otherwise
 */
bool Tile::isOccupied() const
{
    return occupied;
}

/**
 * @brief Sets occupancy state of tile
 *
 * @param value True to mark occupied, false otherwise
 */
void Tile::setOccupied(bool value)
{
    occupied = value;
}

/**
 * @brief Sets type of the tile
 *
 * @param newType the new tile type to assign
 */
void Tile::setType(TileType newType)
{
    type = newType;
}

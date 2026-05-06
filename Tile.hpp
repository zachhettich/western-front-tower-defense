/**
 * @author Abigail L'Estrange
 * @brief Defines the Tile class representing a single grid cell in the map
 *
 * Represents an individual tile within the grid.
 * Each tile has a type, position, and occupancy state indicating availability
 */
#ifndef TILE_H
#define TILE_H

#include "TileType.hpp"

/**
 * @brief Represents a single tile in the game grid
 *
 * A Tile stores its grid position, type, and its occupency
 * It provides methods for querying and modifying
 */
class Tile
{
private:
    TileType type;
    bool occupied;
    
public:
    int gridX;
    int gridY;
    
    /**
     * @brief Constructs a Tile with position and type
     *
     * Creates tile with given grid coordinates and type
     * Tiles default to type TileType::Troop
     *
     * @param x X-coordinate in the grid
     * @param y Y-coordinate in the grid
     * @param tileType Type of the tile
     */
    Tile(int x = 0, int y = 0, TileType tileType = TileType::Troop);
    
    /**
     * @brief Gets the type of the tile
     *
     * @return TileType The current tile type
     */
    TileType getType() const;
    /**
     * @brief Checks whether the tile is occupied
     *
     * @return true if a tower is placed on the tile
     * @return false otherwise
     */
    bool isOccupied() const;
    /**
     * @brief Sets the occupancy state of the tile
     *
     * @param value True to mark occupied, false to mark empty
     */
    void setOccupied(bool value);
    /**
     * @brief Sets the type of the tile
     *
     * @param newType assign the new tile type
     */
    void setType(TileType newType);
};

#endif

/**
 * @author Abigail Kate L'Estrange
 * @brief Defines the TileMap class for managing a 2D grid of tiles
 *
 * Represents the game as a grid of Tile objects
 * It provides functionality for querying and modifying tiles
 * It checks placement rules, and manages tower placement within the map
 */
#ifndef TILEMAP_H
#define TILEMAP_H

#include <vector>
#include "Tile.hpp"

/**
 * @brief Represents a 2D grid of the tiles in the game
 *
 * Manages a grid of Tile objects, allowing for changes like placing and removing towers
 * It enforces boundary checks like whether a tile is placeable or part of the enemy path
 */
class TileMap
{
private:
    int width;
    int height;
    
    std::vector<std::vector<Tile>> tiles;
    
 /**
 * @brief Constructs a TileMap with given dimensions
 * Initializes the grid of tiles with specified width and height
 *
 * @param width Number of columns in the map
 * @param height Number of rows in the map
 */
public:
    TileMap(int width, int height);
    
    /**
     * @brief Retrieves a pointer to a tile at the given coordinates
     *
     * @param x X-coordinate
     * @param y Y-coordinate
     * @return Pointer to Tile if within bounds, otherwise nullptr
     */
    Tile* getTile(int x, int y);
    
    /**
     * @brief Checks if coordinates are within map bounds
     *
     * @param x X-coordinate
     * @param y Y-coordinate
     * @return true If coordinates are valid
     * @return false Otherwise
     */
    bool isInBounds(int x, int y) const;
    /**
     * @brief Determines if a tile can be used for tower placement
     *
     * @param x X-coordinate
     * @param y Y-coordinate
     * @return true If placement is allowed
     * @return false Otherwise
     */
    bool isPlaceable(int x, int y) const;
    /**
     * @brief Checks if a tile is part of the enemy path
     *
     * @param x X-coordinate
     * @param y Y-coordinate
     * @return true if tile is a path tile
     * @return false Otherwise
     */
    bool isPath(int x, int y) const;
    /**
     * @brief Sets the type of a tile
     *
     * @param x X-coordinate
     * @param y Y-coordinate
     * @param type New tile type to assign
     * @return void
     */
    void setTileType(int x, int y, TileType type);
    /**
     * @brief Attempts to place a tower on a tile
     *
     * @param x X-coordinate
     * @param y Y-coordinate
     * @return true if tower was successfully placed
     * @return false Otherwise
     */
    bool placeTower(int x, int y);
    /**
     * @brief Removes a tower from a tile
     *
     * @param x X-coordinate
     * @param y Y-coordinate
     * @return void
     */
    void removeTower(int x, int y);
};

#endif

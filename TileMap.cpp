/**
 * @author Abigail L'Estrange
 * @brief Implementation of the TileMap class
 *
 * Manages a 2D grid of Tile objects, enforcing rules such as placement restrictions and path identification
 * It provides functionality for tile access, validation, and tower placement logic
 */
#include "TileMap.hpp"

/**
 * @brief Constructs a TileMap with specified dimensions
 *
 * Initializes the 2D tile, setting each tile's position and type
 *
 * @param w Width of the map (number of columns)
 * @param h Height of the map (number of rows)
 */
TileMap::TileMap(int w, int h)
{
    width = w;
    height = h;
    
    tiles.resize(height);
    
    for (int y = 0; y < height; y++)
    {
        tiles[y].reserve(width);
        
        for (int x = 0; x < width; x++)
        {
            tiles[y].push_back(Tile(x, y, TileType::Troop));
        }
    }
}

 /** @brief Retrieves a pointer to a tile at the given coordinates.
 *
 * Checks bounds before accessing the tile
 *
 * @param x X-coordinate
 * @param y Y-coordinate
 * @return Pointer to Tile if valid, otherwise nullptr
 */
Tile* TileMap::getTile(int x, int y)
{
    if (!isInBounds(x, y))
        return nullptr;
    
    return &tiles[y][x];
}

/**
 * @brief Checks whether the given coordinates are within bounds
 *
 * @param x X-coordinate
 * @param y Y-coordinate
 * @return true if coordinates are within map
 * @return false otherwise
 */
bool TileMap::isInBounds(int x, int y) const
{
    if (x < 0 || x >= width)
        return false;
    
    if (y < 0 || y >= height)
        return false;
    
    return true;
}

/**
 * @brief Determines if a tile is part of the enemy path
 *
 * @param x X-coordinate
 * @param y Y-coordinate
 * @return true if tile type is TileType::Path
 * @return false otherwise
 */
bool TileMap::isPath(int x, int y) const
{
    if (!isInBounds(x, y))
        return false;
    
    TileType type = tiles[y][x].getType();
    
    if (type == TileType::Path)
        return true;
    
    return false;
}

/**
 * @brief Checks if a tile can be used for tower placement.
 *
 * Checks the constraints for placeable tiles:
 * Within bounds, type is TileType::Troop, not currently occupied
 *
 * @param x X-coordinate
 * @param y Y-coordinate
 * @return true if tile is placeable
 * @return false otherwise
 */
bool TileMap::isPlaceable(int x, int y) const
{
    if (!isInBounds(x, y))
        return false;
    
    const Tile& tile = tiles[y][x];
    
    if (tile.getType() != TileType::Troop)
        return false;
    
    if (tile.isOccupied())
        return false;
    
    return true;
}

/**
 * @brief Sets the type of a tile
 *
 * Updates the TileType of tile if it's within bounds
 *
 * @param x X-coordinate
 * @param y Y-coordinate
 * @param type New tile type
 */
void TileMap::setTileType(int x, int y, TileType type)
{
    if (!isInBounds(x, y))
        return;
    
    tiles[y][x].setType(type);
}

/**
 * @brief Places a tower on a specified tile
 *
 * Checks if the tile is be placeable
 * After, the tile is marked as occupied if placement was successful
 *
 * @param x X-coordinate
 * @param y Y-coordinate
 * @return true if tower was placed successfully
 * @return false otherwise
 */
bool TileMap::placeTower(int x, int y)
{
    if (!isPlaceable(x, y))
        return false;
    
    Tile& tile = tiles[y][x];
    
    tile.setOccupied(true);
    
    return true;
}

/**
 * @brief Removes a tower from a tile
 *
 * If tile is within bounds, removes occupied
 *
 * @param x X-coordinate
 * @param y Y-coordinate
 */
void TileMap::removeTower(int x, int y)
{
    if (!isInBounds(x, y))
        return;
    
    Tile& tile = tiles[y][x];
    
    tile.setOccupied(false);
}

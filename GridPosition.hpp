/**
 * @brief Represents a position on the game grid.
 * 
 * This struct stores the x and y coordinates of a tile on the grid.
 * It is used for placing towers and identifying positions on the map.
 * 
 * @author Abigail Kate L'Estrange
 */
#ifndef GRIDPOSITION_H
#define GRIDPOSITION_H

struct GridPosition
{
    int x;
    int y;
    /**
     * @brief Constructs a GridPosition.
     * 
     * Initializes the position with given coordinates. Defaults to (0, 0).
     * 
     * @param xPos The x-coordinate
     * @param yPos The y-coordinate
     */
    GridPosition(int xPos = 0, int yPos = 0)
    : x(xPos), y(yPos) {}
};

#endif

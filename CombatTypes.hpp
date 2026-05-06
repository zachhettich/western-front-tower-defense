/**
 * @brief Represents a 2D vector or position in the game world.
 * 
 * This struct is used to store coordinates for objects such as
 * towers, enemies, and projectiles. It provides a simple way to
 * represent positions in 2D space.
 * 
 * @author Zachary Alexander Hettich
 */
#ifndef COMBATTYPES_HPP
#define COMBATTYPES_HPP

namespace td {

struct Vec2 {
    float x {0.0f};
    float y {0.0f};
};
/**
 * @brief Calculates the squared distance between two 2D points.
 * 
 * This function computes the squared distance between two Vec2 points.
 * 
 * @param a First point
 * @param b Second point
 * @return The squared distance between the two points
 */
inline float distanceSquared(const Vec2& a, const Vec2& b) {
    const float dx = a.x - b.x;
    const float dy = a.y - b.y;
    return dx * dx + dy * dy;
}

} // namespace td

#endif
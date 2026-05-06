/**
 * @brief Represents a single point in a 2D path.
 * 
 * This struct stores x and y coordinates used to define
 * waypoints along an enemy path.
 * 
 * @author Zachary Alexander Hettich
 */

#ifndef ENEMY_PATHING_HPP
#define ENEMY_PATHING_HPP

// these are used to make a list of points and to do math on them
#include <vector>
#include <cmath>

// the structure is 2D so it has 2 coordinates for each point
struct PathPoint {
    float x;
    float y;
};

//Path will store the route and points will store the order of each point
class Path {
private:
    std::vector<PathPoint> points;

// this will add points to the waypoint, good for manual edit the path, might switch for automatic path later
public:
    void addPoint(float x, float y) {
        points.push_back({x, y});
    }
//clears all
    void clear() {
        points.clear();
    }
//this returns the points in the path making it easier to make a path
    const std::vector<PathPoint>& getPoints() const {
        return points;
    }
// just gets the length of the path as long as its not empty
    float getLength() const {
        if (points.size() < 2) {
            return 0.0f;
        }
        // total distance from sum of consecutive points
        float total = 0.0f;
        for (std::size_t i = 1; i < points.size(); ++i) {
            float dx = points[i].x - points[i - 1].x;
            float dy = points[i].y - points[i - 1].y;
            total += std::sqrt(dx * dx + dy * dy);
        }
        return total;
    }

    // this will show where the enemy is on the path
    PathPoint getPositionAt(float distance) const {
        if (points.empty()) {
            return {0.0f, 0.0f};
        }

        if (points.size() == 1) {
            return points.front();
        }

        if (distance <= 0.0f) {
            return points.front();
        }

        //distance left to travel
        float remaining = distance;

        //loops through the points
        for (std::size_t i = 1; i < points.size(); ++i) {
            float x1 = points[i - 1].x;
            float y1 = points[i - 1].y;
            float x2 = points[i].x;
            float y2 = points[i].y;

            float dx = x2 - x1;
            float dy = y2 - y1;
            float segmentLength = std::sqrt(dx * dx + dy * dy);

            // remaining distnace is in the current segment then
            // the enemy is placed inbetween two points
            if (remaining <= segmentLength) {
                float t = (segmentLength == 0.0f) ? 0.0f : remaining / segmentLength;
                return {x1 + dx * t, y1 + dy * t};
            }

            remaining -= segmentLength;
        }

        return points.back();
    }

    // i manually created this so we could have something for the prototype
    static Path makePrototypePath() {
        Path p;

        const float CELL = 48.0f;

        p.addPoint(0.0f,          5.5f * CELL);
        p.addPoint(3.5f * CELL,   5.5f * CELL);
        p.addPoint(3.5f * CELL,   2.5f * CELL);
        p.addPoint(9.5f * CELL,   2.5f * CELL);
        p.addPoint(9.5f * CELL,   7.5f * CELL);
        p.addPoint(15.0f * CELL,  7.5f * CELL);

        return p;
    }
};

#endif

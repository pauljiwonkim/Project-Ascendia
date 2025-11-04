#ifndef LEVELMANAGER_H
#define LEVELMANAGER_H
#include <SFML/Graphics.hpp>
#include "ShapeManager.h"

// Names for platform types (not real objects yet).
enum class PlatformTypes { Wide, Tall, Small };

class LevelManager {
public:
    void buildLevel1();  // Create and place the platforms for level 1
    void draw(sf::RenderWindow& window);  // Draw everything in this level

    // Read-only access to all shapes (useful for collisions).
    const std::vector<std::unique_ptr<sf::Shape>>& platforms() const;

    void clear();  // Remove all shapes in this level
 
private:
    ShapeManager shapeManager;  // Stores all real shapes in the current level

    // Make one platform based on the type, at a position.
    void addPlatform(PlatformTypes platformType, sf::Vector2f pos);
};

#endif //LEVELMANAGER_H
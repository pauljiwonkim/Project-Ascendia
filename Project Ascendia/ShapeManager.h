#ifndef SHAPEMANAGER_H
#define SHAPEMANAGER_H
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

class ShapeManager {
public:
    void addRectangle(const sf::Vector2f& size, const sf::Vector2f& position, const sf::Color& color);
    void addCircle(float radius, const sf::Vector2f& position, const sf::Color& color);
    void setTexture(size_t index, const sf::Texture& texture);
    void setFillColor(size_t index, const sf::Color& color);
    void drawAll(sf::RenderWindow& window);
    const std::vector<std::unique_ptr<sf::Shape>>& getAll() const { return shapes; }
    void clear() { shapes.clear(); }

private:
    std::vector<std::unique_ptr<sf::Shape>> shapes;
};

#endif // SHAPEMANAGER_H
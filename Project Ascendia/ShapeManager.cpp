#include "ShapeManager.h"
#include <iostream>

void ShapeManager::addRectangle(const sf::Vector2f& size, const sf::Vector2f& position, const sf::Color& color)
{
	auto rect = std::make_unique<sf::RectangleShape>(sf::Vector2f(size));
	rect->setPosition(position);
	rect->setFillColor(color);  
	shapes.push_back(std::move(rect)); // Transfer ownership of the new shape to the shapes vector (unique_ptr can't be copied, only moved)

}

void ShapeManager::addCircle(float radius, const sf::Vector2f& position, const sf::Color& color)
{
	auto circ = std::make_unique<sf::CircleShape>(radius);
	circ->setPosition(position);
	circ->setFillColor(color);
	shapes.push_back(std::move(circ));
}

void ShapeManager::setTexture(size_t index, const sf::Texture& texture)
{
	if (index >= shapes.size()) return;

	shapes[index]->setTexture(&texture);
	
}

void ShapeManager::setFillColor(size_t index, const sf::Color& color)
{
	if (index >= shapes.size()) return;
	shapes[index]->setFillColor(color);
}

void ShapeManager::drawAll(sf::RenderWindow& window)
{
	for (const auto& shapePtr : shapes) {
		window.draw(*shapePtr);
		//std::cout << "Drawing shape at position: " << shapePtr->getPosition();
	}
}

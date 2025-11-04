#include "LevelManager.h"

const std::vector<std::unique_ptr<sf::Shape>>& LevelManager::platforms() const {
	return shapeManager.getAll();
}

void LevelManager::addPlatform(PlatformTypes platformType, sf::Vector2f pos) {
	switch (platformType) {
		case PlatformTypes::Wide: {
			const sf::Vector2f size(200.f, 40.f);
			shapeManager.addRectangle(size, pos, sf::Color::Green);
			break;
		}
		case PlatformTypes::Tall: {
			const sf::Vector2f size{ 40.f, 200.f };
			shapeManager.addRectangle(size, pos, sf::Color::Green);
			break;
		}
		case PlatformTypes::Small: {
			const sf::Vector2f size{ 80.f,  40.f };
			shapeManager.addRectangle(size, pos, sf::Color::Green);
			break;
		}
	}
}

void LevelManager::buildLevel1() {
	clear();
	addPlatform(PlatformTypes::Wide, { 100.f, 700.f });
	addPlatform(PlatformTypes::Tall, { 360.f, 620.f });
	addPlatform(PlatformTypes::Small, { 560.f, 540.f });
	shapeManager.addCircle(20.f, { 500.f, 480.f }, sf::Color::Yellow);


}

void LevelManager::clear() {
	shapeManager.clear();
}

void LevelManager::draw(sf::RenderWindow& window)
{
	shapeManager.drawAll(window);
}

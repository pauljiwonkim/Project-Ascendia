#include "player.h"

// Constructor
Player::Player(float x, float y) {
	sprite.setPosition(x, y);
	sprite.setTextureRect(sf::IntRect(0, 0, 50, 80));
	sprite.setColor(sf::Color::Cyan);

	velocity = { 0.f, 0.f };
	isGrounded = false;
	isDead = false;
	jumpStrength = -400.f;
	speed = 200.f;
	gravity = 900.f;
	maxJumps = 2;
	jumpCount = 0;
}

void Player::processEvents(sf::Keyboard::Key key, bool isPressed)
{
	// Horizontal
	if (key == sf::Keyboard::A || key == sf::Keyboard::Left) {
		left = isPressed;
	}
	if (key == sf::Keyboard::D || key == sf::Keyboard::Right) {
		right = isPressed;
	}

	// Jump
	if (key == sf::Keyboard::Space && isPressed) {
		isJumped = true;
	}

	std::cout << "Key: " << key << "pressed? " << isPressed << "\n";

}

void Player::update(float deltaTime, const std::vector<std::unique_ptr<sf::Shape>>& platforms)
{
	// if right is true, use 1.f; else 0.f. if left is true, use 1.f; else 0.f
	// dirX is a clean direction number
	
		// Truth Table
	// right=false, left=false -> 0 - 0 = 0 (no move) 
	// right=true, left=false -> 1 - 0 = +1 (move right) 
	// right=false, left=true -> 0 - 1 = -1 (move left) 
	// right=true, left=true -> 1 - 1 = 0 (cancel out)
	float dirX = (right ? 1.f : 0.f) - (left ? 1.f : 0.f);

	// Horizontal speed
	velocity.x = dirX * speed;

	// Gravity over time
	velocity.y += gravity * deltaTime;

	if (isJumped && (isGrounded || jumpCount < maxJumps)) {
		velocity.y = jumpStrength;
		jumpCount++;
		isGrounded = false;
		isJumped = false;
	}
	sprite.move(velocity.x * deltaTime, 0.f); // Horizontal
	sprite.move(0.f, velocity.y * deltaTime); // Vertical
}

void Player::draw(sf::RenderWindow& window) {
	// window.draw(sprite); // keep this for later when we have a texture

	// DEBUG: visualize the player as a cyan box
	sf::RectangleShape box;
	box.setPosition(sprite.getPosition());
	box.setSize(sf::Vector2f(50.f, 80.f));     // same as your texture rect
	box.setFillColor(sf::Color(0, 255, 255));  // cyan
	window.draw(box);
}

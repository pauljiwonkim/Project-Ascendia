#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <memory>

class Player {
public:
    // **** Constructor ****
    Player(float x, float y);

    // **** Core Player Functionalities ****
    void processEvents(sf::Keyboard::Key key, bool isPressed);
    void update(float deltaTime, const std::vector<std::unique_ptr<sf::Shape>>& platforms);
    void draw(sf::RenderWindow& window);

    // **** Accessors (Getters) ****
    /*sf::Vector2f getPosition() const { return sprite.getPosition(); }
    sf::FloatRect getBounds() const;  
    sf::FloatRect getSpriteBounds() const { return sprite.getGlobalBounds(); }
    sf::Vector2f getVelocity() const { return velocity; }
    bool isPlayerDead() const { return isDead; }
    int getMaxJumps() const { return maxJumps; }
    int getJumpCount() const { return jumpCount; }
    float getJumpStrength() const { return jumpStrength; }
    float getPlayerSpeed() const { return speed; }
    float getGravity() const { return gravity; }*/

    // **** Mutators (Setters) ****
    /*void setJumpStrength(float js) { jumpStrength = js; }
    void setPlayerSpeed(float s) { speed = s; }
    void setGravity(float g) { gravity = g; }*/

    // **** Movement and Abilities ****
    /*void jump();
    void dash();
    void belowYLimit();*/

private:
    // **** Sprite and Animation ****
    sf::Texture idleTexture;
    sf::Texture moveTexture;
    sf::Sprite sprite;
    sf::Clock animationClock;
    int currentFrame = 0;
    int frameWidth = 0, frameHeight = 0;
    static const int totalFrames = 6;
    //void updateTexture();

    // **** Movement ****
    bool up = false, down = false, left = false, right = false;
    sf::Vector2f velocity = { 0.f, 0.f };
    float gravity = 9.8f;
    sf::Vector2f dashVelocity = { 0.f, 0.f };
    float speed = 8.0f;
    float dashSpeed = 20.0f;
    bool canDash = true;
    bool isDashing = false;
    sf::Vector2f previousPosition = { 0.f, 0.f };
    float yLimit = 10000.f;

    // **** Jump Properties ****
    int maxJumps = 2;
    int jumpCount = 0;
    bool isGrounded = false;
    bool isJumped = false;
    float jumpStrength = -400.f;

    // **** State ****
    bool isDead = false;
    //void death();
    //void respawn();
    sf::Clock deathClock;
    static constexpr float respawnTimer = 1.0f;
};

#endif // PLAYER_H

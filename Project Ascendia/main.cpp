#include <iostream>
#include <SFML/Graphics.hpp>
#include "ShapeManager.h"
#include "LevelManager.h"
#include "Player.h"
#include <algorithm>

static constexpr float FIXED_DT = 1.0f / 120.0f; // Simulation tick rate (physics/logic) 120 Hz

// Safety Clamps - If frame stalls too long, cap how much time added and cap how many sim steps run per render frame
static constexpr float MAX_FRAME_TIME = 0.25f; // Cap a single frame's time addition (250ms) Avoids "spiral of death"
static constexpr int MAX_STEPS_PER_FRAME = 8; // Prevents inner simulation loop from running too many times in one render frame

int main() {
    // Create the window with 1920x1080 size
    sf::RenderWindow window(sf::VideoMode(1920, 1080), "Ascendia");
    window.setVerticalSyncEnabled(true); 
    
        //Testing
    // ShapeManager manual shapes creations
    /*ShapeManager shapeManager;
    shapeManager.addRectangle({ 200, 40 }, { 100, 500 }, sf::Color::Green);
    shapeManager.addCircle(30, { 400, 300 }, sf::Color::Yellow);

    shapeManager.setFillColor(1, sf::Color::Red);*/

    // -------- GAME OBJECTS --------
    // Player
    Player player(150.f, 600.f);  // Player spawn position

    // LevelManager level creations
    LevelManager level;
    level.buildLevel1();

    // Clock - Measures render frame time (Not physics time)
    sf::Clock clock;    
    float accumulator = 0.0f; // Collects elapsed real time until enough to run one or more fixed physics steps

    // InputManager
    // InputManager input;  

    // Main game loop
    while (window.isOpen()) {  
        sf::Event event;
        while (window.pollEvent(event)) {
            // Close window on X button
            if (event.type == sf::Event::Closed) {
                window.close();
                //input.handleEvent(e);  TODO: Forward input event to input system when created
            }

            // TEMP input path: forward raw key edges directly to Player
            // (Later: replace with InputManager actions)
            if (event.type == sf::Event::KeyPressed || event.type == sf::Event::KeyReleased) {
                const bool isPressed = (event.type == sf::Event::KeyPressed);
                player.processEvents(event.key.code, isPressed);
            }
        }
        
        // Measure elapsed render frame time and clamp hitches
        float frameTime = clock.restart().asSeconds();
        frameTime = std::min(frameTime, MAX_FRAME_TIME);

        // Fill the accumulator with real time
        accumulator += frameTime;

        // Run simulation at a constant rhythm
        int stepsThisFrame = 0;

        while (accumulator >= FIXED_DT && stepsThisFrame < MAX_STEPS_PER_FRAME) {
            // Update game state
            player.update(FIXED_DT, level.platforms());


            // (Later will add systems here, also using FIXED_DT)
            // movementSystem.update(FIXED_DT);
            // combatSystem.update(FIXED_DT);
            // audioSystem.update(FIXED_DT);

            accumulator -= FIXED_DT;
            ++stepsThisFrame;
        }

        //Render once per frame
        window.clear();
        level.draw(window);
        player.draw(window);
        window.display();
    }
}

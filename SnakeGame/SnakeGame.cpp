#include "GameState.h"
#include "Timeline.h" 
#include "PhysicsEngine.h"
#include "WindowManager.h"
#include "NamedSprite.h"
#include "StandardPosition.h"
#include "ControllableJumper.h"
#include "SimpleRectDrawer.h"
#include "GameWorld.h"
#include "GameInput.h"
#include "GameTypes.h"
#include "EventManager.h"
#include "InputEventHandler.h"
#include "CollisionEventHandler.h"
#include "DeathEventHandler.h"
#include "SpawnEventHandler.h"
#include "StartRecordingEventHandler.h" 
#include "StopRecordingEventHandler.h"
#include "PlayReplayEventHandler.h"
#include <SDL.h>
#include <thread>
#include <iostream>
#include <unordered_map>
#include <set>
#include <tuple>
#include <ctime>
#include <cstdlib>

// Helper function to spawn food at a random position inside the walls
NamedSprite* spawnFood(int screenWidth, int screenHeight, int foodSize, int wallThickness, size_t type, Timeline& globalTimeline) {
    int x = wallThickness + (rand() % ((screenWidth - 2 * wallThickness) / foodSize)) * foodSize;
    int y = wallThickness + (rand() % ((screenHeight - 2 * wallThickness) / foodSize)) * foodSize;
    std::cout << "Spawning food at (" << x << ", " << y << ")" << std::endl;
    SDL_Color foodColor = { 255, 255, 0, 255 };
    PositionComponent* foodPos = new StandardPosition(static_cast<double>(x), static_cast<double>(y), foodSize, foodSize);
    DrawerComponent* foodDrawer = new SimpleRectDrawer(foodColor);
    Timeline foodTimeline(&globalTimeline, 64);
    NamedSprite* food = new NamedSprite("Food", type, foodPos, nullptr, nullptr, foodDrawer, foodTimeline, x, y);
    return food;
}

int main(int argc, char* argv[]) {
    // Initialize SDL 
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return -1;
    }

    // Screen dimensions
    const int screenWidth = 800;
    const int screenHeight = 800;

    // Initialize WindowManager
    WindowManager windowManager;
    if (!windowManager.init(screenWidth, screenHeight)) {
        std::cerr << "Failed to initialize WindowManager!" << std::endl;
        SDL_Quit();
        return -1;
    }

    // Initialize random seed
    srand(static_cast<unsigned>(time(0)));

    int snakeSize = 30; // Size of each segment
    int wallThickness = 20; // Thickness of the walls

    // Initialize game engine components
    Timeline globalTimeline(nullptr, 1);
    PhysicsEngine physics;
    GameWorld gameWorld(screenWidth, screenHeight);
    GameTypes types;
    size_t food_type = types.getTypeHash("food");
    size_t snake_type = types.getTypeHash("snake");
    size_t wall_type = types.getTypeHash("wall");

    GameState gameState(globalTimeline, gameWorld, physics, windowManager, types);

    // Create the snake head
    SDL_Color snakeColor = { 0, 255, 0, 255 };
    PositionComponent* headPos = new StandardPosition(static_cast<double>(screenWidth / 2),
        static_cast<double>(screenHeight / 2),
        snakeSize, snakeSize);
    ControllableJumper* snakeMovement = new ControllableJumper(5, 0, true);
    DrawerComponent* snakeDrawer = new SimpleRectDrawer(snakeColor);
    Timeline snakeTimeline(&globalTimeline, 64);
    NamedSprite* snakeHead = new NamedSprite("SnakeHead", snake_type, headPos, snakeMovement, snakeMovement,
        snakeDrawer, snakeTimeline, screenWidth / 2, screenHeight / 2);
    gameWorld.addObject(snakeHead);

    // Create initial food
    NamedSprite* food = spawnFood(screenWidth, screenHeight, snakeSize, wallThickness, food_type, globalTimeline);
    gameWorld.addObject(food);

    // Add walls around the edges
    SDL_Color brown = { 139, 69, 19, 255 };

    // Top wall
    {
        PositionComponent* topWallPos = new StandardPosition(0, 0, screenWidth, wallThickness);
        DrawerComponent* topWallDrawer = new SimpleRectDrawer(brown);
        Timeline topWallTimeline(&globalTimeline, 64);
        NamedSprite* topWall = new NamedSprite("TopWall", wall_type, topWallPos,
            nullptr, nullptr, topWallDrawer, topWallTimeline, 0, 0);
        gameWorld.addObject(topWall);
    }

    // Bottom wall  
    {
        PositionComponent* bottomWallPos = new StandardPosition(0, screenHeight - wallThickness, screenWidth, wallThickness);
        DrawerComponent* bottomWallDrawer = new SimpleRectDrawer(brown);
        Timeline bottomWallTimeline(&globalTimeline, 64);
        NamedSprite* bottomWall = new NamedSprite("BottomWall", wall_type, bottomWallPos,
            nullptr, nullptr, bottomWallDrawer, bottomWallTimeline, 0, screenHeight - wallThickness);
        gameWorld.addObject(bottomWall);
    }

    // Left wall
    {
        PositionComponent* leftWallPos = new StandardPosition(0, 0, wallThickness, screenHeight);
        DrawerComponent* leftWallDrawer = new SimpleRectDrawer(brown);
        Timeline leftWallTimeline(&globalTimeline, 64);
        NamedSprite* leftWall = new NamedSprite("LeftWall", wall_type, leftWallPos,
            nullptr, nullptr, leftWallDrawer, leftWallTimeline, 0, 0);
        gameWorld.addObject(leftWall);
    }

    // Right wall
    {
        PositionComponent* rightWallPos = new StandardPosition(screenWidth - wallThickness, 0, wallThickness, screenHeight);
        DrawerComponent* rightWallDrawer = new SimpleRectDrawer(brown);
        Timeline rightWallTimeline(&globalTimeline, 64);
        NamedSprite* rightWall = new NamedSprite("RightWall", wall_type, rightWallPos,
            nullptr, nullptr, rightWallDrawer, rightWallTimeline, screenWidth - wallThickness, 0);
        gameWorld.addObject(rightWall);
    }

    // Snake body segments 
    std::vector<NamedSprite*> snakeBody;

    bool isRunning = true;
    SDL_Event event;

    // Define movement directions
    enum Direction { UP, DOWN, LEFT, RIGHT };
    Direction currentDirection = RIGHT; // Start moving to the right by default

    while (isRunning) {
        // Handle SDL events
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                isRunning = false;
            }

            // Handle key events
            if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                case SDLK_UP:
                    if (currentDirection != DOWN) // Prevent reversing into itself
                        currentDirection = UP;
                    break;
                case SDLK_DOWN:
                    if (currentDirection != UP)
                        currentDirection = DOWN;
                    break;
                case SDLK_LEFT:
                    if (currentDirection != RIGHT)
                        currentDirection = LEFT;
                    break;
                case SDLK_RIGHT:
                    if (currentDirection != LEFT)
                        currentDirection = RIGHT;
                    break;
                default:
                    break;
                }
            }
        }

        // Record current tail position before moving the snake
        double oldTailX, oldTailY;
        if (!snakeBody.empty()) {
            auto* tailPos = snakeBody.back()->getPosition();
            oldTailX = tailPos->getX();
            oldTailY = tailPos->getY();
            //std::cout << "Old tail position: (" << oldTailX << ", " << oldTailY << ")" << std::endl;

        }
        else {
            // If there are no body segments, use snake head's current position as old tail position 
            oldTailX = snakeHead->getPosition()->getX();
            oldTailY = snakeHead->getPosition()->getY();
            //std::cout << "No body segments, using head position as old tail position: (" << oldTailX << ", " << oldTailY << ")" << std::endl;

        }

        // Update snake head position based on the current direction
        switch (currentDirection) {
        case UP:
            snakeHead->getPosition()->setY(snakeHead->getPosition()->getY() - 10); // Move up
            break;
        case DOWN:
            snakeHead->getPosition()->setY(snakeHead->getPosition()->getY() + 10); // Move down
            break;
        case LEFT:
            snakeHead->getPosition()->setX(snakeHead->getPosition()->getX() - 10); // Move left
            break;
        case RIGHT:
            snakeHead->getPosition()->setX(snakeHead->getPosition()->getX() + 10); // Move right
            break;
        }

        // Process any pending events   
        gameState.processPendingEvents();

        // Move the snake's body segments AFTER moving the head
        if (!snakeBody.empty()) {
            for (size_t i = snakeBody.size() - 1; i > 0; --i) {
                snakeBody[i]->getPosition()->setX(snakeBody[i - 1]->getPosition()->getX());
                snakeBody[i]->getPosition()->setY(snakeBody[i - 1]->getPosition()->getY());
                //std::cout << "Segment " << i << " moved to (" << snakeBody[i]->getPosition()->getX() << ", " << snakeBody[i]->getPosition()->getY() << ")" << std::endl;

            }
            // First body segment follows the head
            snakeBody[0]->getPosition()->setX(snakeHead->getPosition()->getX());
            snakeBody[0]->getPosition()->setY(snakeHead->getPosition()->getY());
            //std::cout << "Segment 0 moved to (" << snakeBody[0]->getPosition()->getX() << ", " << snakeBody[0]->getPosition()->getY() << ")" << std::endl;

        }

        // Check collision with food AFTER moving the body  
        auto* headP = snakeHead->getPosition();
        auto* foodPos = food->getPosition();
        if (headP->getX() < foodPos->getX() + foodPos->getWidth() &&
            headP->getX() + headP->getWidth() > foodPos->getX() &&
            headP->getY() < foodPos->getY() + foodPos->getHeight() &&
            headP->getY() + headP->getHeight() > foodPos->getY()) {

            //std::cout << "Snake ate food!" << std::endl;
            //std::cout << "Adding new segment at (" << oldTailX << ", " << oldTailY << ")" << std::endl;

            // Use oldTailX, oldTailY to add a new body segment at the old tail position
            PositionComponent* bodyPos = new StandardPosition(oldTailX, oldTailY, snakeSize, snakeSize);
            DrawerComponent* bodyDrawer = new SimpleRectDrawer(snakeColor);
            Timeline bodyTimeline(&globalTimeline, 64);
            auto* newSegment = new NamedSprite("SnakeSegment", snake_type, bodyPos, nullptr, nullptr, bodyDrawer,
                bodyTimeline, oldTailX, oldTailY);
            snakeBody.push_back(newSegment);
            gameWorld.addObject(newSegment);

            //std::cout << "New segment added, snake body length: " << snakeBody.size() << std::endl;


            // Respawn food
            gameWorld.removeObject(food->getName());
            food = spawnFood(screenWidth, screenHeight, snakeSize, wallThickness, food_type, globalTimeline);
            gameWorld.addObject(food);
        }

        // Check for collisions with walls 
        if (headP->getX() < wallThickness || headP->getY() < wallThickness ||
            headP->getX() + headP->getWidth() > screenWidth - wallThickness ||
            headP->getY() + headP->getHeight() > screenHeight - wallThickness) {
            std::cout << "Game Over-The snake hit the wall.\n";
            isRunning = false;
        }

        // Render the game
        windowManager.updateWindow(gameState);

        // Add a small delay for consistent movement  
        SDL_Delay(100); // Adjust the delay to control the snake's speed
    }

    windowManager.close();
    SDL_Quit();

    return 0;
}
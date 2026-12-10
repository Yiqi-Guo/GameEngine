#include <iostream>
#include <string>
#include <SDL.h>
#include <vector>
#include "GameState.h"
#include "GameWorld.h"
#include "PhysicsEngine.h"
#include "WindowManager.h"
#include "GameTypes.h"
#include "EventManager.h"
#include "Timeline.h"
#include "NamedSprite.h"
#include "StandardPosition.h"
#include "SimpleRectDrawer.h"
#include "MovementComponent.h"
#include "InputComponent.h"
#include "PositionComponent.h"

// 外星人的移动逻辑：每2秒向下移动一定距离
class AlienMovement : public MovementComponent {
private:
    Uint32 lastDropTime;              // 记录上次下降的时间
    const double DROP_INTERVAL = 2000; // 下降间隔时间（毫秒）
    const double DROP_DISTANCE = 30;   // 每次下降的距离（像素）

public:
    AlienMovement() : lastDropTime(SDL_GetTicks()) {}

    double getDx() const override { return 0; }
    double getDy() const override { return 0; }
    void setDx(double) override {}
    void setDy(double) override {}

    void move(NamedSprite& sprite, GameState& gameState, double dt) override {
        Uint32 currentTime = SDL_GetTicks();
        if (currentTime - lastDropTime >= DROP_INTERVAL) {
            PositionComponent* pos = sprite.getPosition();
            pos->setY(pos->getY() + DROP_DISTANCE);
            lastDropTime = currentTime;
        }
    }
};

// 碰撞检测辅助函数
bool checkCollision(PositionComponent* a, PositionComponent* b) {
    return (a->getX() < b->getX() + b->getWidth() &&
        a->getX() + a->getWidth() > b->getX() &&
        a->getY() < b->getY() + b->getHeight() &&
        a->getY() + a->getHeight() > b->getY());
}

// 检查游戏是否结束
bool checkGameOver(GameWorld& gameWorld, int screenHeight) {
    NamedSprite* player = gameWorld.getObjectByName("player");
    if (!player) return false;

    auto playerPos = player->getPosition();

    for (const auto& pair : gameWorld.getObjects()) {
        if (pair.first.find("alien") != std::string::npos) {
            auto* alien = pair.second;
            auto* alienPos = alien->getPosition();

            // 检查外星人是否到达底部或与飞船相撞
            if (alienPos->getY() + alienPos->getHeight() >= screenHeight - 50) {
                std::cout << "Game Over - Aliens reached bottom!\n";
                return true;
            }

            if (checkCollision(alienPos, playerPos)) {
                std::cout << "Game Over - Collision with player!\n";
                return true;
            }
        }
    }
    return false;
}

// 创建新的子弹
void createBullet(NamedSprite* player, GameState& gameState) {
    if (!player) return;

    static int bulletCount = 0;
    PositionComponent* playerPos = player->getPosition();

    // 从飞船中心顶部创建子弹
    double bulletX = playerPos->getX() + playerPos->getWidth() / 2 - 2.5;
    double bulletY = playerPos->getY() - 10;

    StandardPosition* bulletPos = new StandardPosition(bulletX, bulletY, 5, 10);
    SimpleRectDrawer* bulletDrawer = new SimpleRectDrawer({ 255, 255, 0, 255 });  // 黄色子弹

    std::string bulletName = "bullet_" + std::to_string(bulletCount++);

    // 创建子弹精灵（不需要移动组件，因为在主循环中处理移动）
    NamedSprite* bullet = new NamedSprite(
        bulletName,
        gameState.getGameTypes().getTypeHash("bullet"),
        bulletPos,
        nullptr,
        nullptr,
        bulletDrawer,
        player->getTimeline(),
        bulletX,
        bulletY
    );

    gameState.getGameWorld().addObject(bullet);
}

int main(int argc, char** argv) {
    // 初始化SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
        return -1;
    }

    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 600;

    // 初始化游戏系统
    WindowManager window;
    if (!window.init(SCREEN_WIDTH, SCREEN_HEIGHT)) {
        std::cerr << "Window initialization failed" << std::endl;
        return 1;
    }

    Timeline timeline(nullptr, 1);
    GameWorld gameWorld(SCREEN_WIDTH, SCREEN_HEIGHT);
    PhysicsEngine physics;
    GameTypes types;
    GameState gameState(timeline, gameWorld, physics, window, types);

    // 创建玩家飞船
    {
        double px = SCREEN_WIDTH / 2.0 - 15;
        double py = SCREEN_HEIGHT - 60;
        StandardPosition* pPos = new StandardPosition(px, py, 30, 20);
        SimpleRectDrawer* pDrawer = new SimpleRectDrawer({ 255, 255, 255, 255 });

        NamedSprite* player = new NamedSprite(
            "player",
            types.getTypeHash("player"),
            pPos,
            nullptr,
            nullptr,
            pDrawer,
            timeline,
            px, py
        );
        gameWorld.addObject(player);
    }

    // 创建外星人阵列
    {
        int ALIEN_ROWS = 3;
        int ALIEN_COLS = 6;
        double alienWidth = 30.0;
        double alienHeight = 30.0;
        double gapX = 50.0;
        double gapY = 40.0;

        // 计算使外星人阵列居中
        double totalWidth = ALIEN_COLS * (alienWidth + gapX) - gapX;
        double startX = (SCREEN_WIDTH - totalWidth) / 2.0;
        double startY = 50.0;

        for (int r = 0; r < ALIEN_ROWS; r++) {
            for (int c = 0; c < ALIEN_COLS; c++) {
                double ax = startX + c * (alienWidth + gapX);
                double ay = startY + r * gapY;

                StandardPosition* aPos = new StandardPosition(ax, ay, alienWidth, alienHeight);
                AlienMovement* aMove = new AlienMovement();
                SimpleRectDrawer* aDrawer = new SimpleRectDrawer({ 0, 255, 0, 255 });

                std::string alienName = "alien_" + std::to_string(r) + "_" + std::to_string(c);
                NamedSprite* alien = new NamedSprite(
                    alienName,
                    types.getTypeHash("alien"),
                    aPos,
                    aMove,
                    nullptr,
                    aDrawer,
                    timeline,
                    ax, ay
                );
                gameWorld.addObject(alien);
            }
        }
    }

    // 游戏主循环
    bool running = true;
    Uint32 lastShotTime = 0;
    const double PLAYER_SPEED = 300.0;   // 飞船移动速度
    const double BULLET_SPEED = 400.0;   // 子弹移动速度

    while (running) {
        // 处理SDL事件
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8* keystate = SDL_GetKeyboardState(NULL);

        // 处理飞船移动和射击
        NamedSprite* player = gameWorld.getObjectByName("player");
        if (player) {
            // 处理左右移动
            if (keystate[SDL_SCANCODE_LEFT] && player->getPosition()->getX() > 0) {
                double newX = player->getPosition()->getX() - PLAYER_SPEED * 0.016;
                player->getPosition()->setX(newX);
            }
            if (keystate[SDL_SCANCODE_RIGHT] &&
                player->getPosition()->getX() + player->getPosition()->getWidth() < SCREEN_WIDTH) {
                double newX = player->getPosition()->getX() + PLAYER_SPEED * 0.016;
                player->getPosition()->setX(newX);
            }

            // 处理射击
            if (keystate[SDL_SCANCODE_SPACE]) {
                Uint32 currentTime = SDL_GetTicks();
                if (currentTime - lastShotTime >= 500) {
                    createBullet(player, gameState);
                    lastShotTime = currentTime;
                }
            }
        }

        // 处理子弹移动和碰撞
        std::vector<std::string> bulletsToRemove;
        std::vector<std::string> aliensToRemove;

        for (const auto& pair : gameWorld.getObjects()) {
            if (pair.first.find("bullet") != std::string::npos) {
                NamedSprite* bullet = pair.second;

                // 更新子弹位置
                double newY = bullet->getPosition()->getY() - BULLET_SPEED * 0.016;
                bullet->getPosition()->setY(newY);

                // 检查子弹是否超出屏幕
                if (newY < 0) {
                    bulletsToRemove.push_back(pair.first);
                    continue;
                }

                // 检查子弹与外星人的碰撞
                for (const auto& alienPair : gameWorld.getObjects()) {
                    if (alienPair.first.find("alien") != std::string::npos) {
                        NamedSprite* alien = alienPair.second;

                        if (checkCollision(bullet->getPosition(), alien->getPosition())) {
                            std::cout << "Hit alien: " << alienPair.first << "\n";
                            bulletsToRemove.push_back(pair.first);
                            aliensToRemove.push_back(alienPair.first);
                            break;
                        }
                    }
                }
            }
        }

        // 移除被击中的外星人和超出屏幕的子弹
        for (const auto& bulletName : bulletsToRemove) {
            gameWorld.removeObject(bulletName);
        }
        for (const auto& alienName : aliensToRemove) {
            gameWorld.removeObject(alienName);
        }

        // 更新游戏状态
        gameState.step(keystate);

        // 检查游戏是否结束
        if (checkGameOver(gameWorld, SCREEN_HEIGHT)) {
            running = false;
        }

        // 更新显示
        window.updateWindow(gameState);
        SDL_Delay(16);  // 约60 FPS
    }

    // 清理资源
    window.close();
    SDL_Quit();
    return 0;
}
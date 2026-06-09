#ifndef GAME_H
#define GAME_H

#include <SDL2/SDL.h>
#include <vector>
#include <memory>
#include <string>
#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "PowerUp.h"
#include "Renderer.h"

enum class GameState {
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER
};

class Game {
public:
    Game();
    ~Game();
    
    bool init(const std::string& title, int width, int height);
    void handleEvents();
    void update();
    void render();
    void clean();
    
    bool isRunning() const { return running; }
    int getScore() const { return score; }
    
private:
    void spawnEnemy();
    void spawnPowerUp(float x, float y);
    void checkCollisions();
    void resetGame();
    void triggerBomb();
    void renderUI();
    void renderMenu();
    void renderGameOver();
    void loadHighScore();
    void saveHighScore();
    
    SDL_Window* window;
    SDL_Renderer* sdlRenderer;
    std::unique_ptr<Renderer> renderer;
    
    std::unique_ptr<Player> player;
    std::vector<std::unique_ptr<Enemy>> enemies;
    std::vector<std::unique_ptr<Bullet>> playerBullets;
    std::vector<std::unique_ptr<Bullet>> enemyBullets;
    std::vector<std::unique_ptr<PowerUp>> powerUps;
    
    bool running;
    GameState state;
    int score;
    int highScore;
    int enemySpawnTimer;
    int enemySpawnInterval;
    int screenWidth;
    int screenHeight;
    int bombEffect;  // 炸弹效果计时
    int combo;       // 连击数
    int comboTimer;  // 连击计时
    bool newRecord;  // 本局是否打破最高分纪录
    
    Uint32 lastTime;
    float deltaTime;
};

#endif // GAME_H

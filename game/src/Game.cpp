#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <emscripten.h>
#include <emscripten/html5.h>

Game::Game()
    : window(nullptr)
    , sdlRenderer(nullptr)
    , running(false)
    , state(GameState::MENU)
    , score(0)
    , highScore(0)
    , newHighScore(false)
    , enemySpawnTimer(0)
    , enemySpawnInterval(90)
    , screenWidth(800)
    , screenHeight(600)
    , bombEffect(0)
    , combo(0)
    , comboTimer(0)
    , lastTime(0)
    , deltaTime(0) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

Game::~Game() {
    clean();
}

bool Game::init(const std::string& title, int width, int height) {
    screenWidth = width;
    screenHeight = height;
    
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        SDL_Log("SDL init failed: %s", SDL_GetError());
        return false;
    }
    
    window = SDL_CreateWindow(
        title.c_str(),
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width, height,
        SDL_WINDOW_SHOWN
    );
    
    if (!window) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        return false;
    }
    
    sdlRenderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!sdlRenderer) {
        SDL_Log("Renderer creation failed: %s", SDL_GetError());
        return false;
    }
    
    renderer = std::make_unique<Renderer>(sdlRenderer, width, height);
    
    // 初始化玩家
    player = std::make_unique<Player>(width / 2 - 25, height - 80, 50, 50);
    player->setBounds(0, width, 0, height);
    
    // 加载历史最高分
    loadHighScore();
    
    running = true;
    lastTime = SDL_GetTicks();
    
    return true;
}

void Game::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            running = false;
        }
        
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
                case SDLK_ESCAPE:
                    if (state == GameState::PLAYING) {
                        state = GameState::PAUSED;
                    } else if (state == GameState::PAUSED) {
                        state = GameState::PLAYING;
                    }
                    break;
                case SDLK_RETURN:
                case SDLK_SPACE:
                    if (state == GameState::MENU) {
                        resetGame();
                        state = GameState::PLAYING;
                    } else if (state == GameState::GAME_OVER) {
                        state = GameState::MENU;
                    }
                    break;
            }
        }
    }
    
    if (state != GameState::PLAYING) return;
    
    const Uint8* keystate = SDL_GetKeyboardState(nullptr);
    
    // 移动控制
    float dx = 0, dy = 0;
    if (keystate[SDL_SCANCODE_LEFT] || keystate[SDL_SCANCODE_A]) dx -= 1;
    if (keystate[SDL_SCANCODE_RIGHT] || keystate[SDL_SCANCODE_D]) dx += 1;
    if (keystate[SDL_SCANCODE_UP] || keystate[SDL_SCANCODE_W]) dy -= 1;
    if (keystate[SDL_SCANCODE_DOWN] || keystate[SDL_SCANCODE_S]) dy += 1;
    
    player->setVelocity(dx * 6.0f, dy * 6.0f);
    
    // 射击
    if (keystate[SDL_SCANCODE_SPACE]) {
        auto bullets = player->shoot();
        for (auto& bullet : bullets) {
            playerBullets.push_back(std::move(bullet));
        }
    }
}

void Game::update() {
    Uint32 currentTime = SDL_GetTicks();
    deltaTime = (currentTime - lastTime) / 1000.0f;
    lastTime = currentTime;
    
    if (state != GameState::PLAYING) return;
    
    // 炸弹效果
    if (bombEffect > 0) {
        bombEffect--;
    }
    
    // 连击计时
    if (comboTimer > 0) {
        comboTimer--;
        if (comboTimer <= 0) {
            combo = 0;
        }
    }
    
    // 更新玩家
    player->update();
    
    // 生成敌人
    enemySpawnTimer++;
    if (enemySpawnTimer >= enemySpawnInterval) {
        spawnEnemy();
        enemySpawnTimer = 0;
        // 逐渐加快敌人生成速度
        if (enemySpawnInterval > 30) {
            enemySpawnInterval--;
        }
    }
    
    // 更新敌人
    for (auto& enemy : enemies) {
        enemy->update();
        
        // 敌人射击
        auto bullet = enemy->shoot();
        if (bullet) {
            enemyBullets.push_back(std::move(bullet));
        }
    }
    
    // 更新子弹
    for (auto& bullet : playerBullets) {
        bullet->update();
    }
    for (auto& bullet : enemyBullets) {
        bullet->update();
    }
    
    // 更新道具
    for (auto& powerUp : powerUps) {
        powerUp->update();
    }
    
    // 移除超出屏幕的对象
    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
            [this](const std::unique_ptr<Enemy>& e) {
                return e->getY() > screenHeight;
            }),
        enemies.end()
    );
    
    playerBullets.erase(
        std::remove_if(playerBullets.begin(), playerBullets.end(),
            [](const std::unique_ptr<Bullet>& b) {
                return !b->isActive();
            }),
        playerBullets.end()
    );
    
    enemyBullets.erase(
        std::remove_if(enemyBullets.begin(), enemyBullets.end(),
            [this](const std::unique_ptr<Bullet>& b) {
                return !b->isActive() || b->getY() > screenHeight;
            }),
        enemyBullets.end()
    );
    
    powerUps.erase(
        std::remove_if(powerUps.begin(), powerUps.end(),
            [](const std::unique_ptr<PowerUp>& p) {
                return !p->isActive();
            }),
        powerUps.end()
    );
    
    // 碰撞检测
    checkCollisions();
    
    // 检查游戏结束
    if (player->getLives() <= 0) {
        newHighScore = false;
        if (score > highScore) {
            highScore = score;
            newHighScore = true;
            saveHighScore();
        }
        state = GameState::GAME_OVER;
    }
}

void Game::render() {
    SDL_SetRenderDrawColor(sdlRenderer, 10, 10, 30, 255);
    SDL_RenderClear(sdlRenderer);
    
    // 炸弹效果（屏幕闪白）
    if (bombEffect > 20) {
        SDL_SetRenderDrawColor(sdlRenderer, 255, 255, 255, 200);
        SDL_Rect fullScreen = {0, 0, screenWidth, screenHeight};
        SDL_RenderFillRect(sdlRenderer, &fullScreen);
    }
    
    // 渲染星空背景
    renderer->renderStarfield();
    
    if (state == GameState::MENU) {
        renderMenu();
    } else if (state == GameState::GAME_OVER) {
        renderGameOver();
    } else {
        // 渲染道具
        for (auto& powerUp : powerUps) {
            renderer->renderPowerUp(*powerUp);
        }
        
        // 渲染游戏对象
        for (auto& enemy : enemies) {
            renderer->renderEnemy(*enemy);
        }
        
        for (auto& bullet : playerBullets) {
            renderer->renderBullet(*bullet, true);
        }
        
        for (auto& bullet : enemyBullets) {
            renderer->renderBullet(*bullet, false);
        }
        
        renderer->renderPlayer(*player);
        
        // 渲染UI
        renderUI();
        
        if (state == GameState::PAUSED) {
            renderer->renderText("PAUSED", screenWidth / 2 - 80, screenHeight / 2 - 20, {255, 255, 0, 255});
            renderer->renderText("Press ESC to continue", screenWidth / 2 - 120, screenHeight / 2 + 20, {200, 200, 200, 255});
        }
    }
    
    SDL_RenderPresent(sdlRenderer);
}

void Game::spawnEnemy() {
    int x = std::rand() % (screenWidth - 40);
    int type;
    
    // 10%概率生成精英敌人
    if (std::rand() % 100 < 10) {
        type = 3;
    } else {
        type = std::rand() % 3; // 原有3种敌人类型
    }
    
    auto enemy = std::make_unique<Enemy>(x, -50, 40, 40, type);
    enemy->setBounds(0, screenWidth, 0, screenHeight);
    enemies.push_back(std::move(enemy));
}

void Game::spawnPowerUp(float x, float y) {
    // 30% 概率掉落道具
    if (std::rand() % 100 < 30) {
        int typeRand = std::rand() % 100;
        PowerUpType type;
        
        if (typeRand < 20) {
            type = PowerUpType::TRIPLE_SHOT;
        } else if (typeRand < 35) {
            type = PowerUpType::SPREAD_SHOT;
        } else if (typeRand < 50) {
            type = PowerUpType::LASER;
        } else if (typeRand < 65) {
            type = PowerUpType::SHIELD;
        } else if (typeRand < 78) {
            type = PowerUpType::SPEED_UP;
        } else if (typeRand < 90) {
            type = PowerUpType::HEALTH;
        } else {
            type = PowerUpType::BOMB;
        }
        
        powerUps.push_back(std::make_unique<PowerUp>(x, y, type));
    }
}

void Game::triggerBomb() {
    bombEffect = 30;
    
    // 消灭所有敌人
    for (auto& enemy : enemies) {
        score += enemy->getScoreValue();
    }
    enemies.clear();
    
    // 清除所有敌方子弹
    enemyBullets.clear();
}

void Game::checkCollisions() {
    // 玩家子弹与敌人碰撞
    for (auto& bullet : playerBullets) {
        if (!bullet->isActive()) continue;
        
        for (auto it = enemies.begin(); it != enemies.end();) {
            if (bullet->collidesWith((*it)->getX(), (*it)->getY(), 
                                      (*it)->getWidth(), (*it)->getHeight())) {
                
                // 非穿透子弹命中后消失
                if (!bullet->isPiercing()) {
                    bullet->setActive(false);
                }
                
                (*it)->takeDamage(bullet->getDamage());
                
                if ((*it)->isDestroyed()) {
                    // 连击奖励
                    combo++;
                    comboTimer = 60;  // 1秒内连击有效
                    int comboBonus = combo > 1 ? (combo - 1) * 5 : 0;
                    
                    score += (*it)->getScoreValue() + comboBonus;
                    
                    // 掉落道具
                    spawnPowerUp((*it)->getX() + (*it)->getWidth() / 2, (*it)->getY());
                    
                    it = enemies.erase(it);
                } else {
                    ++it;
                }
                
                if (!bullet->isPiercing()) break;
            } else {
                ++it;
            }
        }
    }
    
    // 道具与玩家碰撞
    for (auto& powerUp : powerUps) {
        if (!powerUp->isActive()) continue;
        
        if (powerUp->collidesWith(player->getX(), player->getY(),
                                   player->getWidth(), player->getHeight())) {
            PowerUpType type = powerUp->getType();
            
            if (type == PowerUpType::BOMB) {
                triggerBomb();
            } else {
                player->applyPowerUp(type);
            }
            
            powerUp->setActive(false);
            score += 5;  // 拾取道具加分
        }
    }
    
    // 敌人子弹与玩家碰撞
    for (auto& bullet : enemyBullets) {
        if (!bullet->isActive()) continue;
        
        if (bullet->collidesWith(player->getX(), player->getY(),
                                  player->getWidth(), player->getHeight())) {
            bullet->setActive(false);
            player->takeDamage(1);
        }
    }
    
    // 敌人与玩家碰撞
    for (auto it = enemies.begin(); it != enemies.end();) {
        if (player->collidesWith((*it)->getX(), (*it)->getY(),
                                  (*it)->getWidth(), (*it)->getHeight())) {
            player->takeDamage(1);
            it = enemies.erase(it);
        } else {
            ++it;
        }
    }
}

void Game::resetGame() {
    enemies.clear();
    playerBullets.clear();
    enemyBullets.clear();
    powerUps.clear();
    
    player->reset(screenWidth / 2 - 25, screenHeight - 80);
    
    score = 0;
    newHighScore = false;
    combo = 0;
    comboTimer = 0;
    bombEffect = 0;
    enemySpawnTimer = 0;
    enemySpawnInterval = 90;
}

void Game::renderUI() {
    // 分数
    char scoreText[64];
    snprintf(scoreText, sizeof(scoreText), "Score: %d", score);
    renderer->renderText(scoreText, 10, 10, {255, 255, 255, 255});
    
    // 最高分
    char highScoreText[64];
    snprintf(highScoreText, sizeof(highScoreText), "High: %d", highScore);
    renderer->renderText(highScoreText, 10, 35, {255, 215, 0, 255});
    
    // 连击显示
    if (combo > 1) {
        char comboText[32];
        snprintf(comboText, sizeof(comboText), "x%d COMBO!", combo);
        renderer->renderText(comboText, 10, 60, {255, 100, 100, 255});
    }
    
    // 当前武器
    if (player->getCurrentWeapon() != BulletType::NORMAL) {
        const char* weaponName = "";
        SDL_Color weaponColor = {255, 255, 255, 255};
        
        switch (player->getCurrentWeapon()) {
            case BulletType::TRIPLE:
                weaponName = "TRIPLE";
                weaponColor = {0, 255, 255, 255};
                break;
            case BulletType::SPREAD:
                weaponName = "SPREAD";
                weaponColor = {255, 255, 0, 255};
                break;
            case BulletType::LASER:
                weaponName = "LASER";
                weaponColor = {255, 0, 255, 255};
                break;
            default:
                break;
        }
        
        renderer->renderText(weaponName, screenWidth / 2 - 30, 10, weaponColor);
        
        // 武器剩余时间条
        int barWidth = 60;
        int remainingWidth = (player->getWeaponTimer() * barWidth) / 600;
        SDL_Rect barBg = {screenWidth / 2 - 30, 30, barWidth, 6};
        SDL_Rect barFill = {screenWidth / 2 - 30, 30, remainingWidth, 6};
        
        SDL_SetRenderDrawColor(sdlRenderer, 50, 50, 50, 255);
        SDL_RenderFillRect(sdlRenderer, &barBg);
        SDL_SetRenderDrawColor(sdlRenderer, weaponColor.r, weaponColor.g, weaponColor.b, 255);
        SDL_RenderFillRect(sdlRenderer, &barFill);
    }
    
    // 护盾指示
    if (player->hasShield()) {
        renderer->renderText("SHIELD", screenWidth - 80, 40, {0, 200, 255, 255});
    }
    
    // 生命值
    renderer->renderLives(player->getLives(), screenWidth - 120, 10);
}

void Game::renderMenu() {
    renderer->renderText("SPACE SHOOTER", screenWidth / 2 - 140, 120, {0, 255, 255, 255}, 2.0f);
    renderer->renderText("Destroy the alien ships!", screenWidth / 2 - 120, 200, {200, 200, 200, 255});
    
    renderer->renderText("Controls:", screenWidth / 2 - 50, 260, {255, 255, 255, 255});
    renderer->renderText("Arrow Keys / WASD - Move", screenWidth / 2 - 130, 290, {180, 180, 180, 255});
    renderer->renderText("SPACE - Shoot", screenWidth / 2 - 70, 320, {180, 180, 180, 255});
    renderer->renderText("ESC - Pause", screenWidth / 2 - 60, 350, {180, 180, 180, 255});
    
    renderer->renderText("Power-Ups:", screenWidth / 2 - 60, 400, {255, 255, 0, 255});
    renderer->renderText("T-Triple  S-Spread  L-Laser", screenWidth / 2 - 140, 430, {100, 200, 255, 255});
    renderer->renderText("Shield  Speed  Health  Bomb", screenWidth / 2 - 140, 460, {100, 255, 100, 255});
    
    renderer->renderText("Press ENTER to Start", screenWidth / 2 - 110, 530, {255, 255, 0, 255});
}

void Game::renderGameOver() {
    renderer->renderText("GAME OVER", screenWidth / 2 - 100, 180, {255, 0, 0, 255}, 2.0f);
    
    char scoreText[64];
    snprintf(scoreText, sizeof(scoreText), "Final Score: %d", score);
    renderer->renderText(scoreText, screenWidth / 2 - 80, 280, {255, 255, 255, 255});
    
    char highScoreText[64];
    snprintf(highScoreText, sizeof(highScoreText), "High Score: %d", highScore);
    renderer->renderText(highScoreText, screenWidth / 2 - 80, 320, {255, 215, 0, 255});
    
    // 显示新纪录提示
    if (newHighScore) {
        // 闪烁效果
        int flash = (SDL_GetTicks() / 300) % 2;
        if (flash == 0) {
            renderer->renderText("NEW HIGH SCORE!", screenWidth / 2 - 95, 360, {0, 255, 255, 255});
        } else {
            renderer->renderText("NEW HIGH SCORE!", screenWidth / 2 - 95, 360, {255, 255, 0, 255});
        }
    } else {
        // 未破纪录提示
        int diff = highScore - score;
        if (diff > 0) {
            char diffText[64];
            snprintf(diffText, sizeof(diffText), "%d points to beat!", diff);
            renderer->renderText(diffText, screenWidth / 2 - 70, 360, {150, 150, 255, 255});
        }
    }
    
    renderer->renderText("Press ENTER to return", screenWidth / 2 - 110, 420, {200, 200, 200, 255});
}

void Game::clean() {
    player.reset();
    enemies.clear();
    playerBullets.clear();
    enemyBullets.clear();
    powerUps.clear();
    renderer.reset();
    
    if (sdlRenderer) {
        SDL_DestroyRenderer(sdlRenderer);
        sdlRenderer = nullptr;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    SDL_Quit();
}

void Game::loadHighScore() {
    // 使用Emscripten从localStorage读取最高分
    int savedHighScore = EM_ASM_INT({
        var highScore = localStorage.getItem('spaceShooterHighScore');
        if (highScore !== null) {
            return parseInt(highScore);
        }
        return 0;
    });
    
    highScore = savedHighScore;
}

void Game::saveHighScore() {
    // 使用Emscripten保存最高分到localStorage
    EM_ASM({
        localStorage.setItem('spaceShooterHighScore', $0);
    }, highScore);
}

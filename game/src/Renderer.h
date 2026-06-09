#ifndef RENDERER_H
#define RENDERER_H

#include <SDL2/SDL.h>
#include <vector>
#include <string>

class Player;
class Enemy;
class Bullet;
class PowerUp;

struct Star {
    float x, y;
    float speed;
    int brightness;
};

class Renderer {
public:
    Renderer(SDL_Renderer* renderer, int width, int height);
    ~Renderer();
    
    void renderPlayer(const Player& player);
    void renderEnemy(const Enemy& enemy);
    void renderBullet(const Bullet& bullet, bool isPlayerBullet);
    void renderPowerUp(const PowerUp& powerUp);
    void renderStarfield();
    void renderText(const std::string& text, int x, int y, SDL_Color color, float scale = 1.0f);
    void renderLives(int lives, int x, int y);
    
private:
    void drawRect(float x, float y, int w, int h, SDL_Color color);
    void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3, SDL_Color color);
    void drawCircle(int cx, int cy, int radius, SDL_Color color);
    void drawCircleOutline(int cx, int cy, int radius, SDL_Color color);
    void drawLine(int x1, int y1, int x2, int y2, SDL_Color color);
    void drawChar(char c, int x, int y, SDL_Color color, float scale);
    void drawGlow(int cx, int cy, int radius, SDL_Color color);
    
    SDL_Renderer* renderer;
    int screenWidth;
    int screenHeight;
    std::vector<Star> stars;
    int frameCounter;
};

#endif // RENDERER_H

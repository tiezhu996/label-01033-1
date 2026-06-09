#ifndef ENEMY_H
#define ENEMY_H

#include "Bullet.h"
#include <memory>
#include <vector>

class Enemy {
public:
    Enemy(float x, float y, int width, int height, int type = 0);
    
    void update();
    void update(float playerX, float playerY);
    void setBounds(int minX, int maxX, int minY, int maxY);
    std::vector<std::unique_ptr<Bullet>> shoot();
    void takeDamage(int damage);
    
    float getX() const { return x; }
    float getY() const { return y; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getType() const { return type; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    bool isDestroyed() const { return health <= 0; }
    int getScoreValue() const;
    
private:
    float x, y;
    float vx, vy;
    int width, height;
    int type;
    int health;
    int maxHealth;
    int shootCooldown;
    int shootInterval;
    int movePattern;
    int patternTimer;
    int minX, maxX, minY, maxY;
    float targetX, targetY;
    int burstCount;
};

#endif // ENEMY_H

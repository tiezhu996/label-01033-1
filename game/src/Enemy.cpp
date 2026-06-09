#include "Enemy.h"
#include <cmath>
#include <cstdlib>

Enemy::Enemy(float x, float y, int width, int height, int type)
    : x(x), y(y), vx(0), vy(2)
    , width(width), height(height)
    , type(type)
    , health(1)
    , maxHealth(1)
    , shootCooldown(0)
    , shootInterval(120)
    , movePattern(0)
    , patternTimer(0)
    , minX(0), maxX(800), minY(0), maxY(600)
    , targetX(0), targetY(0)
    , burstCount(0) {
    
    switch (type) {
        case 0:
            health = 1;
            maxHealth = 1;
            vy = 2;
            shootInterval = 120;
            break;
        case 1:
            health = 1;
            maxHealth = 1;
            vy = 4;
            shootInterval = 180;
            break;
        case 2:
            health = 3;
            maxHealth = 3;
            vy = 1;
            shootInterval = 60;
            break;
        case 3:
            health = 5;
            maxHealth = 5;
            vy = 1.5f;
            shootInterval = 90;
            width = 50;
            height = 50;
            break;
    }
    
    movePattern = std::rand() % 3;
    shootCooldown = std::rand() % shootInterval;
}

void Enemy::update() {
    update(x, y);
}

void Enemy::update(float playerX, float playerY) {
    patternTimer++;
    targetX = playerX;
    targetY = playerY;
    
    switch (type) {
        case 0:
        case 1:
        case 2:
            switch (movePattern) {
                case 0:
                    break;
                case 1:
                    vx = std::sin(patternTimer * 0.05f) * 3;
                    break;
                case 2:
                    if (patternTimer % 60 < 30) {
                        vx = 2;
                    } else {
                        vx = -2;
                    }
                    break;
            }
            break;
            
        case 3:
            {
                float dx = playerX - x;
                float dy = playerY - y;
                float dist = std::sqrt(dx * dx + dy * dy);
                if (dist > 0) {
                    float trackSpeed = 1.8f;
                    vx = (dx / dist) * trackSpeed + std::sin(patternTimer * 0.08f) * 2.5f;
                }
                
                if (y < 80) {
                    vy = 1.5f;
                } else if (y > maxY * 0.4f) {
                    vy = -0.8f;
                } else {
                    vy = std::sin(patternTimer * 0.03f) * 1.2f;
                }
            }
            break;
    }
    
    x += vx;
    y += vy;
    
    if (x < minX) {
        x = minX;
        vx = std::abs(vx);
    }
    if (x > maxX - width) {
        x = maxX - width;
        vx = -std::abs(vx);
    }
    
    if (shootCooldown > 0) shootCooldown--;
}

void Enemy::setBounds(int minX, int maxX, int minY, int maxY) {
    this->minX = minX;
    this->maxX = maxX;
    this->minY = minY;
    this->maxY = maxY;
}

std::vector<std::unique_ptr<Bullet>> Enemy::shoot() {
    std::vector<std::unique_ptr<Bullet>> bullets;
    
    if (shootCooldown > 0) return bullets;
    if (y < 0 || y > maxY * 0.7) return bullets;
    
    shootCooldown = shootInterval;
    
    switch (type) {
        case 0:
        case 1:
        case 2:
            {
                float bulletVY = (type == 2) ? 4.0f : 5.0f;
                bullets.push_back(std::make_unique<Bullet>(
                    x + width / 2 - 3,
                    y + height,
                    6, 12,
                    0, bulletVY,
                    false
                ));
            }
            break;
            
        case 3:
            {
                float cx = x + width / 2 - 3;
                float cy = y + height;
                float dx = targetX - x;
                float dy = targetY - y;
                float dist = std::sqrt(dx * dx + dy * dy);
                float baseVx = 0, baseVy = 5;
                if (dist > 0) {
                    baseVx = (dx / dist) * 4;
                    baseVy = (dy / dist) * 4;
                }
                
                for (int i = -1; i <= 1; i++) {
                    float angle = i * 0.3f;
                    float vx = baseVx * std::cos(angle) - baseVy * std::sin(angle);
                    float vy = baseVx * std::sin(angle) + baseVy * std::cos(angle);
                    bullets.push_back(std::make_unique<Bullet>(
                        cx, cy, 8, 8, vx, vy, false
                    ));
                }
            }
            break;
    }
    
    return bullets;
}

void Enemy::takeDamage(int damage) {
    health -= damage;
}

int Enemy::getScoreValue() const {
    switch (type) {
        case 0: return 10;
        case 1: return 15;
        case 2: return 30;
        case 3: return 50;
        default: return 10;
    }
}

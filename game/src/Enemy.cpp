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
    , minX(0), maxX(800), minY(0), maxY(600) {
    
    // 根据类型设置属性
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
            health = 6;
            maxHealth = 6;
            vy = 1.5f;
            shootInterval = 35;
            movePattern = 3;
            break;
    }
    
    if (type != 3) {
        movePattern = std::rand() % 3;
    }
    shootCooldown = std::rand() % shootInterval;
}

void Enemy::update() {
    patternTimer++;
    
    // 移动模式
    switch (movePattern) {
        case 0: // 直线下落
            break;
        case 1: // 正弦波移动
            vx = std::sin(patternTimer * 0.05f) * 3;
            break;
        case 2:
            if (patternTimer % 60 < 30) {
                vx = 2;
            } else {
                vx = -2;
            }
            break;
        case 3:
            vx = std::sin(patternTimer * 0.03f) * 5.0f;
            vy = 1.5f + std::abs(std::cos(patternTimer * 0.02f)) * 2.0f;
            break;
    }
    
    x += vx;
    y += vy;
    
    // 水平边界反弹
    if (x < minX) {
        x = minX;
        vx = std::abs(vx);
    }
    if (x > maxX - width) {
        x = maxX - width;
        vx = -std::abs(vx);
    }
    
    // 射击冷却
    if (shootCooldown > 0) shootCooldown--;
}

void Enemy::setBounds(int minX, int maxX, int minY, int maxY) {
    this->minX = minX;
    this->maxX = maxX;
    this->minY = minY;
    this->maxY = maxY;
}

std::unique_ptr<Bullet> Enemy::shoot() {
    if (shootCooldown > 0) return nullptr;
    if (y < 0 || y > maxY * 0.6) return nullptr; // 只在屏幕上半部分射击
    
    shootCooldown = shootInterval;
    
    float bulletVY = 5;
    if (type == 2) bulletVY = 4;
    
    float bulletVX = 0;
    if (type == 3) {
        bulletVX = ((std::rand() % 3) - 1) * 2.0f;
        bulletVY = 5.5f;
    }
    
    return std::make_unique<Bullet>(
        x + width / 2 - 3,
        y + height,
        6, 12,
        bulletVX, bulletVY,
        false
    );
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

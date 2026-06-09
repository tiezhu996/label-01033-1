#include "Enemy.h"
#include <cmath>
#include <cstdlib>

Enemy::Enemy(float x, float y, int width, int height, int type)
    : x(x), y(y), vx(0), vy(2)
    , width(width), height(height)
    , type(type)
    , health(1)
    , shootCooldown(0)
    , shootInterval(120)
    , movePattern(0)
    , patternTimer(0)
    , minX(0), maxX(800), minY(0), maxY(600) {
    
    // 根据类型设置属性
    switch (type) {
        case 0: // 普通敌人
            health = 1;
            vy = 2;
            shootInterval = 120;
            break;
        case 1: // 快速敌人
            health = 1;
            vy = 4;
            shootInterval = 180;
            break;
        case 2: // 重型敌人
            health = 3;
            vy = 1;
            shootInterval = 60;
            break;
        case 3: // 精英敌人
            health = 6;
            vy = 2;
            shootInterval = 45;
            break;
    }
    
    // 随机移动模式
    if (type == 3) {
        // 精英敌人使用专属威胁性移动模式
        movePattern = 3 + (std::rand() % 2);
    } else {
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
        case 2: // Z字形移动
            if (patternTimer % 60 < 30) {
                vx = 2;
            } else {
                vx = -2;
            }
            break;
        case 3: // 精英追踪式（横向加速摆动 + 偶尔下冲）
            vx = std::sin(patternTimer * 0.08f) * 5;
            if (patternTimer % 180 < 30) {
                vy = 5; // 突进
            } else {
                vy = 2;
            }
            break;
        case 4: // 精英环绕式（更大幅度横向移动 + 节奏停顿）
            vx = std::cos(patternTimer * 0.04f) * 6;
            if (patternTimer % 120 < 20) {
                vy = 0; // 短暂悬停伺机射击
            } else {
                vy = 2;
            }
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
    if (type == 2) bulletVY = 4; // 重型敌人子弹稍慢
    if (type == 3) bulletVY = 6; // 精英敌人子弹稍快
    
    return std::make_unique<Bullet>(
        x + width / 2 - 3,
        y + height,
        6, 12,
        0, bulletVY,  // 向下移动
        false         // 敌人子弹
    );
}

void Enemy::takeDamage(int damage) {
    health -= damage;
}

int Enemy::getScoreValue() const {
    switch (type) {
        case 0: return 10;  // 普通敌人
        case 1: return 15;  // 快速敌人
        case 2: return 30;  // 重型敌人
        case 3: return 60;  // 精英敌人
        default: return 10;
    }
}

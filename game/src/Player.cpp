#include "Player.h"
#include <algorithm>
#include <cmath>

Player::Player(float x, float y, int width, int height)
    : x(x), y(y), vx(0), vy(0)
    , width(width), height(height)
    , lives(3)
    , shootCooldown(0)
    , invulnerableTimer(0)
    , shieldTimer(0)
    , weaponTimer(0)
    , speedMultiplier(1.0f)
    , speedTimer(0)
    , currentWeapon(BulletType::NORMAL)
    , minX(0), maxX(800), minY(0), maxY(600)
    , engineFrame(0)
    , engineTimer(0) {
}

void Player::update() {
    x += vx * speedMultiplier;
    y += vy * speedMultiplier;
    
    // 边界限制
    x = std::max(static_cast<float>(minX), std::min(x, static_cast<float>(maxX - width)));
    y = std::max(static_cast<float>(minY), std::min(y, static_cast<float>(maxY - height)));
    
    // 冷却计时
    if (shootCooldown > 0) shootCooldown--;
    if (invulnerableTimer > 0) invulnerableTimer--;
    if (shieldTimer > 0) shieldTimer--;
    
    // 武器计时器
    if (weaponTimer > 0) {
        weaponTimer--;
        if (weaponTimer <= 0) {
            currentWeapon = BulletType::NORMAL;
        }
    }
    
    // 速度计时器
    if (speedTimer > 0) {
        speedTimer--;
        if (speedTimer <= 0) {
            speedMultiplier = 1.0f;
        }
    }
    
    // 引擎动画
    engineTimer++;
    if (engineTimer % 4 == 0) {
        engineFrame = (engineFrame + 1) % 4;
    }
    
    // 速度衰减
    vx *= 0.9f;
    vy *= 0.9f;
}

void Player::setVelocity(float vx, float vy) {
    this->vx = vx;
    this->vy = vy;
}

void Player::setBounds(int minX, int maxX, int minY, int maxY) {
    this->minX = minX;
    this->maxX = maxX;
    this->minY = minY;
    this->maxY = maxY;
}

std::vector<std::unique_ptr<Bullet>> Player::shoot() {
    std::vector<std::unique_ptr<Bullet>> bullets;
    
    if (shootCooldown > 0) return bullets;
    
    float centerX = x + width / 2;
    float bulletY = y - 10;
    
    switch (currentWeapon) {
        case BulletType::NORMAL:
            shootCooldown = 10;
            bullets.push_back(std::make_unique<Bullet>(
                centerX - 3, bulletY, 6, 15, 0, -12, true, BulletType::NORMAL
            ));
            break;
            
        case BulletType::TRIPLE:
            shootCooldown = 12;
            // 中间子弹
            bullets.push_back(std::make_unique<Bullet>(
                centerX - 3, bulletY, 6, 15, 0, -12, true, BulletType::TRIPLE
            ));
            // 左边子弹
            bullets.push_back(std::make_unique<Bullet>(
                centerX - 15, bulletY + 5, 6, 15, -1, -11, true, BulletType::TRIPLE
            ));
            // 右边子弹
            bullets.push_back(std::make_unique<Bullet>(
                centerX + 9, bulletY + 5, 6, 15, 1, -11, true, BulletType::TRIPLE
            ));
            break;
            
        case BulletType::SPREAD:
            shootCooldown = 15;
            // 5发散射子弹
            for (int i = -2; i <= 2; i++) {
                float angle = i * 0.2f;
                bullets.push_back(std::make_unique<Bullet>(
                    centerX - 4, bulletY, 8, 8,
                    std::sin(angle) * 4, -10 * std::cos(angle),
                    true, BulletType::SPREAD
                ));
            }
            break;
            
        case BulletType::LASER:
            shootCooldown = 5;
            bullets.push_back(std::make_unique<Bullet>(
                centerX - 2, bulletY - 20, 4, 30, 0, -15, true, BulletType::LASER
            ));
            break;
            
        default:
            shootCooldown = 10;
            bullets.push_back(std::make_unique<Bullet>(
                centerX - 3, bulletY, 6, 15, 0, -12, true, BulletType::NORMAL
            ));
            break;
    }
    
    return bullets;
}

void Player::takeDamage(int damage) {
    // 护盾保护
    if (shieldTimer > 0) {
        shieldTimer = 0;  // 护盾消耗
        return;
    }
    
    if (invulnerableTimer > 0) return;
    
    lives -= damage;
    invulnerableTimer = 120; // 2秒无敌时间
}

void Player::reset(float x, float y) {
    this->x = x;
    this->y = y;
    this->vx = 0;
    this->vy = 0;
    this->lives = 3;
    this->shootCooldown = 0;
    this->invulnerableTimer = 60;
    this->shieldTimer = 0;
    this->weaponTimer = 0;
    this->speedMultiplier = 1.0f;
    this->speedTimer = 0;
    this->currentWeapon = BulletType::NORMAL;
}

void Player::applyPowerUp(PowerUpType type) {
    switch (type) {
        case PowerUpType::TRIPLE_SHOT:
            currentWeapon = BulletType::TRIPLE;
            weaponTimer = 600;  // 10秒
            break;
        case PowerUpType::SPREAD_SHOT:
            currentWeapon = BulletType::SPREAD;
            weaponTimer = 600;
            break;
        case PowerUpType::LASER:
            currentWeapon = BulletType::LASER;
            weaponTimer = 480;  // 8秒
            break;
        case PowerUpType::SHIELD:
            shieldTimer = 600;  // 10秒护盾
            break;
        case PowerUpType::SPEED_UP:
            speedMultiplier = 1.5f;
            speedTimer = 480;
            break;
        case PowerUpType::HEALTH:
            if (lives < 5) lives++;
            break;
        case PowerUpType::BOMB:
            // 炸弹效果在 Game 类中处理
            break;
    }
}

bool Player::collidesWith(float ox, float oy, int ow, int oh) const {
    if (invulnerableTimer > 0) return false;
    if (shieldTimer > 0) return false;
    
    return x < ox + ow &&
           x + width > ox &&
           y < oy + oh &&
           y + height > oy;
}

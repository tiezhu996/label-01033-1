#include "Bullet.h"

Bullet::Bullet(float x, float y, int width, int height, float vx, float vy, bool isPlayerBullet, BulletType type)
    : x(x), y(y)
    , vx(vx), vy(vy)
    , width(width), height(height)
    , active(true)
    , playerBullet(isPlayerBullet)
    , type(type)
    , damage(1)
    , piercing(false)
    , animFrame(0)
    , animTimer(0) {
    
    // 根据子弹类型设置属性
    switch (type) {
        case BulletType::NORMAL:
            damage = 1;
            break;
        case BulletType::TRIPLE:
            damage = 1;
            break;
        case BulletType::SPREAD:
            damage = 1;
            this->width = 8;
            this->height = 8;
            break;
        case BulletType::LASER:
            damage = 2;
            piercing = true;
            this->width = 4;
            this->height = 30;
            break;
        case BulletType::ENEMY_NORMAL:
            damage = 1;
            break;
        case BulletType::ENEMY_AIMED:
            damage = 1;
            break;
    }
}

void Bullet::update() {
    if (!active) return;
    
    x += vx;
    y += vy;
    
    // 动画
    animTimer++;
    if (animTimer % 5 == 0) {
        animFrame = (animFrame + 1) % 4;
    }
    
    // 超出屏幕范围则失效
    if (y < -30 || y > 650 || x < -30 || x > 850) {
        active = false;
    }
}

bool Bullet::collidesWith(float ox, float oy, int ow, int oh) const {
    if (!active) return false;
    
    return x < ox + ow &&
           x + width > ox &&
           y < oy + oh &&
           y + height > oy;
}

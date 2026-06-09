#ifndef BULLET_H
#define BULLET_H

enum class BulletType {
    NORMAL,         // 普通子弹
    TRIPLE,         // 三重射击子弹
    SPREAD,         // 散射子弹
    LASER,          // 激光（穿透）
    ENEMY_NORMAL,   // 敌人普通子弹
    ENEMY_AIMED     // 敌人追踪子弹
};

class Bullet {
public:
    Bullet(float x, float y, int width, int height, float vx, float vy, bool isPlayerBullet, BulletType type = BulletType::NORMAL);
    
    void update();
    bool collidesWith(float ox, float oy, int ow, int oh) const;
    
    float getX() const { return x; }
    float getY() const { return y; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    bool isActive() const { return active; }
    bool isFromPlayer() const { return playerBullet; }
    BulletType getType() const { return type; }
    int getDamage() const { return damage; }
    bool isPiercing() const { return piercing; }
    void setActive(bool active) { this->active = active; }
    int getAnimFrame() const { return animFrame; }
    
private:
    float x, y;
    float vx, vy;
    int width, height;
    bool active;
    bool playerBullet;
    BulletType type;
    int damage;
    bool piercing;  // 是否穿透
    int animFrame;
    int animTimer;
};

#endif // BULLET_H

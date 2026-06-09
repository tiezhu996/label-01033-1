#ifndef POWERUP_H
#define POWERUP_H

enum class PowerUpType {
    TRIPLE_SHOT,    // 三重射击
    SPREAD_SHOT,    // 散射
    LASER,          // 激光
    SHIELD,         // 护盾
    SPEED_UP,       // 加速
    HEALTH,         // 生命恢复
    BOMB            // 炸弹（清屏）
};

class PowerUp {
public:
    PowerUp(float x, float y, PowerUpType type);
    
    void update();
    bool collidesWith(float ox, float oy, int ow, int oh) const;
    
    float getX() const { return x; }
    float getY() const { return y; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    PowerUpType getType() const { return type; }
    bool isActive() const { return active; }
    void setActive(bool active) { this->active = active; }
    int getAnimFrame() const { return animFrame; }
    
private:
    float x, y;
    float vy;
    int width, height;
    PowerUpType type;
    bool active;
    int animFrame;
    int animTimer;
};

#endif // POWERUP_H

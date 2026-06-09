#ifndef PLAYER_H
#define PLAYER_H

#include "Bullet.h"
#include "PowerUp.h"
#include <memory>
#include <vector>

class Player {
public:
    Player(float x, float y, int width, int height);
    
    void update();
    void setVelocity(float vx, float vy);
    void setBounds(int minX, int maxX, int minY, int maxY);
    std::vector<std::unique_ptr<Bullet>> shoot();
    void takeDamage(int damage);
    void reset(float x, float y);
    void applyPowerUp(PowerUpType type);
    
    bool collidesWith(float ox, float oy, int ow, int oh) const;
    
    float getX() const { return x; }
    float getY() const { return y; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getLives() const { return lives; }
    bool isInvulnerable() const { return invulnerableTimer > 0; }
    bool hasShield() const { return shieldTimer > 0; }
    BulletType getCurrentWeapon() const { return currentWeapon; }
    int getWeaponTimer() const { return weaponTimer; }
    float getSpeedMultiplier() const { return speedMultiplier; }
    int getEngineFrame() const { return engineFrame; }
    
private:
    float x, y;
    float vx, vy;
    int width, height;
    int lives;
    int shootCooldown;
    int invulnerableTimer;
    int shieldTimer;
    int weaponTimer;
    float speedMultiplier;
    int speedTimer;
    BulletType currentWeapon;
    int minX, maxX, minY, maxY;
    int engineFrame;
    int engineTimer;
};

#endif // PLAYER_H

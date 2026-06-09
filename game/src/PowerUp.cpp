#include "PowerUp.h"
#include <cmath>

PowerUp::PowerUp(float x, float y, PowerUpType type)
    : x(x), y(y)
    , vy(1.5f)
    , width(30), height(30)
    , type(type)
    , active(true)
    , animFrame(0)
    , animTimer(0) {
}

void PowerUp::update() {
    if (!active) return;
    
    // 缓慢下落 + 左右飘动
    y += vy;
    x += std::sin(animTimer * 0.1f) * 0.5f;
    
    // 动画帧
    animTimer++;
    if (animTimer % 10 == 0) {
        animFrame = (animFrame + 1) % 4;
    }
    
    // 超出屏幕
    if (y > 650) {
        active = false;
    }
}

bool PowerUp::collidesWith(float ox, float oy, int ow, int oh) const {
    if (!active) return false;
    
    return x < ox + ow &&
           x + width > ox &&
           y < oy + oh &&
           y + height > oy;
}

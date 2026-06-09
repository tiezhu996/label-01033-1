#include "Renderer.h"
#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "PowerUp.h"
#include <cstdlib>
#include <cmath>

// 简单的像素字体数据 (5x7)
static const char* fontData[128];

static void initFontData() {
    static bool initialized = false;
    if (initialized) return;
    initialized = true;
    
    for (int i = 0; i < 128; i++) fontData[i] = nullptr;
    
    fontData['A'] = "01110100011111110001100011";
    fontData['B'] = "11110100011111010001111101";
    fontData['C'] = "01110100011000010001011101";
    fontData['D'] = "11100100101000110010111001";
    fontData['E'] = "11111100001111010000111111";
    fontData['F'] = "11111100001111010000100001";
    fontData['G'] = "01111100001001110001011101";
    fontData['H'] = "10001100011111110001100011";
    fontData['I'] = "11111001000010000100111111";
    fontData['J'] = "00111000100001000010111001";
    fontData['K'] = "10001100101110010010100011";
    fontData['L'] = "10000100001000010000111111";
    fontData['M'] = "10001110111010110001100011";
    fontData['N'] = "10001110011010110011100011";
    fontData['O'] = "01110100011000110001011101";
    fontData['P'] = "11110100011111010000100001";
    fontData['Q'] = "01110100011000101010011011";
    fontData['R'] = "11110100011111010010100011";
    fontData['S'] = "01111100000111000001111101";
    fontData['T'] = "11111001000010000100001001";
    fontData['U'] = "10001100011000110001011101";
    fontData['V'] = "10001100011000101010001001";
    fontData['W'] = "10001100011010110101010101";
    fontData['X'] = "10001010100010001010100011";
    fontData['Y'] = "10001010100010000100001001";
    fontData['Z'] = "11111000100010001000111111";
    
    fontData['0'] = "01110100011001110101110011";
    fontData['1'] = "00100011000010000100111111";
    fontData['2'] = "01110100010001001000111111";
    fontData['3'] = "11110000010011000001111101";
    fontData['4'] = "00010001101001011111000101";
    fontData['5'] = "11111100001111000001111101";
    fontData['6'] = "01110100001111010001011101";
    fontData['7'] = "11111000010001000100010001";
    fontData['8'] = "01110100010111010001011101";
    fontData['9'] = "01110100010111100001011101";
    
    fontData[' '] = "00000000000000000000000001";
    fontData[':'] = "00000001000000000100000001";
    fontData['-'] = "00000000000111000000000001";
    fontData['/'] = "00001000100010001000100001";
    fontData['!'] = "00100001000010000000001001";
    fontData['?'] = "01110100010001000100000101";
    fontData['.'] = "00000000000000000000001001";
    fontData[','] = "00000000000000000100010001";
}

Renderer::Renderer(SDL_Renderer* renderer, int width, int height)
    : renderer(renderer)
    , screenWidth(width)
    , screenHeight(height)
    , frameCounter(0) {
    
    initFontData();
    
    // 初始化星星（多层）
    for (int i = 0; i < 150; i++) {
        Star star;
        star.x = std::rand() % width;
        star.y = std::rand() % height;
        star.speed = 0.3f + (std::rand() % 100) / 40.0f;
        star.brightness = 80 + std::rand() % 176;
        stars.push_back(star);
    }
}

Renderer::~Renderer() {
}

void Renderer::renderPlayer(const Player& player) {
    float x = player.getX();
    float y = player.getY();
    int w = player.getWidth();
    int h = player.getHeight();
    
    // 闪烁效果（无敌时）
    if (player.isInvulnerable()) {
        if ((SDL_GetTicks() / 80) % 2 == 0) return;
    }
    
    // 护盾效果
    if (player.hasShield()) {
        int shieldRadius = w / 2 + 15;
        int pulse = (SDL_GetTicks() / 50) % 10;
        SDL_Color shieldColor = {0, 200, 255, static_cast<Uint8>(100 + pulse * 10)};
        drawCircleOutline(x + w/2, y + h/2, shieldRadius, shieldColor);
        drawCircleOutline(x + w/2, y + h/2, shieldRadius - 2, {0, 150, 200, 80});
    }
    
    // 飞船主体颜色
    SDL_Color bodyColor = {0, 180, 255, 255};
    SDL_Color wingColor = {0, 130, 200, 255};
    SDL_Color cockpitColor = {150, 220, 255, 255};
    SDL_Color detailColor = {100, 200, 255, 255};
    
    // 根据武器类型改变颜色
    switch (player.getCurrentWeapon()) {
        case BulletType::TRIPLE:
            bodyColor = {0, 255, 255, 255};
            break;
        case BulletType::SPREAD:
            bodyColor = {255, 255, 0, 255};
            break;
        case BulletType::LASER:
            bodyColor = {255, 0, 255, 255};
            break;
        default:
            break;
    }
    
    // 主机身
    drawTriangle(x + w/2, y, x + w/4, y + h*0.65f, x + w*3/4, y + h*0.65f, bodyColor);
    
    // 机身中部
    drawRect(x + w/4, y + h*0.4f, w/2, h*0.35f, bodyColor);
    
    // 左翼
    drawTriangle(x - 5, y + h, x + w/4, y + h*0.35f, x + w/4, y + h*0.9f, wingColor);
    drawRect(x + 2, y + h*0.6f, w/5, h*0.35f, wingColor);
    
    // 右翼
    drawTriangle(x + w + 5, y + h, x + w*3/4, y + h*0.35f, x + w*3/4, y + h*0.9f, wingColor);
    drawRect(x + w - w/5 - 2, y + h*0.6f, w/5, h*0.35f, wingColor);
    
    // 驾驶舱
    drawCircle(x + w/2, y + h*0.35f, 8, cockpitColor);
    drawCircle(x + w/2, y + h*0.35f, 5, {200, 240, 255, 255});
    
    // 机身细节
    drawRect(x + w/2 - 2, y + h*0.5f, 4, h*0.2f, detailColor);
    
    // 引擎火焰（动态）
    int engineFrame = player.getEngineFrame();
    int flameHeight = 12 + (engineFrame % 4) * 3;
    
    // 左引擎
    SDL_Color flameCore = {255, 200, 100, 255};
    SDL_Color flameOuter = {255, 100, 50, 200};
    drawTriangle(x + w/4 - 3, y + h, x + w/4, y + h + flameHeight, x + w/4 + 3, y + h, flameCore);
    drawTriangle(x + w/4 - 5, y + h, x + w/4, y + h + flameHeight - 3, x + w/4 + 5, y + h, flameOuter);
    
    // 右引擎
    drawTriangle(x + w*3/4 - 3, y + h, x + w*3/4, y + h + flameHeight, x + w*3/4 + 3, y + h, flameCore);
    drawTriangle(x + w*3/4 - 5, y + h, x + w*3/4, y + h + flameHeight - 3, x + w*3/4 + 5, y + h, flameOuter);
    
    // 速度加成效果
    if (player.getSpeedMultiplier() > 1.0f) {
        SDL_Color boostColor = {255, 150, 0, 150};
        drawTriangle(x + w/4, y + h + 5, x + w/4, y + h + 25, x + w/4 + 3, y + h + 5, boostColor);
        drawTriangle(x + w*3/4, y + h + 5, x + w*3/4, y + h + 25, x + w*3/4 - 3, y + h + 5, boostColor);
    }
}

void Renderer::renderEnemy(const Enemy& enemy) {
    float x = enemy.getX();
    float y = enemy.getY();
    int w = enemy.getWidth();
    int h = enemy.getHeight();
    int type = enemy.getType();
    
    SDL_Color mainColor, accentColor, glowColor;
    
    switch (type) {
        case 0: // 普通敌人 - 绿色飞碟
            mainColor = {50, 200, 50, 255};
            accentColor = {100, 255, 100, 255};
            glowColor = {50, 255, 50, 100};
            break;
        case 1: // 快速敌人 - 黄色战机
            mainColor = {200, 200, 50, 255};
            accentColor = {255, 255, 100, 255};
            glowColor = {255, 255, 50, 100};
            break;
        case 2: { // 重型敌人 - 红色重甲
            mainColor = {200, 50, 50, 255};
            accentColor = {255, 100, 100, 255};
            glowColor = {255, 50, 50, 100};
            // 显示血量条
            int barWidth = w - 4;
            int healthWidth = (enemy.getHealth() * barWidth) / 3;
            drawRect(x + 2, y - 10, barWidth, 5, {50, 50, 50, 200});
            drawRect(x + 2, y - 10, healthWidth, 5, {255, 50, 50, 255});
            break;
        }
        case 3: { // 精英敌人 - 紫金精英
            mainColor = {180, 50, 200, 255};
            accentColor = {255, 215, 0, 255};
            glowColor = {200, 100, 255, 120};
            // 显示血量条（精英敌人6点血）
            int eliteBarWidth = w - 4;
            int eliteHealthWidth = (enemy.getHealth() * eliteBarWidth) / 6;
            drawRect(x + 2, y - 12, eliteBarWidth, 6, {30, 30, 50, 220});
            drawRect(x + 2, y - 12, eliteHealthWidth, 6, {255, 215, 0, 255});
            // 外发光效果
            int glowPulse = (SDL_GetTicks() / 80) % 8;
            drawCircleOutline(x + w/2, y + h/2, w/2 + 4 + glowPulse, {255, 215, 0, 60});
            break;
        }
    }
    
    // 根据类型绘制不同造型
    if (type == 0) {
        // 飞碟造型
        drawCircle(x + w/2, y + h/2, w/2 - 2, mainColor);
        drawCircle(x + w/2, y + h/3, w/4, accentColor);
        drawRect(x + 2, y + h/2 - 2, w - 4, 8, mainColor);
        
        // 灯光
        int lightPhase = (SDL_GetTicks() / 150) % 4;
        if (lightPhase == 0) drawCircle(x + w/4, y + h*2/3, 4, {255, 255, 0, 255});
        if (lightPhase == 1) drawCircle(x + w/2, y + h*2/3 + 2, 4, {255, 255, 0, 255});
        if (lightPhase == 2) drawCircle(x + w*3/4, y + h*2/3, 4, {255, 255, 0, 255});
        if (lightPhase == 3) drawCircle(x + w/2, y + h*2/3 + 2, 4, {255, 255, 0, 255});
        
    } else if (type == 1) {
        // 快速战机造型
        drawTriangle(x + w/2, y + h, x, y, x + w, y, mainColor);
        drawTriangle(x + w/2, y + h*0.8f, x + w/4, y + h*0.2f, x + w*3/4, y + h*0.2f, accentColor);
        drawCircle(x + w/2, y + h*0.4f, 5, {255, 200, 100, 255});
        
    } else if (type == 2) {
        // 重型装甲造型
        drawRect(x + 5, y + 5, w - 10, h - 10, mainColor);
        drawRect(x + 10, y + 10, w - 20, h - 20, accentColor);
        
        // 装甲板
        drawRect(x, y + h/4, 8, h/2, mainColor);
        drawRect(x + w - 8, y + h/4, 8, h/2, mainColor);
        
        // 核心
        int pulse = (SDL_GetTicks() / 100) % 10;
        drawCircle(x + w/2, y + h/2, 8 + pulse/2, {255, 100, 100, 255});
        drawCircle(x + w/2, y + h/2, 5, {255, 200, 200, 255});
        
    } else {
        // 精英敌人 - 紫金精英战舰造型
        // 主体 - 六边形战舰
        drawTriangle(x + w/2, y, x, y + h/3, x + w, y + h/3, mainColor);
        drawRect(x + 5, y + h/3, w - 10, h/3, mainColor);
        drawTriangle(x + w/2, y + h, x, y + h*2/3, x + w, y + h*2/3, mainColor);
        
        // 金色装饰边框
        drawTriangle(x + w/2, y + 3, x + 8, y + h/3 - 2, x + w - 8, y + h/3 - 2, accentColor);
        drawRect(x + 8, y + h/3 + 2, w - 16, 3, accentColor);
        drawRect(x + 8, y + h*2/3 - 5, w - 16, 3, accentColor);
        
        // 中央核心 - 脉动能量核心
        int corePulse = (SDL_GetTicks() / 60) % 12;
        drawCircle(x + w/2, y + h/2, 10 + corePulse/2, {255, 100, 255, 220});
        drawCircle(x + w/2, y + h/2, 6 + corePulse/3, {255, 200, 255, 255});
        drawCircle(x + w/2, y + h/2, 3, {255, 255, 200, 255});
        
        // 侧翼武器
        drawRect(x - 3, y + h/3, 6, h/3, mainColor);
        drawRect(x + w - 3, y + h/3, 6, h/3, mainColor);
        drawRect(x - 5, y + h/2 - 2, 4, 4, accentColor);
        drawRect(x + w + 1, y + h/2 - 2, 4, 4, accentColor);
        
        // 顶部和底部装饰
        drawCircle(x + w/2, y + 4, 3, accentColor);
        drawCircle(x + w/2, y + h - 4, 3, accentColor);
    }
}

void Renderer::renderBullet(const Bullet& bullet, bool isPlayerBullet) {
    float x = bullet.getX();
    float y = bullet.getY();
    int w = bullet.getWidth();
    int h = bullet.getHeight();
    BulletType type = bullet.getType();
    int frame = bullet.getAnimFrame();
    
    SDL_Color color, glowColor;
    
    if (isPlayerBullet) {
        switch (type) {
            case BulletType::NORMAL:
                color = {0, 255, 255, 255};
                glowColor = {0, 200, 255, 100};
                drawRect(x, y, w, h, color);
                drawRect(x - 1, y - 2, w + 2, h + 4, glowColor);
                break;
                
            case BulletType::TRIPLE:
                color = {0, 255, 200, 255};
                glowColor = {0, 255, 200, 80};
                drawRect(x, y, w, h, color);
                drawCircle(x + w/2, y, 4, glowColor);
                break;
                
            case BulletType::SPREAD:
                color = {255, 255, 0, 255};
                glowColor = {255, 255, 0, 100};
                drawCircle(x + w/2, y + h/2, w/2, color);
                drawCircle(x + w/2, y + h/2, w/2 + 2, glowColor);
                break;
                
            case BulletType::LASER:
                color = {255, 0, 255, 255};
                glowColor = {255, 100, 255, 150};
                // 激光效果
                drawRect(x - 1, y, w + 2, h, glowColor);
                drawRect(x, y, w, h, color);
                // 闪烁效果
                if (frame % 2 == 0) {
                    drawRect(x - 2, y, 1, h, {255, 200, 255, 200});
                    drawRect(x + w + 1, y, 1, h, {255, 200, 255, 200});
                }
                break;
                
            default:
                color = {0, 255, 255, 255};
                drawRect(x, y, w, h, color);
        }
    } else {
        // 敌人子弹
        color = {255, 100, 100, 255};
        glowColor = {255, 50, 50, 100};
        
        drawCircle(x + w/2, y + h/2, w/2 + 1, glowColor);
        drawCircle(x + w/2, y + h/2, w/2, color);
        drawCircle(x + w/2, y + h/2, w/4, {255, 200, 200, 255});
    }
}

void Renderer::renderPowerUp(const PowerUp& powerUp) {
    float x = powerUp.getX();
    float y = powerUp.getY();
    int w = powerUp.getWidth();
    int h = powerUp.getHeight();
    PowerUpType type = powerUp.getType();
    int frame = powerUp.getAnimFrame();
    
    // 发光效果
    int glowSize = 3 + frame;
    SDL_Color bgColor, fgColor, iconColor;
    char icon = '?';
    
    switch (type) {
        case PowerUpType::TRIPLE_SHOT:
            bgColor = {0, 150, 150, 200};
            fgColor = {0, 255, 255, 255};
            iconColor = {255, 255, 255, 255};
            icon = 'T';
            break;
        case PowerUpType::SPREAD_SHOT:
            bgColor = {150, 150, 0, 200};
            fgColor = {255, 255, 0, 255};
            iconColor = {50, 50, 0, 255};
            icon = 'S';
            break;
        case PowerUpType::LASER:
            bgColor = {150, 0, 150, 200};
            fgColor = {255, 0, 255, 255};
            iconColor = {255, 255, 255, 255};
            icon = 'L';
            break;
        case PowerUpType::SHIELD:
            bgColor = {0, 100, 150, 200};
            fgColor = {0, 200, 255, 255};
            iconColor = {255, 255, 255, 255};
            icon = 'D';
            break;
        case PowerUpType::SPEED_UP:
            bgColor = {150, 100, 0, 200};
            fgColor = {255, 200, 0, 255};
            iconColor = {50, 25, 0, 255};
            icon = 'F';
            break;
        case PowerUpType::HEALTH:
            bgColor = {150, 50, 50, 200};
            fgColor = {255, 100, 100, 255};
            iconColor = {255, 255, 255, 255};
            icon = '+';
            break;
        case PowerUpType::BOMB:
            bgColor = {150, 80, 0, 200};
            fgColor = {255, 150, 0, 255};
            iconColor = {255, 255, 255, 255};
            icon = 'B';
            break;
    }
    
    // 外发光
    drawCircle(x + w/2, y + h/2, w/2 + glowSize, {bgColor.r, bgColor.g, bgColor.b, 80});
    
    // 主体
    drawCircle(x + w/2, y + h/2, w/2, bgColor);
    drawCircle(x + w/2, y + h/2, w/2 - 3, fgColor);
    
    // 图标
    drawChar(icon, x + w/2 - 4, y + h/2 - 4, iconColor, 1.0f);
}

void Renderer::renderStarfield() {
    frameCounter++;
    
    for (auto& star : stars) {
        // 更新位置
        star.y += star.speed;
        if (star.y > screenHeight) {
            star.y = 0;
            star.x = std::rand() % screenWidth;
            star.brightness = 80 + std::rand() % 176;
        }
        
        // 绘制星星
        int b = star.brightness;
        
        // 闪烁效果
        if (std::rand() % 100 < 2) {
            b = std::min(255, b + 50);
        }
        
        SDL_SetRenderDrawColor(renderer, b, b, b, 255);
        SDL_RenderDrawPoint(renderer, static_cast<int>(star.x), static_cast<int>(star.y));
        
        // 较亮的星星绘制更大
        if (star.brightness > 200) {
            SDL_RenderDrawPoint(renderer, static_cast<int>(star.x) + 1, static_cast<int>(star.y));
            SDL_RenderDrawPoint(renderer, static_cast<int>(star.x), static_cast<int>(star.y) + 1);
        }
    }
}

void Renderer::renderText(const std::string& text, int x, int y, SDL_Color color, float scale) {
    int offsetX = 0;
    for (char c : text) {
        char upper = (c >= 'a' && c <= 'z') ? c - 32 : c;
        drawChar(upper, x + offsetX, y, color, scale);
        offsetX += static_cast<int>(8 * scale);
    }
}

void Renderer::renderLives(int lives, int x, int y) {
    renderText("Lives:", x, y, {255, 255, 255, 255});
    
    for (int i = 0; i < lives; i++) {
        int hx = x + 55 + i * 18;
        int hy = y + 2;
        
        // 心形
        drawCircle(hx + 4, hy + 5, 5, {255, 50, 100, 255});
        drawCircle(hx + 11, hy + 5, 5, {255, 50, 100, 255});
        drawTriangle(hx, hy + 7, hx + 8, hy + 16, hx + 15, hy + 7, {255, 50, 100, 255});
    }
}

void Renderer::drawRect(float x, float y, int w, int h, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_Rect rect = {static_cast<int>(x), static_cast<int>(y), w, h};
    SDL_RenderFillRect(renderer, &rect);
}

void Renderer::drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    
    float minY = std::min({y1, y2, y3});
    float maxY = std::max({y1, y2, y3});
    
    for (int y = static_cast<int>(minY); y <= static_cast<int>(maxY); y++) {
        float minX = 10000, maxX = -10000;
        
        auto checkEdge = [&](float ax, float ay, float bx, float by) {
            if ((ay <= y && by >= y) || (by <= y && ay >= y)) {
                if (std::abs(by - ay) > 0.001f) {
                    float x = ax + (y - ay) * (bx - ax) / (by - ay);
                    minX = std::min(minX, x);
                    maxX = std::max(maxX, x);
                }
            }
        };
        
        checkEdge(x1, y1, x2, y2);
        checkEdge(x2, y2, x3, y3);
        checkEdge(x3, y3, x1, y1);
        
        if (minX <= maxX) {
            SDL_RenderDrawLine(renderer, 
                static_cast<int>(minX), y,
                static_cast<int>(maxX), y);
        }
    }
}

void Renderer::drawCircle(int cx, int cy, int radius, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x*x + y*y <= radius*radius) {
                SDL_RenderDrawPoint(renderer, cx + x, cy + y);
            }
        }
    }
}

void Renderer::drawCircleOutline(int cx, int cy, int radius, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    
    int x = radius;
    int y = 0;
    int err = 0;
    
    while (x >= y) {
        SDL_RenderDrawPoint(renderer, cx + x, cy + y);
        SDL_RenderDrawPoint(renderer, cx + y, cy + x);
        SDL_RenderDrawPoint(renderer, cx - y, cy + x);
        SDL_RenderDrawPoint(renderer, cx - x, cy + y);
        SDL_RenderDrawPoint(renderer, cx - x, cy - y);
        SDL_RenderDrawPoint(renderer, cx - y, cy - x);
        SDL_RenderDrawPoint(renderer, cx + y, cy - x);
        SDL_RenderDrawPoint(renderer, cx + x, cy - y);
        
        y++;
        if (err <= 0) {
            err += 2*y + 1;
        }
        if (err > 0) {
            x--;
            err -= 2*x + 1;
        }
    }
}

void Renderer::drawLine(int x1, int y1, int x2, int y2, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderDrawLine(renderer, x1, y1, x2, y2);
}

void Renderer::drawGlow(int cx, int cy, int radius, SDL_Color color) {
    for (int r = radius; r > 0; r -= 2) {
        Uint8 alpha = static_cast<Uint8>((color.a * r) / radius);
        drawCircle(cx, cy, r, {color.r, color.g, color.b, alpha});
    }
}

void Renderer::drawChar(char c, int x, int y, SDL_Color color, float scale) {
    int charIndex = static_cast<int>(static_cast<unsigned char>(c));
    if (charIndex < 0 || charIndex >= 128 || fontData[charIndex] == nullptr) return;
    
    const char* data = fontData[charIndex];
    int pixelSize = static_cast<int>(scale);
    if (pixelSize < 1) pixelSize = 1;
    
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 5; col++) {
            int idx = row * 5 + col;
            if (data[idx] == '1') {
                SDL_Rect rect = {
                    x + col * pixelSize,
                    y + row * pixelSize,
                    pixelSize,
                    pixelSize
                };
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }
}

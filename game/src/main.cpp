/**
 * Space Shooter - 外星飞船射击游戏
 * 主入口文件
 */

#include "Game.h"
#include <emscripten.h>
#include <emscripten/html5.h>

Game* game = nullptr;

void mainLoop() {
    if (game) {
        game->handleEvents();
        game->update();
        game->render();
    }
}

int main(int argc, char* argv[]) {
    game = new Game();
    
    if (!game->init("Space Shooter", 800, 600)) {
        return -1;
    }
    
    // Emscripten 主循环
    emscripten_set_main_loop(mainLoop, 60, 1);
    
    delete game;
    return 0;
}

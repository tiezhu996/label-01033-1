# 🚀 Space Shooter - 外星飞船射击游戏

一个使用 C++ 和 SDL2 开发的经典外星飞船射击游戏，通过 Emscripten 编译为 WebAssembly，可在浏览器中运行。

## How to Run

```bash
# 构建并启动游戏
docker compose up --build -d

# 停止游戏
docker compose down
```

## Services

| 服务名称 | 端口 | 描述 |
|---------|------|------|
| game | 8888 | 外星飞船射击游戏 (WebAssembly) |

访问地址: http://localhost:8888

## 测试账号

本游戏无需登录，直接访问即可开始游戏。

## 题目内容

**题目**: 用 C++ 写个打外星飞船的游戏

**实现方案**:
- 使用 C++ 和 SDL2 开发游戏逻辑
- 使用 Emscripten 编译为 WebAssembly
- 通过 Docker 容器化部署
- 支持浏览器在线游玩

---

## 🎮 游戏说明

### 操作方式

| 按键 | 功能 |
|------|------|
| ← / A | 向左移动 |
| → / D | 向右移动 |
| ↑ / W | 向上移动 |
| ↓ / S | 向下移动 |
| Space | 发射子弹 |
| ESC | 暂停/继续 |

### 游戏规则

1. 控制飞船躲避外星敌机
2. 发射子弹消灭敌机获得分数
3. 被敌机或敌方子弹击中会损失生命
4. 生命值归零游戏结束

### 技术栈

- **语言**: C++17
- **图形库**: SDL2
- **编译工具**: Emscripten (WebAssembly)
- **容器化**: Docker + Nginx
- **跨平台**: 支持 ARM64 和 AMD64

## 📁 项目结构

```
├── game/                    # C++ 游戏源码
│   ├── src/                 # 源代码
│   ├── assets/              # 游戏资源
│   ├── web/                 # Web 模板
│   └── Dockerfile           # 游戏容器配置
├── docker-compose.yml       # Docker 编排配置
├── .gitignore              # Git 忽略配置
└── README.md               # 项目说明
```

## 🔧 本地开发

如需本地开发调试，请安装以下依赖：

```bash
# Ubuntu/Debian
apt-get install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev

# macOS
brew install sdl2 sdl2_image sdl2_ttf sdl2_mixer emscripten
```

## 📝 License

MIT License

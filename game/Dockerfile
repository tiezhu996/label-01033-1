# ===========================================
# Stage 1: 使用 Emscripten 编译 C++ 为 WebAssembly
# ===========================================
FROM emscripten/emsdk:3.1.51 AS builder

WORKDIR /app

# 复制源代码
COPY src/ ./src/
COPY web/ ./web/

# 创建输出目录并编译 C++ 为 WebAssembly
RUN mkdir -p /app/output && \
    em++ \
    -std=c++17 \
    -O2 \
    -s USE_SDL=2 \
    -s ALLOW_MEMORY_GROWTH=1 \
    -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap"]' \
    -s ASYNCIFY \
    -s TOTAL_MEMORY=67108864 \
    --shell-file web/shell.html \
    -o /app/output/game.html \
    src/main.cpp \
    src/Game.cpp \
    src/Player.cpp \
    src/Enemy.cpp \
    src/Bullet.cpp \
    src/PowerUp.cpp \
    src/Renderer.cpp

# ===========================================
# Stage 2: 使用 Nginx 提供 Web 服务 (跨平台支持)
# ===========================================
FROM nginx:alpine

# 复制编译产物到 Nginx 目录
COPY --from=builder /app/output/ /usr/share/nginx/html/
COPY web/index.html /usr/share/nginx/html/
COPY web/style.css /usr/share/nginx/html/

# 配置 Nginx 支持 WebAssembly MIME 类型
RUN echo 'types { application/wasm wasm; }' > /etc/nginx/conf.d/wasm.conf

EXPOSE 80

CMD ["nginx", "-g", "daemon off;"]

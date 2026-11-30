FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

# Установка зависимостей
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    pkg-config \
    lua5.4 \
    liblua5.4-dev \
    libsfml-dev \
    libgl1 \
    libudev1 \
    libx11-6 \
    libxrandr2 \
    libxcursor1 \
    libxi6 \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY . .

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --parallel

CMD ["./build/LuaRPG"]

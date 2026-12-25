# Build stage
FROM debian:trixie-slim AS builder

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates \
    git \
    g++ \
    cmake \
    ninja-build \
    pkg-config \
    libzmq3-dev \
    cppzmq-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src

COPY . .

RUN cmake -S . -B build -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_CLIENT=OFF

RUN cmake --build build --target game_server

# Runtime stage
FROM debian:trixie-slim AS runtime

RUN apt-get update && apt-get install -y --no-install-recommends \
    libzmq5 \
    libstdc++6 \
    && rm -rf /var/lib/apt/lists/*

RUN useradd --system --create-home game

WORKDIR /app

COPY --from=builder /src/build/server/game_server /app/game_server
COPY settings.cfg /app/settings.cfg

RUN mkdir /app/world && chown game:game /app/world

USER game

EXPOSE 5555/tcp

ENTRYPOINT ["/app/game_server"]

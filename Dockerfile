FROM debian:bookworm-slim AS builder

RUN apt-get update \
 && apt-get install -y --no-install-recommends g++ cmake make ca-certificates \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY CMakeLists.txt ./
COPY *.h *.cpp ./
COPY heuristics ./heuristics
COPY strategies ./strategies

RUN cmake -S . -B build \
        -DCMAKE_BUILD_TYPE=Release \
        -DPORTABLE_BUILD=ON \
 && cmake --build build --target AGENT-breakthrough -j


FROM debian:bookworm-slim

RUN apt-get update \
 && apt-get install -y --no-install-recommends libstdc++6 \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY --from=builder /src/build/AGENT-breakthrough /app/agent

CMD ["/app/agent"]

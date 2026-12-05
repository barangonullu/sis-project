# ---------- Stage 1: build ----------
FROM ubuntu:24.04 AS builder

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
       build-essential cmake pkg-config libpqxx-dev libpq-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY CMakeLists.txt .
COPY include/ include/
COPY src/ src/

RUN cmake -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build

# ---------- Stage 2: runtime ----------
FROM ubuntu:24.04

RUN apt-get update \
    && apt-get install -y --no-install-recommends libpqxx-7.8t64 \
    && rm -rf /var/lib/apt/lists/*

RUN useradd --create-home --shell /usr/sbin/nologin sis

COPY --from=builder /src/build/sis /usr/local/bin/sis

USER sis
ENTRYPOINT ["sis"]

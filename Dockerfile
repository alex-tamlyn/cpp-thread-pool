## Build
FROM debian:bookworm-slim AS build

# Install tools
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src

COPY . .

# Configure and compile
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --parallel


## Runtime
FROM debian:bookworm-slim AS runtime

# Install runtime library
RUN apt-get update && apt-get install -y --no-install-recommends \
    libstdc++6 \
    && rm -rf /var/lib/apt/lists/*

COPY --from=build /src/build/cpp-thread-pool /usr/local/bin/cpp-thread-pool

# Non-root user
USER 65534:65534

ENTRYPOINT ["/usr/local/bin/cpp-thread-pool"]
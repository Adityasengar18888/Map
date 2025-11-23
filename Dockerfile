# ===============================
# Stage 1: Build Drogon Framework
# ===============================
FROM ubuntu:22.04 AS builder

# Set noninteractive mode to avoid prompts
ENV DEBIAN_FRONTEND=noninteractive

# Install dependencies
RUN apt-get update && apt-get install -y \
    git cmake build-essential \
    libssl-dev zlib1g-dev \
    uuid-dev libjsoncpp-dev \
    libboost-all-dev \
    libsqlite3-dev \
    && rm -rf /var/lib/apt/lists/*

# Clone Drogon
WORKDIR /opt
RUN git clone --depth 1 https://github.com/drogonframework/drogon.git

# Build Drogon (disable documentation to avoid Doxygen issue)
WORKDIR /opt/drogon
RUN mkdir build && cd build && cmake .. -DBUILD_DOC=OFF && make -j$(nproc) && make install

# ===============================
# Stage 2: Build your C++ web app
# ===============================
FROM ubuntu:22.04

# Install runtime dependencies
RUN apt-get update && apt-get install -y \
    libssl-dev zlib1g-dev libsqlite3-dev uuid-dev libjsoncpp-dev \
    && rm -rf /var/lib/apt/lists/*

# Copy Drogon from builder
COPY --from=builder /usr/local /usr/local

# Copy your app source
WORKDIR /app
COPY . /app

# Build your Drogon app
RUN mkdir build && cd build && cmake .. && make -j$(nproc)

# Expose Drogon’s default port
EXPOSE 8080

# Run your Drogon executable
CMD ["./build/test_main"]

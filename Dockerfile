# Dockerfile - Pakai Docker Hub official (stabil & cepat)
FROM drogonframework/drogon:latest

# Install PostgreSQL client (libpqxx) yang belum ada
RUN apt-get update && apt-get install -y \
    libpq-dev \
    libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

# Copy source code
WORKDIR /app
COPY . .

# Build project
RUN mkdir -p build && cd build && \
    cmake .. -DCMAKE_BUILD_TYPE=Release && \
    make -j$(nproc)

EXPOSE 8080

CMD ["./build/mydrogonapi"]
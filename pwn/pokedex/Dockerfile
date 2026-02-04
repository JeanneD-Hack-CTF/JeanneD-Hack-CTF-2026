# Stage 1: Build stage - build nsjail and challenge program from source
FROM ubuntu:18.04 AS builder

# Install all build dependencies
RUN apt-get update && apt-get install -y --no-install-recommends \
    autoconf bison flex gcc g++ libprotobuf-dev libnl-route-3-dev libtool make pkg-config \
    ca-certificates protobuf-compiler perl git && rm -rf /var/lib/apt/lists/*

# Build nsjail (with C++17)
RUN git clone -b 3.4 https://github.com/google/nsjail /nsjail
WORKDIR /nsjail
RUN make

# Build challenge program
WORKDIR /app
COPY Makefile pokedex.c flag.txt ./
RUN make

# Stage 2: Runtime stage - minimal image with only needed binaries and files
FROM ubuntu:18.04

# Install only runtime dependencies needed by nsjail and challenge binary
RUN apt-get update && apt-get install -y --no-install-recommends \
    libprotobuf-dev libnl-route-3-dev && rm -rf /var/lib/apt/lists/*

# Copy binaries and necessary files from builder stage
COPY --from=builder /nsjail/nsjail /bin/nsjail
COPY --from=builder /app/pokedex /app/pokedex
COPY --from=builder /app/flag.txt /app/flag.txt

# Create and use a non-root user
RUN useradd -m challengeuser && chown -R challengeuser:challengeuser /app
WORKDIR /app
USER challengeuser

# Expose port for nsjail
EXPOSE 9000

# Run nsjail to sandbox the challenge program
CMD nsjail \
  -Ml --port 9000 \
  --user nobody \
  --group nogroup \
  -R /dev/urandom \
  -R /app/flag.txt \
  -R /app/pokedex \
  -R /bin/sh \
  -R /bin/cat \
  -R /bin/ls \
  -R /bin/pwd \
  -R /lib -R /lib64 -R /usr/lib -R /usr/local/lib \
  --chroot /app \
  -- /app/pokedex \

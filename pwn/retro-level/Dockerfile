# Stage 1: Build stage - build nsjail and challenge program from source
FROM ubuntu:22.04 AS builder

# Install all build dependencies
RUN apt-get update && apt-get install -y --no-install-recommends \
    autoconf bison flex gcc g++ libprotobuf-dev libnl-route-3-dev libtool make pkg-config \
    ca-certificates protobuf-compiler perl git && rm -rf /var/lib/apt/lists/*

# Build nsjail
RUN git clone https://github.com/google/nsjail /nsjail
WORKDIR /nsjail
RUN make

# Build challenge program
WORKDIR /app
COPY Makefile retro_level.c flag.txt ./
RUN make

# Stage 2: Runtime stage - minimal image with only needed binaries and files
FROM ubuntu:22.04

# Install only runtime dependencies needed by nsjail and challenge binary
RUN apt-get update && apt-get install -y --no-install-recommends \
    libprotobuf-dev libnl-route-3-dev && rm -rf /var/lib/apt/lists/*

# Copy binaries and necessary files from builder stage
COPY --from=builder /nsjail/nsjail /bin/nsjail
COPY --from=builder /app/retro_level /app/retro_level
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
  -R /app/retro_level \
  -R /lib -R /lib64 -R /usr/lib -R /usr/local/lib \
  --chroot /app \
  -- /app/retro_level \

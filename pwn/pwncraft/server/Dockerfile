# Stage 1: Build stage - build challenge program from source
FROM ubuntu:22.04 AS builder

# Install all build dependencies
RUN apt-get update && apt-get install -y --no-install-recommends \
    autoconf bison flex gcc g++ make pkg-config \
    ca-certificates && rm -rf /var/lib/apt/lists/*

# Build challenge program
WORKDIR /app
COPY Makefile client.c client.h frame.c frame.h main.c sha1.c sha1.h ws.c ws.h debug_map ./
RUN make

# Stage 2: Runtime stage - minimal image with only needed binaries and files
FROM ubuntu:22.04

RUN rm -rf /var/lib/apt/lists/*

# Copy binaries and necessary files from builder stage
COPY --from=builder /app/pwncraft_server /app/pwncraft_server
COPY --from=builder /app/debug_map /app/debug_map

# Create and use a non-root user
RUN useradd -m challengeuser && chown -R challengeuser:challengeuser /app
WORKDIR /app
USER challengeuser

# Expose port
EXPOSE 8080 

CMD /app/pwncraft_server 

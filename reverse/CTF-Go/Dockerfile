# Use Python 3.11 slim image as base
FROM python:3.11-slim

# Set working directory
WORKDIR /app

# Install system dependencies for building C library
RUN apt-get update && apt-get install -y \
    gcc \
    make \
    && rm -rf /var/lib/apt/lists/*

# Copy source files
COPY requirements.txt .
COPY passcode.c .
COPY Makefile .
COPY server.py .
COPY templates/ ./templates/
COPY index.html .

# Build the C library
RUN make clean && make

# Install Python dependencies
RUN pip install --no-cache-dir -r requirements.txt

# Create non-root user for security
RUN useradd -m -u 1000 bombuser && chown -R bombuser:bombuser /app
USER bombuser

# Expose port
EXPOSE 7000

# Set environment variables
ENV FLASK_APP=server.py
ENV FLASK_ENV=production
ENV PYTHONUNBUFFERED=1

# Health check
HEALTHCHECK --interval=30s --timeout=10s --start-period=5s --retries=3 \
    CMD curl -f http://localhost:7000/ || exit 1

# Run the application
CMD ["python", "server.py"] 

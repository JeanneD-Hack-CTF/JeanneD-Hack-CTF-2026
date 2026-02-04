FROM python:3.13-slim

# Create a non-root user for security
RUN useradd -m ctf

WORKDIR /app

# Copy code into container
COPY src/secret.py .
COPY src/server.py .
COPY src/requirements.txt .

# Install dependencies
RUN pip install -r requirements.txt

# Switch to unprivileged user
USER ctf

# Expose the server port (adjust if needed)
EXPOSE 5000

# Run the server
CMD ["python", "server.py"]


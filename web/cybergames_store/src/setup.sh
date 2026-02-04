#!/bin/bash

# Function to display help message
display_help() {
    echo "Usage: deploy.sh [OPTIONS]"
    echo "Options:"
    echo "  -r, --rebuild     Rebuild the Docker image"
    echo "  -h, --help        Display this help message"
    echo "  -d, --down        Tear down the deployment"
    echo "  -s, --shell       Start a shell in the Docker container"
}

# Function to rebuild the Docker image
rebuild_image() {
    docker build --no-cache -t jwt_mania_2 .
}

# Function to tear down the deployment
tear_down() {
    docker stop jwt_mania_2
    docker rm jwt_mania_2
}

# Parse command line options
while [[ $# -gt 0 ]]; do
    case $1 in
        -r|--rebuild)
            tear_down
            rebuild_image
            shift
            ;;
        -h|--help)
            display_help
            exit 0
            ;;
        -d|--down)
            tear_down
            exit 0
            ;;
        -s|--shell)
            docker exec -it jwt_mania_2 /bin/bash
            exit 0
            ;;
        *)
            echo "Invalid option: $1"
            display_help
            exit 1
            ;;
    esac
done

# Default behavior: build and run the Docker container
rebuild_image
docker run -d -p 8085:80 --name jwt_mania_2 jwt_mania_2
# Execute the start.sh script in the container
docker exec jwt_mania_2 /bin/bash /usr/local/bin/start.sh

# chown for the script
# chmod +x setup.sh
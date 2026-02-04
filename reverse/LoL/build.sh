#!/bin/bash

SCRIPT_DIR=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" &>/dev/null && pwd)

docker build --network=host -t docker_compiler $SCRIPT_DIR
docker run -it -v "$SCRIPT_DIR":/home docker_compiler:latest make -C /home

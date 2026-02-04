#!/bin/bash

set -e

SCRIPT_DIR=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" &>/dev/null && pwd)

docker build --network=host -t docker_compiler $SCRIPT_DIR
# First build dependencies without -B option has it cause ncruses to fail building
docker run --network=host -it --rm -v $SCRIPT_DIR:/pwd docker_compiler sh -c 'cd pwd/src && make build-dependencies && make -B release'

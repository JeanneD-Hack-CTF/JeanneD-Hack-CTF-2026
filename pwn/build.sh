#!/bin/bash

SCRIPT_DIR=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" &>/dev/null && pwd)

$SCRIPT_DIR/intro/build.sh
$SCRIPT_DIR/retro-level/build.sh
$SCRIPT_DIR/draconophobia/build.sh
$SCRIPT_DIR/magic_maze/build.sh
$SCRIPT_DIR/pwncraft/build.sh
$SCRIPT_DIR/pokedex/build.sh

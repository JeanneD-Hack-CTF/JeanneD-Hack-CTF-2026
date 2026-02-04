#!/bin/bash

mkdir logs
python3 public.pacman.py &> logs/public.pacman.log &
python3 secret.pacman.py &> logs/secret.pacman.log &
# python3 server.py &> logs/server.log
gunicorn server:app -w 4 -b 0.0.0.0:5000 --log-file logs/server.log


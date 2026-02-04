#!/bin/bash

mkdir logs
python3 public.pacman.py &
python3 secret.pacman.py &
# python3 server.py
gunicorn server:app -w 4 -b 0.0.0.0:5000

#!/usr/bin/env bash

FLAGS="-lm -lxcb -lX11 -lXrandr"

cd burning_ship
gcc $FLAGS main.c ../screen_utils.c -o bship
mv bship ..

cd ../mandelbrot
gcc $FLAGS main.c ../screen_utils.c -o mbrot
mv mbrot ..

cd ..
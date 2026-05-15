#!/usr/bin/env bash

FLAGS="-lm -lxcb -lX11"

cd burning_ship
gcc $FLAGS main.c -o bship
mv bship ..

cd ../mandelbrot
gcc $FLAGS main.c -o mbrot
mv mbrot ..

cd ..
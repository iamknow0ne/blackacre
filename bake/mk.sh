#!/bin/bash
# usage: mk.sh hero [anim filter]
mkdir -p out obj; [ obj/png.o -nt png.cpp ] || g++ -O2 -c png.cpp -o obj/png.o
g++ -O3 -march=native -ffast-math -std=c++17 $1.cpp obj/png.o -o obj/$1 -lz -lpthread && ./obj/$1 out $2

#!/bin/bash
# usage: mkc.sh file [char] [anim]
mkdir -p outc obj; [ -f obj/png.o ] || g++ -O2 -c png.cpp -o obj/png.o
g++ -O2 -march=native -ffast-math -std=c++17 $1.cpp obj/png.o -o obj/$1 -lz -lpthread 2>&1 | grep -E 'error' | head; ./obj/$1 outc ${2:-all} $3

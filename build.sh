#!/bin/bash

CXX=g++
CXXFLAGS="-Wall -Wextra -lSDL2 -lSDL2_image"
SOURCE="src/animation.cpp src/main.cpp src/player.cpp src/renderer.cpp src/window.cpp"
OUTPUT="game"
echo "Compiling..."
$CXX $CXXFLAGS $SOURCE -o $OUTPUT
if [ $? -eq 0 ]; then
  echo "Compilation successful. Running $OUTPUT..."
  ./"$OUTPUT"
else
  echo "Compilation failed."
  exit 1
fi

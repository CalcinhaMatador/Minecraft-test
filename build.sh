#!/bin/bash

# Create build directory
mkdir -p build
cd build

# Configure with CMake
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build the main project
make -j$(nproc)

# Build mods
cd ../mods
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Copy mods to main build directory
cp *.so ../../build/mods/

cd ../../build

echo "Build complete! Run './MinecraftClone' to start the game."
#pragma once

#include "Block.h"
#include <glm/glm.hpp>

class Chunk;

class WorldGenerator {
public:
    WorldGenerator();
    ~WorldGenerator();
    
    void generateChunk(Chunk* chunk);
    
    // Noise generation
    float getHeightAt(int x, int z);
    float getCaveNoise(int x, int y, int z);
    float getOreNoise(int x, int y, int z);
    
    // Biome generation
    int getBiomeAt(int x, int z);
    
    // Structure generation
    void generateTrees(Chunk* chunk);
    void generateOres(Chunk* chunk);
    void generateCaves(Chunk* chunk);
    
private:
    unsigned int seed;
    
    // Noise parameters
    float heightScale;
    float heightOffset;
    int octaves;
    float persistence;
    float lacunarity;
    
    // Generation helpers
    BlockType getBlockForHeight(int height, int surfaceHeight, int biome);
    bool shouldGenerateTree(int x, int z, int height);
    void generateTree(Chunk* chunk, int x, int y, int z);
    
    // Noise functions
    float noise(float x, float y, float z);
    float fractalNoise(float x, float y, float z, int octaves, float persistence, float lacunarity);
};
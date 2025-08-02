#include "WorldGenerator.h"
#include "Chunk.h"
#include <cmath>
#include <random>

WorldGenerator::WorldGenerator() 
    : seed(12345), heightScale(32.0f), heightOffset(32.0f), 
      octaves(4), persistence(0.5f), lacunarity(2.0f) {
}

WorldGenerator::~WorldGenerator() = default;

void WorldGenerator::generateChunk(Chunk* chunk) {
    if (!chunk) return;
    
    // This is handled in Chunk::generate() for now
    // In a full implementation, this would be the main generation logic
}

float WorldGenerator::getHeightAt(int x, int z) {
    // Simple height generation using sine waves
    return heightOffset + heightScale * sin(x * 0.1f) * cos(z * 0.1f);
}

float WorldGenerator::getCaveNoise(int x, int y, int z) {
    // Simple cave noise - return 0 for solid, 1 for air
    return 0.0f; // No caves for now
}

float WorldGenerator::getOreNoise(int x, int y, int z) {
    // Simple ore generation
    return 0.0f; // No ores for now
}

int WorldGenerator::getBiomeAt(int x, int z) {
    // Simple biome - just return plains for now
    return 0;
}

void WorldGenerator::generateTrees(Chunk* chunk) {
    // Tree generation would go here
}

void WorldGenerator::generateOres(Chunk* chunk) {
    // Ore generation would go here
}

void WorldGenerator::generateCaves(Chunk* chunk) {
    // Cave generation would go here
}

BlockType WorldGenerator::getBlockForHeight(int height, int surfaceHeight, int biome) {
    if (height == 0) {
        return BlockType::BEDROCK;
    } else if (height <= surfaceHeight - 4) {
        return BlockType::STONE;
    } else if (height <= surfaceHeight - 1) {
        return BlockType::DIRT;
    } else if (height == surfaceHeight) {
        return BlockType::GRASS;
    } else {
        return BlockType::AIR;
    }
}

bool WorldGenerator::shouldGenerateTree(int x, int z, int height) {
    return false; // No trees for now
}

void WorldGenerator::generateTree(Chunk* chunk, int x, int y, int z) {
    // Tree generation implementation
}

float WorldGenerator::noise(float x, float y, float z) {
    // Simple noise function
    return sin(x * 0.1f) * cos(y * 0.1f) * sin(z * 0.1f);
}

float WorldGenerator::fractalNoise(float x, float y, float z, int octaves, float persistence, float lacunarity) {
    float total = 0.0f;
    float frequency = 1.0f;
    float amplitude = 1.0f;
    float maxValue = 0.0f;
    
    for (int i = 0; i < octaves; i++) {
        total += noise(x * frequency, y * frequency, z * frequency) * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= lacunarity;
    }
    
    return total / maxValue;
}
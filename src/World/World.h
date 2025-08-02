#pragma once

#include "Chunk.h"
#include "WorldGenerator.h"
#include "Block.h"
#include <unordered_map>
#include <memory>
#include <vector>

class Renderer;

struct ChunkCoord {
    int x, z;
    
    bool operator==(const ChunkCoord& other) const {
        return x == other.x && z == other.z;
    }
};

struct ChunkCoordHash {
    std::size_t operator()(const ChunkCoord& coord) const {
        return std::hash<int>()(coord.x) ^ (std::hash<int>()(coord.z) << 1);
    }
};

class World {
public:
    World();
    ~World();
    
    void initialize();
    void update(float deltaTime);
    void render(Renderer* renderer);
    
    // Block operations
    void setBlock(int x, int y, int z, BlockType blockType);
    BlockType getBlock(int x, int y, int z);
    
    // Chunk management
    void loadChunk(int chunkX, int chunkZ);
    void unloadChunk(int chunkX, int chunkZ);
    Chunk* getChunk(int chunkX, int chunkZ);
    
    // World generation
    void generateAroundPlayer(const glm::vec3& playerPosition);
    
    // Constants
    static const int CHUNK_SIZE = 16;
    static const int WORLD_HEIGHT = 256;
    static const int RENDER_DISTANCE = 8;
    
private:
    std::unordered_map<ChunkCoord, std::unique_ptr<Chunk>, ChunkCoordHash> chunks;
    std::unique_ptr<WorldGenerator> worldGenerator;
    
    // Utility functions
    ChunkCoord worldToChunkCoord(int worldX, int worldZ);
    glm::ivec3 worldToLocalCoord(int worldX, int worldY, int worldZ);
};
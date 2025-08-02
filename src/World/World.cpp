#include "World.h"
#include "../Renderer/Renderer.h"
#include <iostream>

World::World() {
    worldGenerator = std::make_unique<WorldGenerator>();
}

World::~World() = default;

void World::initialize() {
    std::cout << "World initialized" << std::endl;
    
    // Generate initial chunks around spawn
    for (int x = -2; x <= 2; x++) {
        for (int z = -2; z <= 2; z++) {
            loadChunk(x, z);
        }
    }
}

void World::update(float deltaTime) {
    // Update chunks, handle loading/unloading, etc.
    // For now, just keep it simple
}

void World::render(Renderer* renderer) {
    if (!renderer) return;
    
    // Render all loaded chunks
    for (auto& pair : chunks) {
        if (pair.second) {
            pair.second->render(renderer);
        }
    }
}

void World::setBlock(int x, int y, int z, BlockType blockType) {
    ChunkCoord chunkCoord = worldToChunkCoord(x, z);
    Chunk* chunk = getChunk(chunkCoord.x, chunkCoord.z);
    
    if (chunk) {
        glm::ivec3 localCoord = worldToLocalCoord(x, y, z);
        chunk->setBlock(localCoord.x, localCoord.y, localCoord.z, blockType);
    }
}

BlockType World::getBlock(int x, int y, int z) {
    if (y < 0 || y >= WORLD_HEIGHT) {
        return BlockType::AIR;
    }
    
    ChunkCoord chunkCoord = worldToChunkCoord(x, z);
    Chunk* chunk = getChunk(chunkCoord.x, chunkCoord.z);
    
    if (chunk) {
        glm::ivec3 localCoord = worldToLocalCoord(x, y, z);
        return chunk->getBlock(localCoord.x, localCoord.y, localCoord.z);
    }
    
    return BlockType::AIR;
}

void World::loadChunk(int chunkX, int chunkZ) {
    ChunkCoord coord = {chunkX, chunkZ};
    
    if (chunks.find(coord) != chunks.end()) {
        return; // Already loaded
    }
    
    auto chunk = std::make_unique<Chunk>(chunkX, chunkZ);
    chunk->generate();
    chunk->buildMesh();
    
    chunks[coord] = std::move(chunk);
    
    std::cout << "Loaded chunk (" << chunkX << ", " << chunkZ << ")" << std::endl;
}

void World::unloadChunk(int chunkX, int chunkZ) {
    ChunkCoord coord = {chunkX, chunkZ};
    auto it = chunks.find(coord);
    
    if (it != chunks.end()) {
        chunks.erase(it);
        std::cout << "Unloaded chunk (" << chunkX << ", " << chunkZ << ")" << std::endl;
    }
}

Chunk* World::getChunk(int chunkX, int chunkZ) {
    ChunkCoord coord = {chunkX, chunkZ};
    auto it = chunks.find(coord);
    
    if (it != chunks.end()) {
        return it->second.get();
    }
    
    return nullptr;
}

void World::generateAroundPlayer(const glm::vec3& playerPosition) {
    int playerChunkX = (int)floor(playerPosition.x / CHUNK_SIZE);
    int playerChunkZ = (int)floor(playerPosition.z / CHUNK_SIZE);
    
    // Load chunks in render distance
    for (int x = playerChunkX - RENDER_DISTANCE; x <= playerChunkX + RENDER_DISTANCE; x++) {
        for (int z = playerChunkZ - RENDER_DISTANCE; z <= playerChunkZ + RENDER_DISTANCE; z++) {
            if (!getChunk(x, z)) {
                loadChunk(x, z);
            }
        }
    }
    
    // TODO: Unload distant chunks to save memory
}

ChunkCoord World::worldToChunkCoord(int worldX, int worldZ) {
    return {
        (int)floor((float)worldX / CHUNK_SIZE),
        (int)floor((float)worldZ / CHUNK_SIZE)
    };
}

glm::ivec3 World::worldToLocalCoord(int worldX, int worldY, int worldZ) {
    int localX = worldX % CHUNK_SIZE;
    int localZ = worldZ % CHUNK_SIZE;
    
    if (localX < 0) localX += CHUNK_SIZE;
    if (localZ < 0) localZ += CHUNK_SIZE;
    
    return {localX, worldY, localZ};
}
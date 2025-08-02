#pragma once

#include "Block.h"
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>
#include <memory>

class Renderer;

class Chunk {
public:
    Chunk(int chunkX, int chunkZ);
    ~Chunk();
    
    void generate();
    void buildMesh();
    void render(Renderer* renderer);
    
    // Block operations
    void setBlock(int x, int y, int z, BlockType type);
    BlockType getBlock(int x, int y, int z);
    
    // Chunk properties
    int getChunkX() const { return chunkX; }
    int getChunkZ() const { return chunkZ; }
    bool isDirty() const { return dirty; }
    bool isGenerated() const { return generated; }
    
    void markDirty() { dirty = true; }
    
    // Constants
    static const int CHUNK_SIZE = 16;
    static const int CHUNK_HEIGHT = 256;
    
private:
    int chunkX, chunkZ;
    BlockType blocks[CHUNK_SIZE][CHUNK_HEIGHT][CHUNK_SIZE];
    
    // Rendering data
    GLuint VAO, VBO, EBO;
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    int indexCount;
    
    bool dirty;
    bool generated;
    bool meshBuilt;
    
    // Mesh building helpers
    void addFace(const glm::vec3& pos, int face, BlockType blockType);
    bool shouldRenderFace(int x, int y, int z, int face);
    glm::vec3 getFaceNormal(int face);
    std::vector<glm::vec3> getFaceVertices(const glm::vec3& pos, int face);
    
    // Face indices: 0=front, 1=back, 2=left, 3=right, 4=top, 5=bottom
};
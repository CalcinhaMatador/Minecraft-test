#include "Chunk.h"
#include "../Renderer/Renderer.h"
#include <iostream>
#include <cmath>

Chunk::Chunk(int chunkX, int chunkZ) 
    : chunkX(chunkX), chunkZ(chunkZ), VAO(0), VBO(0), EBO(0), 
      indexCount(0), dirty(true), generated(false), meshBuilt(false) {
    
    // Initialize all blocks to air
    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int y = 0; y < CHUNK_HEIGHT; y++) {
            for (int z = 0; z < CHUNK_SIZE; z++) {
                blocks[x][y][z] = BlockType::AIR;
            }
        }
    }
}

Chunk::~Chunk() {
    if (VAO) glDeleteVertexArrays(1, &VAO);
    if (VBO) glDeleteBuffers(1, &VBO);
    if (EBO) glDeleteBuffers(1, &EBO);
}

void Chunk::generate() {
    // Simple terrain generation
    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int z = 0; z < CHUNK_SIZE; z++) {
            int worldX = chunkX * CHUNK_SIZE + x;
            int worldZ = chunkZ * CHUNK_SIZE + z;
            
            // Simple height map using sine waves
            float height = 32.0f + 16.0f * sin(worldX * 0.1f) * cos(worldZ * 0.1f);
            int terrainHeight = (int)height;
            
            // Generate terrain layers
            for (int y = 0; y < CHUNK_HEIGHT && y <= terrainHeight + 5; y++) {
                if (y == 0) {
                    blocks[x][y][z] = BlockType::BEDROCK;
                } else if (y <= terrainHeight - 4) {
                    blocks[x][y][z] = BlockType::STONE;
                } else if (y <= terrainHeight - 1) {
                    blocks[x][y][z] = BlockType::DIRT;
                } else if (y == terrainHeight) {
                    blocks[x][y][z] = BlockType::GRASS;
                } else {
                    blocks[x][y][z] = BlockType::AIR;
                }
            }
        }
    }
    
    generated = true;
    dirty = true;
}

void Chunk::buildMesh() {
    if (!generated) return;
    
    vertices.clear();
    indices.clear();
    
    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int y = 0; y < CHUNK_HEIGHT; y++) {
            for (int z = 0; z < CHUNK_SIZE; z++) {
                BlockType blockType = blocks[x][y][z];
                if (blockType == BlockType::AIR) continue;
                
                glm::vec3 blockPos(x, y, z);
                
                // Check each face and add if it should be rendered
                for (int face = 0; face < 6; face++) {
                    if (shouldRenderFace(x, y, z, face)) {
                        addFace(blockPos, face, blockType);
                    }
                }
            }
        }
    }
    
    // Upload mesh to GPU
    if (!vertices.empty()) {
        if (VAO == 0) {
            glGenVertexArrays(1, &VAO);
            glGenBuffers(1, &VBO);
            glGenBuffers(1, &EBO);
        }
        
        glBindVertexArray(VAO);
        
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
        
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
        
        // Position attribute
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        
        // Normal attribute
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        
        // Texture coordinate attribute
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);
        
        glBindVertexArray(0);
        
        indexCount = indices.size();
    }
    
    meshBuilt = true;
    dirty = false;
}

void Chunk::render(Renderer* renderer) {
    if (!meshBuilt || indexCount == 0) return;
    
    // Set chunk position
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(chunkX * CHUNK_SIZE, 0, chunkZ * CHUNK_SIZE));
    
    // Set block color based on type (placeholder)
    glm::vec3 color(0.5f, 0.8f, 0.3f); // Grass green
    
    if (renderer->getCamera()) {
        auto shader = renderer->getCamera(); // This is a hack, we need to fix the renderer API
        // For now, we'll render directly with OpenGL
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }
}

void Chunk::setBlock(int x, int y, int z, BlockType type) {
    if (x >= 0 && x < CHUNK_SIZE && y >= 0 && y < CHUNK_HEIGHT && z >= 0 && z < CHUNK_SIZE) {
        blocks[x][y][z] = type;
        dirty = true;
    }
}

BlockType Chunk::getBlock(int x, int y, int z) {
    if (x >= 0 && x < CHUNK_SIZE && y >= 0 && y < CHUNK_HEIGHT && z >= 0 && z < CHUNK_SIZE) {
        return blocks[x][y][z];
    }
    return BlockType::AIR;
}

bool Chunk::shouldRenderFace(int x, int y, int z, int face) {
    // Face directions: 0=front, 1=back, 2=left, 3=right, 4=top, 5=bottom
    int nx = x, ny = y, nz = z;
    
    switch (face) {
        case 0: nz++; break; // front
        case 1: nz--; break; // back
        case 2: nx--; break; // left
        case 3: nx++; break; // right
        case 4: ny++; break; // top
        case 5: ny--; break; // bottom
    }
    
    // Check if neighbor is air or outside chunk bounds
    if (nx < 0 || nx >= CHUNK_SIZE || ny < 0 || ny >= CHUNK_HEIGHT || nz < 0 || nz >= CHUNK_SIZE) {
        return true; // Render face at chunk boundary
    }
    
    return blocks[nx][ny][nz] == BlockType::AIR;
}

void Chunk::addFace(const glm::vec3& pos, int face, BlockType blockType) {
    glm::vec3 normal = getFaceNormal(face);
    std::vector<glm::vec3> faceVertices = getFaceVertices(pos, face);
    
    // Add vertices (position, normal, texcoord)
    unsigned int startIndex = vertices.size() / 8;
    
    for (int i = 0; i < 4; i++) {
        // Position
        vertices.push_back(faceVertices[i].x);
        vertices.push_back(faceVertices[i].y);
        vertices.push_back(faceVertices[i].z);
        
        // Normal
        vertices.push_back(normal.x);
        vertices.push_back(normal.y);
        vertices.push_back(normal.z);
        
        // Texture coordinates (simple UV mapping)
        vertices.push_back((i == 1 || i == 2) ? 1.0f : 0.0f);
        vertices.push_back((i == 2 || i == 3) ? 1.0f : 0.0f);
    }
    
    // Add indices for two triangles
    indices.push_back(startIndex + 0);
    indices.push_back(startIndex + 1);
    indices.push_back(startIndex + 2);
    
    indices.push_back(startIndex + 2);
    indices.push_back(startIndex + 3);
    indices.push_back(startIndex + 0);
}

glm::vec3 Chunk::getFaceNormal(int face) {
    switch (face) {
        case 0: return glm::vec3(0, 0, 1);   // front
        case 1: return glm::vec3(0, 0, -1);  // back
        case 2: return glm::vec3(-1, 0, 0);  // left
        case 3: return glm::vec3(1, 0, 0);   // right
        case 4: return glm::vec3(0, 1, 0);   // top
        case 5: return glm::vec3(0, -1, 0);  // bottom
        default: return glm::vec3(0, 1, 0);
    }
}

std::vector<glm::vec3> Chunk::getFaceVertices(const glm::vec3& pos, int face) {
    std::vector<glm::vec3> vertices(4);
    
    switch (face) {
        case 0: // front (+Z)
            vertices[0] = pos + glm::vec3(0, 0, 1);
            vertices[1] = pos + glm::vec3(1, 0, 1);
            vertices[2] = pos + glm::vec3(1, 1, 1);
            vertices[3] = pos + glm::vec3(0, 1, 1);
            break;
        case 1: // back (-Z)
            vertices[0] = pos + glm::vec3(1, 0, 0);
            vertices[1] = pos + glm::vec3(0, 0, 0);
            vertices[2] = pos + glm::vec3(0, 1, 0);
            vertices[3] = pos + glm::vec3(1, 1, 0);
            break;
        case 2: // left (-X)
            vertices[0] = pos + glm::vec3(0, 0, 0);
            vertices[1] = pos + glm::vec3(0, 0, 1);
            vertices[2] = pos + glm::vec3(0, 1, 1);
            vertices[3] = pos + glm::vec3(0, 1, 0);
            break;
        case 3: // right (+X)
            vertices[0] = pos + glm::vec3(1, 0, 1);
            vertices[1] = pos + glm::vec3(1, 0, 0);
            vertices[2] = pos + glm::vec3(1, 1, 0);
            vertices[3] = pos + glm::vec3(1, 1, 1);
            break;
        case 4: // top (+Y)
            vertices[0] = pos + glm::vec3(0, 1, 0);
            vertices[1] = pos + glm::vec3(0, 1, 1);
            vertices[2] = pos + glm::vec3(1, 1, 1);
            vertices[3] = pos + glm::vec3(1, 1, 0);
            break;
        case 5: // bottom (-Y)
            vertices[0] = pos + glm::vec3(0, 0, 1);
            vertices[1] = pos + glm::vec3(0, 0, 0);
            vertices[2] = pos + glm::vec3(1, 0, 0);
            vertices[3] = pos + glm::vec3(1, 0, 1);
            break;
    }
    
    return vertices;
}
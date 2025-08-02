#pragma once

#include <string>
#include <vector>
#include <glm/glm.hpp>

enum class BlockType : int {
    AIR = 0,
    GRASS = 1,
    DIRT = 2,
    STONE = 3,
    WOOD = 4,
    LEAVES = 5,
    SAND = 6,
    WATER = 7,
    COBBLESTONE = 8,
    BEDROCK = 9,
    COAL_ORE = 10,
    IRON_ORE = 11,
    GOLD_ORE = 12,
    DIAMOND_ORE = 13,
    CUSTOM = 1000 // Starting ID for mod blocks
};

struct BlockData {
    std::string name;
    std::string texturePath;
    bool solid;
    bool transparent;
    float hardness;
    bool emitsLight;
    int lightLevel;
    
    BlockData(const std::string& n = "Unknown", 
              const std::string& tex = "default.png",
              bool s = true, 
              bool trans = false, 
              float h = 1.0f,
              bool light = false,
              int level = 0)
        : name(n), texturePath(tex), solid(s), transparent(trans), 
          hardness(h), emitsLight(light), lightLevel(level) {}
};

class BlockRegistry {
public:
    static BlockRegistry& getInstance();
    
    void registerBlock(BlockType type, const BlockData& data);
    BlockData getBlockData(BlockType type);
    
    // Default blocks initialization
    void initializeDefaultBlocks();
    
    // Texture coordinates for block faces
    glm::vec2 getTextureCoords(BlockType type, int face);
    
private:
    std::vector<BlockData> blocks;
    
    BlockRegistry() { initializeDefaultBlocks(); }
};

// Utility functions
inline bool isBlockSolid(BlockType type) {
    return BlockRegistry::getInstance().getBlockData(type).solid;
}

inline bool isBlockTransparent(BlockType type) {
    return BlockRegistry::getInstance().getBlockData(type).transparent;
}

inline bool isBlockAir(BlockType type) {
    return type == BlockType::AIR;
}
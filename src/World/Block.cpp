#include "Block.h"
#include <iostream>

BlockRegistry& BlockRegistry::getInstance() {
    static BlockRegistry instance;
    return instance;
}

void BlockRegistry::registerBlock(BlockType type, const BlockData& data) {
    int id = static_cast<int>(type);
    if (id >= blocks.size()) {
        blocks.resize(id + 1);
    }
    blocks[id] = data;
}

BlockData BlockRegistry::getBlockData(BlockType type) {
    int id = static_cast<int>(type);
    if (id >= 0 && id < blocks.size()) {
        return blocks[id];
    }
    return BlockData(); // Return default
}

void BlockRegistry::initializeDefaultBlocks() {
    registerBlock(BlockType::AIR, BlockData("Air", "air.png", false, true, 0.0f));
    registerBlock(BlockType::GRASS, BlockData("Grass", "grass.png", true, false, 0.6f));
    registerBlock(BlockType::DIRT, BlockData("Dirt", "dirt.png", true, false, 0.5f));
    registerBlock(BlockType::STONE, BlockData("Stone", "stone.png", true, false, 1.5f));
    registerBlock(BlockType::WOOD, BlockData("Wood", "wood.png", true, false, 2.0f));
    registerBlock(BlockType::LEAVES, BlockData("Leaves", "leaves.png", true, false, 0.2f));
    registerBlock(BlockType::SAND, BlockData("Sand", "sand.png", true, false, 0.5f));
    registerBlock(BlockType::WATER, BlockData("Water", "water.png", false, true, 0.0f));
    registerBlock(BlockType::COBBLESTONE, BlockData("Cobblestone", "cobblestone.png", true, false, 2.0f));
    registerBlock(BlockType::BEDROCK, BlockData("Bedrock", "bedrock.png", true, false, -1.0f));
    registerBlock(BlockType::COAL_ORE, BlockData("Coal Ore", "coal_ore.png", true, false, 3.0f));
    registerBlock(BlockType::IRON_ORE, BlockData("Iron Ore", "iron_ore.png", true, false, 3.0f));
    registerBlock(BlockType::GOLD_ORE, BlockData("Gold Ore", "gold_ore.png", true, false, 3.0f));
    registerBlock(BlockType::DIAMOND_ORE, BlockData("Diamond Ore", "diamond_ore.png", true, false, 3.0f));
}

glm::vec2 BlockRegistry::getTextureCoords(BlockType type, int face) {
    // Simple texture coordinate mapping - in a real implementation this would be more sophisticated
    return glm::vec2(0.0f, 0.0f);
}
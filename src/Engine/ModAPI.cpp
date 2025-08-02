#include "ModAPI.h"
#include "Game.h"
#include "ModManager.h"
#include "../World/World.h"
#include "../Player/Player.h"
#include "../Renderer/Renderer.h"
#include <iostream>
#include <GLFW/glfw3.h>

ModAPI::ModAPI() : game(nullptr), nextBlockId(1000), nextItemId(1000) {
}

void ModAPI::setBlock(int x, int y, int z, int blockType) {
    if (game && game->getWorld()) {
        game->getWorld()->setBlock(x, y, z, static_cast<BlockType>(blockType));
    }
}

int ModAPI::getBlock(int x, int y, int z) {
    if (game && game->getWorld()) {
        return static_cast<int>(game->getWorld()->getBlock(x, y, z));
    }
    return 0;
}

void ModAPI::generateStructure(int x, int y, int z, const std::string& structureName) {
    // Simple structure generation - can be expanded
    if (structureName == "house") {
        // Generate a simple house
        for (int dx = -2; dx <= 2; dx++) {
            for (int dz = -2; dz <= 2; dz++) {
                // Floor
                setBlock(x + dx, y, z + dz, static_cast<int>(BlockType::WOOD));
                
                // Walls
                if (dx == -2 || dx == 2 || dz == -2 || dz == 2) {
                    for (int dy = 1; dy <= 3; dy++) {
                        setBlock(x + dx, y + dy, z + dz, static_cast<int>(BlockType::COBBLESTONE));
                    }
                }
            }
        }
        
        // Door
        setBlock(x, y + 1, z - 2, static_cast<int>(BlockType::AIR));
        setBlock(x, y + 2, z - 2, static_cast<int>(BlockType::AIR));
    }
}

int ModAPI::registerBlock(const ModBlockType& blockType) {
    // In a full implementation, this would register with BlockRegistry
    int id = nextBlockId++;
    log("Registered block: " + blockType.name + " with ID " + std::to_string(id));
    return id;
}

ModBlockType ModAPI::getBlockType(int id) {
    // Placeholder implementation
    ModBlockType type;
    type.id = id;
    type.name = "Custom Block " + std::to_string(id);
    type.texture = "custom.png";
    type.solid = true;
    type.hardness = 1.0f;
    return type;
}

int ModAPI::registerItem(const ModItemType& itemType) {
    int id = nextItemId++;
    log("Registered item: " + itemType.name + " with ID " + std::to_string(id));
    return id;
}

ModItemType ModAPI::getItemType(int id) {
    ModItemType type;
    type.id = id;
    type.name = "Custom Item " + std::to_string(id);
    type.texture = "custom_item.png";
    type.maxStackSize = 64;
    return type;
}

void ModAPI::givePlayerItem(int itemId, int count) {
    if (game && game->getPlayer() && game->getPlayer()->getInventory()) {
        // This would add items to player inventory
        log("Giving player item " + std::to_string(itemId) + " x" + std::to_string(count));
    }
}

void ModAPI::teleportPlayer(float x, float y, float z) {
    if (game && game->getPlayer()) {
        game->getPlayer()->setPosition(glm::vec3(x, y, z));
        log("Teleported player to (" + std::to_string(x) + ", " + std::to_string(y) + ", " + std::to_string(z) + ")");
    }
}

void ModAPI::sendPlayerMessage(const std::string& message) {
    log("Message to player: " + message);
    // In a full implementation, this would display in game UI
}

void ModAPI::renderText(const std::string& text, float x, float y) {
    if (game && game->getRenderer()) {
        game->getRenderer()->renderText(text, x, y, glm::vec3(1.0f, 1.0f, 1.0f));
    }
}

void ModAPI::renderTexture(const std::string& texturePath, float x, float y, float width, float height) {
    // Placeholder for texture rendering
    log("Rendering texture: " + texturePath + " at (" + std::to_string(x) + ", " + std::to_string(y) + ")");
}

void ModAPI::registerUpdateCallback(std::function<void(float)> callback) {
    ModManager::getInstance().registerUpdateHook(callback);
}

void ModAPI::registerRenderCallback(std::function<void()> callback) {
    ModManager::getInstance().registerRenderHook(callback);
}

void ModAPI::registerBlockPlaceCallback(std::function<void(int, int, int, int)> callback) {
    ModManager::getInstance().registerBlockPlaceHook(callback);
}

void ModAPI::registerBlockBreakCallback(std::function<void(int, int, int, int)> callback) {
    ModManager::getInstance().registerBlockBreakHook(callback);
}

void ModAPI::log(const std::string& message) {
    std::cout << "[MOD] " << message << std::endl;
}

float ModAPI::getTime() {
    return glfwGetTime();
}
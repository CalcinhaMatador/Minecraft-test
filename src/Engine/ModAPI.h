#pragma once

#include <string>
#include <functional>

// Forward declarations
class Game;
class World;
class Player;
class Renderer;

struct ModBlockType {
    int id;
    std::string name;
    std::string texture;
    bool solid;
    float hardness;
};

struct ModItemType {
    int id;
    std::string name;
    std::string texture;
    int maxStackSize;
};

class ModAPI {
public:
    ModAPI();
    
    // World manipulation
    void setBlock(int x, int y, int z, int blockType);
    int getBlock(int x, int y, int z);
    void generateStructure(int x, int y, int z, const std::string& structureName);
    
    // Block registration
    int registerBlock(const ModBlockType& blockType);
    ModBlockType getBlockType(int id);
    
    // Item registration
    int registerItem(const ModItemType& itemType);
    ModItemType getItemType(int id);
    
    // Player interaction
    void givePlayerItem(int itemId, int count);
    void teleportPlayer(float x, float y, float z);
    void sendPlayerMessage(const std::string& message);
    
    // Rendering
    void renderText(const std::string& text, float x, float y);
    void renderTexture(const std::string& texturePath, float x, float y, float width, float height);
    
    // Events
    void registerUpdateCallback(std::function<void(float)> callback);
    void registerRenderCallback(std::function<void()> callback);
    void registerBlockPlaceCallback(std::function<void(int, int, int, int)> callback);
    void registerBlockBreakCallback(std::function<void(int, int, int, int)> callback);
    
    // Utility
    void log(const std::string& message);
    float getTime();
    
private:
    Game* game;
    int nextBlockId;
    int nextItemId;
    
    friend class ModManager;
};
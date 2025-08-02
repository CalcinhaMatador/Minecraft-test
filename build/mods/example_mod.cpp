#include "../src/Engine/Mod.h"
#include <iostream>

class ExampleMod : public Mod {
public:
    ExampleMod() : Mod("Example Mod", "1.0.0", "Game Developer") {}
    
    void onLoad(ModAPI* api) override {
        this->api = api;
        api->log("Example Mod loaded!");
        
        // Register a custom block
        ModBlockType customBlock;
        customBlock.name = "Magic Stone";
        customBlock.texture = "magic_stone.png";
        customBlock.solid = true;
        customBlock.hardness = 2.0f;
        
        magicStoneId = api->registerBlock(customBlock);
        
        // Register callbacks
        api->registerUpdateCallback([this](float deltaTime) {
            this->onUpdate(deltaTime);
        });
        
        api->registerBlockPlaceCallback([this](int x, int y, int z, int blockType) {
            this->onBlockPlace(x, y, z, blockType);
        });
    }
    
    void onUpdate(float deltaTime) override {
        // Example: Every 10 seconds, place a magic stone somewhere
        static float timer = 0.0f;
        timer += deltaTime;
        
        if (timer >= 10.0f) {
            timer = 0.0f;
            
            // Place a magic stone near the player
            int x = (rand() % 20) - 10;
            int z = (rand() % 20) - 10;
            int y = 70;
            
            api->setBlock(x, y, z, magicStoneId);
            api->sendPlayerMessage("A magic stone appeared at (" + 
                                 std::to_string(x) + ", " + std::to_string(y) + ", " + std::to_string(z) + ")!");
        }
    }
    
    void onBlockPlace(int x, int y, int z, int blockType) override {
        if (blockType == magicStoneId) {
            api->log("Magic stone placed at (" + std::to_string(x) + ", " + std::to_string(y) + ", " + std::to_string(z) + ")");
            
            // Generate a small structure around the magic stone
            api->generateStructure(x, y + 1, z, "house");
            api->sendPlayerMessage("Magic activated! A house appeared!");
        }
    }
    
    void onRender() override {
        // Render some custom UI
        api->renderText("Example Mod Active", 10.0f, 10.0f);
    }
    
private:
    int magicStoneId;
};

// Export function for mod loading
extern "C" {
    Mod* create_mod() {
        return new ExampleMod();
    }
}
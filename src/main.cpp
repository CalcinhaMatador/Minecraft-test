#include "Engine/Game.h"
#include "Engine/ModManager.h"
#include <iostream>
#include <memory>

int main() {
    try {
        // Initialize the game engine
        auto game = std::make_unique<Game>();
        
        // Initialize mod system
        ModManager::getInstance().initialize();
        ModManager::getInstance().loadMods("mods/");
        
        // Run the game
        game->run();
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }
    
    return 0;
}
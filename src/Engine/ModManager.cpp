#include "ModManager.h"
#include "Mod.h"
#include "Game.h"
#include <iostream>
#include <filesystem>
#include <dlfcn.h>

ModManager& ModManager::getInstance() {
    static ModManager instance;
    return instance;
}

void ModManager::initialize() {
    api.game = Game::getInstance();
    std::cout << "ModManager initialized" << std::endl;
}

void ModManager::loadMods(const std::string& modsDirectory) {
    if (!std::filesystem::exists(modsDirectory)) {
        std::cout << "Mods directory doesn't exist: " << modsDirectory << std::endl;
        return;
    }
    
    for (const auto& entry : std::filesystem::directory_iterator(modsDirectory)) {
        if (entry.is_regular_file()) {
            std::string extension = entry.path().extension().string();
            if (extension == ".so" || extension == ".dll" || extension == ".dylib") {
                loadModFromFile(entry.path().string());
            }
        }
    }
    
    std::cout << "Loaded " << loadedMods.size() << " mods" << std::endl;
}

void ModManager::loadModFromFile(const std::string& filepath) {
    // For now, we'll use a simple approach where mods are compiled as shared libraries
    // In a real implementation, you might want to use a scripting language like Lua
    
    void* handle = dlopen(filepath.c_str(), RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot load mod: " << dlerror() << std::endl;
        return;
    }
    
    // Look for the create_mod function
    typedef Mod* (*create_mod_t)();
    create_mod_t create_mod = (create_mod_t) dlsym(handle, "create_mod");
    
    if (!create_mod) {
        std::cerr << "Cannot find create_mod function in " << filepath << std::endl;
        dlclose(handle);
        return;
    }
    
    Mod* mod = create_mod();
    if (mod) {
        mod->onLoad(&api);
        loadedMods.push_back(std::unique_ptr<Mod>(mod));
        std::cout << "Loaded mod: " << mod->getName() << " v" << mod->getVersion() << std::endl;
    }
}

void ModManager::unloadMods() {
    for (auto& mod : loadedMods) {
        mod->onUnload();
    }
    loadedMods.clear();
}

void ModManager::callUpdateHooks(float deltaTime) {
    for (auto& hook : updateHooks) {
        hook(deltaTime);
    }
    
    for (auto& mod : loadedMods) {
        mod->onUpdate(deltaTime);
    }
}

void ModManager::callRenderHooks() {
    for (auto& hook : renderHooks) {
        hook();
    }
    
    for (auto& mod : loadedMods) {
        mod->onRender();
    }
}

void ModManager::callBlockPlaceHooks(int x, int y, int z, int blockType) {
    for (auto& hook : blockPlaceHooks) {
        hook(x, y, z, blockType);
    }
    
    for (auto& mod : loadedMods) {
        mod->onBlockPlace(x, y, z, blockType);
    }
}

void ModManager::callBlockBreakHooks(int x, int y, int z, int blockType) {
    for (auto& hook : blockBreakHooks) {
        hook(x, y, z, blockType);
    }
    
    for (auto& mod : loadedMods) {
        mod->onBlockBreak(x, y, z, blockType);
    }
}

void ModManager::registerUpdateHook(std::function<void(float)> hook) {
    updateHooks.push_back(hook);
}

void ModManager::registerRenderHook(std::function<void()> hook) {
    renderHooks.push_back(hook);
}

void ModManager::registerBlockPlaceHook(std::function<void(int, int, int, int)> hook) {
    blockPlaceHooks.push_back(hook);
}

void ModManager::registerBlockBreakHook(std::function<void(int, int, int, int)> hook) {
    blockBreakHooks.push_back(hook);
}

void ModManager::registerMod(std::unique_ptr<Mod> mod) {
    mod->onLoad(&api);
    loadedMods.push_back(std::move(mod));
}
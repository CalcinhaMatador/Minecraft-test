#pragma once

#include "ModAPI.h"
#include <vector>
#include <memory>
#include <string>
#include <functional>
#include <map>

class Mod;

class ModManager {
public:
    static ModManager& getInstance();
    
    void initialize();
    void loadMods(const std::string& modsDirectory);
    void unloadMods();
    
    // Hook system for mods
    void callUpdateHooks(float deltaTime);
    void callRenderHooks();
    void callBlockPlaceHooks(int x, int y, int z, int blockType);
    void callBlockBreakHooks(int x, int y, int z, int blockType);
    
    // Register hooks
    void registerUpdateHook(std::function<void(float)> hook);
    void registerRenderHook(std::function<void()> hook);
    void registerBlockPlaceHook(std::function<void(int, int, int, int)> hook);
    void registerBlockBreakHook(std::function<void(int, int, int, int)> hook);
    
    // Mod registration
    void registerMod(std::unique_ptr<Mod> mod);
    
    // API access
    ModAPI* getAPI() { return &api; }
    
private:
    ModManager() = default;
    ~ModManager() = default;
    ModManager(const ModManager&) = delete;
    ModManager& operator=(const ModManager&) = delete;
    
    std::vector<std::unique_ptr<Mod>> loadedMods;
    ModAPI api;
    
    // Hook storage
    std::vector<std::function<void(float)>> updateHooks;
    std::vector<std::function<void()>> renderHooks;
    std::vector<std::function<void(int, int, int, int)>> blockPlaceHooks;
    std::vector<std::function<void(int, int, int, int)>> blockBreakHooks;
    
    void loadModFromFile(const std::string& filepath);
};
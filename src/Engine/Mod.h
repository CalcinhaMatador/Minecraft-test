#pragma once

#include "ModAPI.h"
#include <string>

class Mod {
public:
    Mod(const std::string& name, const std::string& version, const std::string& author)
        : name(name), version(version), author(author) {}
    
    virtual ~Mod() = default;
    
    // Mod lifecycle
    virtual void onLoad(ModAPI* api) = 0;
    virtual void onUnload() {}
    
    // Optional event handlers
    virtual void onUpdate(float deltaTime) {}
    virtual void onRender() {}
    virtual void onBlockPlace(int x, int y, int z, int blockType) {}
    virtual void onBlockBreak(int x, int y, int z, int blockType) {}
    
    // Getters
    const std::string& getName() const { return name; }
    const std::string& getVersion() const { return version; }
    const std::string& getAuthor() const { return author; }
    
protected:
    ModAPI* api = nullptr;
    
private:
    std::string name;
    std::string version;
    std::string author;
};
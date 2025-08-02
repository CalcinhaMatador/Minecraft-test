#pragma once

#include <string>
#include <vector>
#include <memory>

class UIManager {
public:
    UIManager();
    ~UIManager();
    
    void initialize();
    void update(float deltaTime);
    void render();
    
    // UI Elements
    void renderCrosshair();
    void renderHotbar();
    void renderDebugInfo();
    void renderChat();
    
    // Chat system
    void addChatMessage(const std::string& message);
    void toggleChatInput();
    
    // Debug info
    void setDebugInfo(const std::string& key, const std::string& value);
    
private:
    bool showDebugInfo;
    bool chatInputActive;
    std::vector<std::string> chatMessages;
    std::string currentChatInput;
    
    // Debug information
    std::vector<std::pair<std::string, std::string>> debugInfo;
    
    void renderText(const std::string& text, float x, float y, float scale = 1.0f);
};
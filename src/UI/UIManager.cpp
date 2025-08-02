#include "UIManager.h"
#include <iostream>

UIManager::UIManager() : showDebugInfo(false), chatInputActive(false) {
}

UIManager::~UIManager() = default;

void UIManager::initialize() {
    std::cout << "UI Manager initialized" << std::endl;
}

void UIManager::update(float deltaTime) {
    // Update UI animations, etc.
}

void UIManager::render() {
    renderCrosshair();
    renderHotbar();
    
    if (showDebugInfo) {
        renderDebugInfo();
    }
    
    renderChat();
}

void UIManager::renderCrosshair() {
    // Simple crosshair in center of screen
    // In a real implementation, you'd render a texture or draw lines
}

void UIManager::renderHotbar() {
    // Render the hotbar at bottom of screen
    // In a real implementation, you'd render item icons and selection highlight
}

void UIManager::renderDebugInfo() {
    // Render debug information
    for (const auto& info : debugInfo) {
        std::cout << info.first << ": " << info.second << std::endl;
    }
}

void UIManager::renderChat() {
    // Render chat messages
    if (chatInputActive) {
        std::cout << "Chat: " << currentChatInput << std::endl;
    }
    
    // Render recent chat messages
    for (size_t i = 0; i < std::min(chatMessages.size(), size_t(10)); i++) {
        std::cout << chatMessages[i] << std::endl;
    }
}

void UIManager::addChatMessage(const std::string& message) {
    chatMessages.push_back(message);
    
    // Keep only last 100 messages
    if (chatMessages.size() > 100) {
        chatMessages.erase(chatMessages.begin());
    }
}

void UIManager::toggleChatInput() {
    chatInputActive = !chatInputActive;
    if (!chatInputActive) {
        currentChatInput.clear();
    }
}

void UIManager::setDebugInfo(const std::string& key, const std::string& value) {
    // Find existing entry or add new one
    for (auto& info : debugInfo) {
        if (info.first == key) {
            info.second = value;
            return;
        }
    }
    debugInfo.push_back({key, value});
}

void UIManager::renderText(const std::string& text, float x, float y, float scale) {
    // Placeholder text rendering
    std::cout << "Text at (" << x << ", " << y << "): " << text << std::endl;
}
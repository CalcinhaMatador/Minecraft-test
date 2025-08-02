#pragma once

#include "Renderer/Renderer.h"
#include "World/World.h"
#include "Player/Player.h"
#include "Input/InputManager.h"
#include "UI/UIManager.h"
#include <GLFW/glfw3.h>
#include <memory>

class Game {
public:
    Game();
    ~Game();
    
    void run();
    void update(float deltaTime);
    void render();
    
    // Getters for mod system
    World* getWorld() { return world.get(); }
    Player* getPlayer() { return player.get(); }
    Renderer* getRenderer() { return renderer.get(); }
    
    static Game* getInstance() { return instance; }
    
private:
    static Game* instance;
    
    GLFWwindow* window;
    std::unique_ptr<Renderer> renderer;
    std::unique_ptr<World> world;
    std::unique_ptr<Player> player;
    std::unique_ptr<InputManager> inputManager;
    std::unique_ptr<UIManager> uiManager;
    
    bool running;
    float lastFrameTime;
    
    void initializeWindow();
    void initializeSystems();
    void cleanup();
    
    // GLFW callbacks
    static void framebufferSizeCallback(GLFWwindow* window, int width, int height);
    static void mouseCallback(GLFWwindow* window, double xpos, double ypos);
    static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
};
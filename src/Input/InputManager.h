#pragma once

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

class InputManager {
public:
    InputManager(GLFWwindow* window);
    ~InputManager();
    
    void update();
    
    // Input callbacks
    void keyCallback(int key, int scancode, int action, int mods);
    void mouseCallback(double xpos, double ypos);
    void scrollCallback(double xoffset, double yoffset);
    
    // Input queries
    bool isKeyPressed(int key);
    bool isKeyHeld(int key);
    bool isKeyReleased(int key);
    
    bool isMouseButtonPressed(int button);
    bool isMouseButtonHeld(int button);
    bool isMouseButtonReleased(int button);
    
    glm::vec2 getMousePosition() const { return mousePosition; }
    glm::vec2 getMouseDelta() const { return mouseDelta; }
    float getScrollDelta() const { return scrollDelta; }
    
private:
    GLFWwindow* window;
    
    // Keyboard state
    bool keyStates[GLFW_KEY_LAST + 1];
    bool prevKeyStates[GLFW_KEY_LAST + 1];
    
    // Mouse state
    bool mouseButtonStates[GLFW_MOUSE_BUTTON_LAST + 1];
    bool prevMouseButtonStates[GLFW_MOUSE_BUTTON_LAST + 1];
    
    glm::vec2 mousePosition;
    glm::vec2 lastMousePosition;
    glm::vec2 mouseDelta;
    
    float scrollDelta;
    bool firstMouse;
    
    void updateKeyStates();
    void updateMouseStates();
};
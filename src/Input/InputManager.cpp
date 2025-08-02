#include "InputManager.h"
#include <cstring>

InputManager::InputManager(GLFWwindow* window) 
    : window(window), mousePosition(0.0f), lastMousePosition(0.0f), 
      mouseDelta(0.0f), scrollDelta(0.0f), firstMouse(true) {
    
    // Initialize key states
    memset(keyStates, false, sizeof(keyStates));
    memset(prevKeyStates, false, sizeof(prevKeyStates));
    memset(mouseButtonStates, false, sizeof(mouseButtonStates));
    memset(prevMouseButtonStates, false, sizeof(prevMouseButtonStates));
}

InputManager::~InputManager() = default;

void InputManager::update() {
    updateKeyStates();
    updateMouseStates();
    scrollDelta = 0.0f; // Reset scroll delta each frame
}

void InputManager::updateKeyStates() {
    // Copy current states to previous
    memcpy(prevKeyStates, keyStates, sizeof(keyStates));
    
    // Update current states
    for (int key = 0; key <= GLFW_KEY_LAST; key++) {
        keyStates[key] = glfwGetKey(window, key) == GLFW_PRESS;
    }
}

void InputManager::updateMouseStates() {
    // Copy current states to previous
    memcpy(prevMouseButtonStates, mouseButtonStates, sizeof(mouseButtonStates));
    
    // Update current states
    for (int button = 0; button <= GLFW_MOUSE_BUTTON_LAST; button++) {
        mouseButtonStates[button] = glfwGetMouseButton(window, button) == GLFW_PRESS;
    }
    
    // Update mouse position
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);
    
    if (firstMouse) {
        lastMousePosition = glm::vec2(xpos, ypos);
        firstMouse = false;
    }
    
    mouseDelta = glm::vec2(xpos - lastMousePosition.x, lastMousePosition.y - ypos);
    lastMousePosition = glm::vec2(xpos, ypos);
    mousePosition = glm::vec2(xpos, ypos);
}

void InputManager::keyCallback(int key, int scancode, int action, int mods) {
    // Handle special key events here if needed
}

void InputManager::mouseCallback(double xpos, double ypos) {
    // This is handled in update() for consistency
}

void InputManager::scrollCallback(double xoffset, double yoffset) {
    scrollDelta = yoffset;
}

bool InputManager::isKeyPressed(int key) {
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return keyStates[key] && !prevKeyStates[key];
}

bool InputManager::isKeyHeld(int key) {
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return keyStates[key];
}

bool InputManager::isKeyReleased(int key) {
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return !keyStates[key] && prevKeyStates[key];
}

bool InputManager::isMouseButtonPressed(int button) {
    if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return false;
    return mouseButtonStates[button] && !prevMouseButtonStates[button];
}

bool InputManager::isMouseButtonHeld(int button) {
    if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return false;
    return mouseButtonStates[button];
}

bool InputManager::isMouseButtonReleased(int button) {
    if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return false;
    return !mouseButtonStates[button] && prevMouseButtonStates[button];
}
#include "Game.h"
#include "ModManager.h"
#include <GL/glew.h>
#include <iostream>
#include <stdexcept>

Game* Game::instance = nullptr;

Game::Game() : window(nullptr), running(false), lastFrameTime(0.0f) {
    if (instance) {
        throw std::runtime_error("Game instance already exists!");
    }
    instance = this;
    
    initializeWindow();
    initializeSystems();
}

Game::~Game() {
    cleanup();
    instance = nullptr;
}

void Game::initializeWindow() {
    if (!glfwInit()) {
        throw std::runtime_error("Failed to initialize GLFW");
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    window = glfwCreateWindow(1280, 720, "Minecraft Clone", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window");
    }
    
    glfwMakeContextCurrent(window);
    
    if (glewInit() != GLEW_OK) {
        throw std::runtime_error("Failed to initialize GLEW");
    }
    
    // Set callbacks
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetCursorPosCallback(window, mouseCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetKeyCallback(window, keyCallback);
    
    // Capture mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    
    // Enable depth testing
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
}

void Game::initializeSystems() {
    renderer = std::make_unique<Renderer>();
    world = std::make_unique<World>();
    player = std::make_unique<Player>();
    inputManager = std::make_unique<InputManager>(window);
    uiManager = std::make_unique<UIManager>();
    
    // Initialize systems
    renderer->initialize();
    world->initialize();
    player->initialize();
    uiManager->initialize();
    
    // Connect systems
    player->setWorld(world.get());
    renderer->setCamera(player->getCamera());
    
    running = true;
}

void Game::run() {
    lastFrameTime = glfwGetTime();
    
    while (running && !glfwWindowShouldClose(window)) {
        float currentTime = glfwGetTime();
        float deltaTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;
        
        glfwPollEvents();
        
        update(deltaTime);
        render();
        
        glfwSwapBuffers(window);
    }
}

void Game::update(float deltaTime) {
    inputManager->update();
    
    // Handle player movement
    if (inputManager->isKeyHeld(GLFW_KEY_W)) {
        player->processMovement(Camera::FORWARD, deltaTime);
    }
    if (inputManager->isKeyHeld(GLFW_KEY_S)) {
        player->processMovement(Camera::BACKWARD, deltaTime);
    }
    if (inputManager->isKeyHeld(GLFW_KEY_A)) {
        player->processMovement(Camera::LEFT, deltaTime);
    }
    if (inputManager->isKeyHeld(GLFW_KEY_D)) {
        player->processMovement(Camera::RIGHT, deltaTime);
    }
    if (inputManager->isKeyHeld(GLFW_KEY_SPACE)) {
        player->processMovement(Camera::UP, deltaTime);
    }
    if (inputManager->isKeyHeld(GLFW_KEY_LEFT_SHIFT)) {
        player->processMovement(Camera::DOWN, deltaTime);
    }
    
    // Handle mouse clicks
    if (inputManager->isMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT)) {
        player->onLeftClick();
    }
    if (inputManager->isMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT)) {
        player->onRightClick();
    }
    if (inputManager->isMouseButtonPressed(GLFW_MOUSE_BUTTON_MIDDLE)) {
        player->onMiddleClick();
    }
    
    // Handle mouse movement
    glm::vec2 mouseDelta = inputManager->getMouseDelta();
    if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f) {
        player->processMouseMovement(mouseDelta.x, mouseDelta.y);
    }
    
    // Handle scroll
    float scrollDelta = inputManager->getScrollDelta();
    if (scrollDelta != 0.0f) {
        player->processMouseScroll(scrollDelta);
    }
    
    player->update(deltaTime);
    world->update(deltaTime);
    uiManager->update(deltaTime);
    
    // Generate world around player
    world->generateAroundPlayer(player->getPosition());
    
    // Call mod update callbacks
    ModManager::getInstance().callUpdateHooks(deltaTime);
}

void Game::render() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(0.5f, 0.8f, 1.0f, 1.0f); // Sky blue
    
    renderer->beginFrame();
    
    // Render world
    world->render(renderer.get());
    
    // Render player (first person - just hands/tools)
    player->render(renderer.get());
    
    // Render UI
    uiManager->render();
    
    renderer->endFrame();
    
    // Call mod render callbacks
    ModManager::getInstance().callRenderHooks();
}

void Game::cleanup() {
    if (window) {
        glfwDestroyWindow(window);
        glfwTerminate();
    }
}

// GLFW Callbacks
void Game::framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
    if (instance && instance->renderer) {
        instance->renderer->setViewport(width, height);
    }
}

void Game::mouseCallback(GLFWwindow* window, double xpos, double ypos) {
    if (instance && instance->inputManager) {
        instance->inputManager->mouseCallback(xpos, ypos);
    }
}

void Game::scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    if (instance && instance->inputManager) {
        instance->inputManager->scrollCallback(xoffset, yoffset);
    }
}

void Game::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (instance && instance->inputManager) {
        instance->inputManager->keyCallback(key, scancode, action, mods);
    }
}
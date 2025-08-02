#pragma once

#include "Inventory.h"
#include "../Renderer/Camera.h"
#include "../World/Block.h"
#include <glm/glm.hpp>
#include <memory>

class Renderer;
class World;

class Player {
public:
    Player();
    ~Player();
    
    void initialize();
    void update(float deltaTime);
    void render(Renderer* renderer);
    
    // Movement
    void processMovement(int direction, float deltaTime);
    void processMouseMovement(float xoffset, float yoffset);
    void processMouseScroll(float yoffset);
    
    // Interaction
    void onLeftClick();   // Break block
    void onRightClick();  // Place block
    void onMiddleClick(); // Pick block
    
    // Getters
    glm::vec3 getPosition() const { return position; }
    Camera* getCamera() { return camera.get(); }
    Inventory* getInventory() { return inventory.get(); }
    
    // Setters
    void setPosition(const glm::vec3& pos);
    void setWorld(World* w) { world = w; }
    
    // Player properties
    float getReach() const { return reach; }
    int getSelectedSlot() const { return selectedSlot; }
    void setSelectedSlot(int slot);
    
private:
    glm::vec3 position;
    glm::vec3 velocity;
    glm::vec3 size; // Bounding box
    
    std::unique_ptr<Camera> camera;
    std::unique_ptr<Inventory> inventory;
    World* world;
    
    // Player stats
    float health;
    float hunger;
    float reach;
    float walkSpeed;
    float runSpeed;
    float jumpHeight;
    
    // Input state
    bool isRunning;
    bool isOnGround;
    int selectedSlot;
    
    // Physics
    void applyPhysics(float deltaTime);
    void applyGravity(float deltaTime);
    bool checkCollision(const glm::vec3& newPosition);
    
    // Block interaction
    glm::ivec3 getTargetBlock();
    glm::ivec3 getPlacePosition();
    
    // Constants
    static const float GRAVITY;
    static const float FRICTION;
};
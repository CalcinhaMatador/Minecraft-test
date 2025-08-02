#include "Player.h"
#include "../Renderer/Renderer.h"
#include "../World/World.h"

const float Player::GRAVITY = -9.81f;
const float Player::FRICTION = 0.8f;

Player::Player() 
    : position(0.0f, 70.0f, 0.0f), velocity(0.0f), size(0.8f, 1.8f, 0.8f),
      world(nullptr), health(100.0f), hunger(100.0f), reach(5.0f),
      walkSpeed(5.0f), runSpeed(8.0f), jumpHeight(1.2f),
      isRunning(false), isOnGround(false), selectedSlot(0) {
}

Player::~Player() = default;

void Player::initialize() {
    camera = std::make_unique<Camera>(position + glm::vec3(0, 1.6f, 0)); // Eye level
    inventory = std::make_unique<Inventory>();
    
    // Give player some starting items
    inventory->addItem(1, 64); // Grass blocks
    inventory->addItem(2, 64); // Dirt blocks
    inventory->addItem(3, 64); // Stone blocks
}

void Player::update(float deltaTime) {
    if (camera) {
        // Update camera position to follow player
        camera->setPosition(position + glm::vec3(0, 1.6f, 0));
    }
    
    applyPhysics(deltaTime);
}

void Player::render(Renderer* renderer) {
    // In first person, we don't render the player model
    // In third person, we would render the player model here
}

void Player::processMovement(int direction, float deltaTime) {
    if (camera) {
        camera->processKeyboard(direction, deltaTime);
        // Sync player position with camera (simplified)
        position = camera->getPosition() - glm::vec3(0, 1.6f, 0);
    }
}

void Player::processMouseMovement(float xoffset, float yoffset) {
    if (camera) {
        camera->processMouseMovement(xoffset, yoffset);
    }
}

void Player::processMouseScroll(float yoffset) {
    if (camera) {
        camera->processMouseScroll(yoffset);
    }
    
    // Also use scroll for hotbar selection
    selectedSlot = (selectedSlot - (int)yoffset) % 9;
    if (selectedSlot < 0) selectedSlot += 9;
}

void Player::onLeftClick() {
    // Break block
    glm::ivec3 targetBlock = getTargetBlock();
    if (world && targetBlock.x != -1) {
        world->setBlock(targetBlock.x, targetBlock.y, targetBlock.z, BlockType::AIR);
    }
}

void Player::onRightClick() {
    // Place block
    glm::ivec3 placePos = getPlacePosition();
    if (world && placePos.x != -1) {
        // Get block type from inventory
        ItemStack selectedItem = inventory->getHotbarSlot(selectedSlot);
        if (!selectedItem.isEmpty()) {
            BlockType blockType = static_cast<BlockType>(selectedItem.itemId);
            world->setBlock(placePos.x, placePos.y, placePos.z, blockType);
        }
    }
}

void Player::onMiddleClick() {
    // Pick block (creative mode)
    glm::ivec3 targetBlock = getTargetBlock();
    if (world && targetBlock.x != -1) {
        BlockType blockType = world->getBlock(targetBlock.x, targetBlock.y, targetBlock.z);
        if (blockType != BlockType::AIR) {
            inventory->setHotbarSlot(selectedSlot, ItemStack(static_cast<int>(blockType), 1));
        }
    }
}

void Player::setPosition(const glm::vec3& pos) {
    position = pos;
    if (camera) {
        camera->setPosition(position + glm::vec3(0, 1.6f, 0));
    }
}

void Player::setSelectedSlot(int slot) {
    selectedSlot = glm::clamp(slot, 0, 8);
}

void Player::applyPhysics(float deltaTime) {
    // Simple physics - in a full implementation you'd have proper collision detection
    // For now, just apply gravity if not on ground
    if (!isOnGround) {
        velocity.y += GRAVITY * deltaTime;
    }
    
    // Apply velocity
    position += velocity * deltaTime;
    
    // Simple ground check
    if (position.y <= 70.0f) { // Assume ground level at y=70
        position.y = 70.0f;
        velocity.y = 0.0f;
        isOnGround = true;
    } else {
        isOnGround = false;
    }
    
    // Apply friction
    velocity.x *= FRICTION;
    velocity.z *= FRICTION;
}

void Player::applyGravity(float deltaTime) {
    if (!isOnGround) {
        velocity.y += GRAVITY * deltaTime;
    }
}

bool Player::checkCollision(const glm::vec3& newPosition) {
    // Placeholder collision detection
    return false;
}

glm::ivec3 Player::getTargetBlock() {
    if (!camera || !world) return glm::ivec3(-1);
    
    // Simple raycast to find target block
    glm::vec3 rayStart = camera->getPosition();
    glm::vec3 rayDir = camera->getFront();
    
    for (float t = 0.1f; t < reach; t += 0.1f) {
        glm::vec3 rayPos = rayStart + rayDir * t;
        glm::ivec3 blockPos = glm::ivec3(floor(rayPos.x), floor(rayPos.y), floor(rayPos.z));
        
        if (world->getBlock(blockPos.x, blockPos.y, blockPos.z) != BlockType::AIR) {
            return blockPos;
        }
    }
    
    return glm::ivec3(-1);
}

glm::ivec3 Player::getPlacePosition() {
    if (!camera || !world) return glm::ivec3(-1);
    
    // Find the block position adjacent to the target block
    glm::ivec3 targetBlock = getTargetBlock();
    if (targetBlock.x == -1) return glm::ivec3(-1);
    
    // Simple implementation - place above the target block
    return targetBlock + glm::ivec3(0, 1, 0);
}
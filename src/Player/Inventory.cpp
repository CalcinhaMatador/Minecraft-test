#include "Inventory.h"
#include <algorithm>

Inventory::Inventory(int size) : size(size) {
    slots.resize(size);
}

Inventory::~Inventory() = default;

bool Inventory::addItem(int itemId, int count) {
    if (itemId <= 0 || count <= 0) return false;
    
    int maxStackSize = getMaxStackSize(itemId);
    int remaining = count;
    
    // First, try to add to existing stacks
    for (auto& slot : slots) {
        if (slot.itemId == itemId && !slot.isFull(maxStackSize)) {
            int canAdd = std::min(remaining, maxStackSize - slot.count);
            slot.count += canAdd;
            remaining -= canAdd;
            
            if (remaining <= 0) return true;
        }
    }
    
    // Then, try to add to empty slots
    for (auto& slot : slots) {
        if (slot.isEmpty()) {
            int canAdd = std::min(remaining, maxStackSize);
            slot.itemId = itemId;
            slot.count = canAdd;
            remaining -= canAdd;
            
            if (remaining <= 0) return true;
        }
    }
    
    return remaining == 0;
}

bool Inventory::removeItem(int itemId, int count) {
    if (itemId <= 0 || count <= 0) return false;
    
    int remaining = count;
    
    // Count available items
    int available = 0;
    for (const auto& slot : slots) {
        if (slot.itemId == itemId) {
            available += slot.count;
        }
    }
    
    if (available < count) return false;
    
    // Remove items
    for (auto& slot : slots) {
        if (slot.itemId == itemId && remaining > 0) {
            int canRemove = std::min(remaining, slot.count);
            slot.count -= canRemove;
            remaining -= canRemove;
            
            if (slot.count <= 0) {
                slot.itemId = 0;
                slot.count = 0;
            }
        }
    }
    
    return remaining == 0;
}

bool Inventory::hasItem(int itemId, int count) {
    int available = 0;
    for (const auto& slot : slots) {
        if (slot.itemId == itemId) {
            available += slot.count;
        }
    }
    return available >= count;
}

ItemStack Inventory::getSlot(int slot) {
    if (slot >= 0 && slot < size) {
        return slots[slot];
    }
    return ItemStack();
}

void Inventory::setSlot(int slot, const ItemStack& itemStack) {
    if (slot >= 0 && slot < size) {
        slots[slot] = itemStack;
    }
}

bool Inventory::isSlotEmpty(int slot) {
    if (slot >= 0 && slot < size) {
        return slots[slot].isEmpty();
    }
    return true;
}

void Inventory::clear() {
    for (auto& slot : slots) {
        slot.itemId = 0;
        slot.count = 0;
    }
}

int Inventory::getFirstEmptySlot() {
    for (int i = 0; i < size; i++) {
        if (slots[i].isEmpty()) {
            return i;
        }
    }
    return -1;
}

int Inventory::findItem(int itemId) {
    for (int i = 0; i < size; i++) {
        if (slots[i].itemId == itemId) {
            return i;
        }
    }
    return -1;
}

ItemStack Inventory::getHotbarSlot(int slot) {
    if (slot >= 0 && slot < 9) {
        return getSlot(slot);
    }
    return ItemStack();
}

void Inventory::setHotbarSlot(int slot, const ItemStack& itemStack) {
    if (slot >= 0 && slot < 9) {
        setSlot(slot, itemStack);
    }
}

int Inventory::getMaxStackSize(int itemId) {
    // Default stack size - in a real implementation, this would be based on item type
    return 64;
}
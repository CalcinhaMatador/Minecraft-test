#pragma once

#include <vector>
#include <string>

struct ItemStack {
    int itemId;
    int count;
    
    ItemStack(int id = 0, int c = 0) : itemId(id), count(c) {}
    
    bool isEmpty() const { return itemId == 0 || count <= 0; }
    bool isFull(int maxStackSize) const { return count >= maxStackSize; }
};

class Inventory {
public:
    Inventory(int size = 36); // Standard Minecraft inventory size
    ~Inventory();
    
    // Item operations
    bool addItem(int itemId, int count);
    bool removeItem(int itemId, int count);
    bool hasItem(int itemId, int count = 1);
    
    // Slot operations
    ItemStack getSlot(int slot);
    void setSlot(int slot, const ItemStack& itemStack);
    bool isSlotEmpty(int slot);
    
    // Inventory management
    void clear();
    int getSize() const { return size; }
    int getFirstEmptySlot();
    int findItem(int itemId);
    
    // Hotbar (first 9 slots)
    ItemStack getHotbarSlot(int slot);
    void setHotbarSlot(int slot, const ItemStack& itemStack);
    
private:
    std::vector<ItemStack> slots;
    int size;
    
    int getMaxStackSize(int itemId);
};
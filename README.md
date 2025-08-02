# Minecraft Clone with Mod Support

A complete Minecraft-like game engine built in C++ with OpenGL, featuring a comprehensive modding system.

## Features

### Core Game Features
- **3D Voxel World**: Infinite procedurally generated world with chunks
- **Block System**: Multiple block types (grass, dirt, stone, ores, etc.)
- **Player Movement**: Full 3D movement with physics and collision detection
- **World Generation**: Procedural terrain with biomes, caves, and structures
- **Inventory System**: Complete item and inventory management
- **Rendering**: Modern OpenGL rendering with lighting and textures

### Modding System
- **Mod API**: Comprehensive API for mod development
- **Hook System**: Event-driven mod callbacks for updates, rendering, and world events
- **Block Registration**: Mods can register custom blocks with properties
- **Item Registration**: Custom items with textures and behaviors
- **World Manipulation**: Mods can modify the world and generate structures
- **Player Interaction**: Teleportation, inventory management, and messaging
- **Dynamic Loading**: Hot-loading of mods from shared libraries

## Building

### Prerequisites
- CMake 3.16+
- C++17 compatible compiler (GCC, Clang, MSVC)
- OpenGL 3.3+ support
- GLFW3
- GLEW
- GLM (OpenGL Mathematics)

### Linux/Mac
```bash
# Install dependencies (Ubuntu/Debian)
sudo apt-get install cmake build-essential libglfw3-dev libglew-dev libglm-dev

# Build the project
chmod +x build.sh
./build.sh
```

### Manual Build
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Build mods separately
cd ../mods && mkdir build && cd build
cmake .. && make
cp *.so ../../build/mods/
```

## Running

```bash
cd build
./MinecraftClone
```

### Controls
- **WASD**: Move
- **Mouse**: Look around
- **Space**: Jump
- **Left Click**: Break blocks
- **Right Click**: Place blocks
- **Mouse Wheel**: Change selected block
- **F3**: Toggle debug info
- **ESC**: Exit game

## Modding

### Creating a Mod

1. Create a new `.cpp` file in the `mods/` directory
2. Include the mod header and implement the `Mod` class:

```cpp
#include "../src/Engine/Mod.h"

class MyMod : public Mod {
public:
    MyMod() : Mod("My Mod", "1.0.0", "Your Name") {}
    
    void onLoad(ModAPI* api) override {
        this->api = api;
        api->log("My Mod loaded!");
        
        // Register custom blocks/items
        BlockType customBlock;
        customBlock.name = "Custom Block";
        customBlock.texture = "custom.png";
        customBlock.solid = true;
        customBlock.hardness = 1.5f;
        
        int blockId = api->registerBlock(customBlock);
        
        // Register event callbacks
        api->registerUpdateCallback([this](float dt) {
            // Update logic
        });
    }
    
    void onUpdate(float deltaTime) override {
        // Called every frame
    }
    
    void onRender() override {
        // Custom rendering
    }
    
    void onBlockPlace(int x, int y, int z, int blockType) override {
        // Handle block placement
    }
    
    void onBlockBreak(int x, int y, int z, int blockType) override {
        // Handle block breaking
    }
};

extern "C" {
    Mod* create_mod() {
        return new MyMod();
    }
}
```

3. Add your mod to `mods/CMakeLists.txt`:
```cmake
add_library(my_mod SHARED my_mod.cpp)
target_link_libraries(my_mod glfw GLEW::GLEW)
set_target_properties(my_mod PROPERTIES PREFIX "" SUFFIX ".so")
```

4. Rebuild the project to compile your mod

### Mod API Reference

#### World Manipulation
- `setBlock(x, y, z, blockType)`: Place a block
- `getBlock(x, y, z)`: Get block type at position
- `generateStructure(x, y, z, structureName)`: Generate predefined structures

#### Block/Item Registration
- `registerBlock(blockType)`: Register a custom block
- `registerItem(itemType)`: Register a custom item
- `getBlockType(id)`: Get block properties
- `getItemType(id)`: Get item properties

#### Player Interaction
- `givePlayerItem(itemId, count)`: Add items to player inventory
- `teleportPlayer(x, y, z)`: Teleport player to position
- `sendPlayerMessage(message)`: Display message to player

#### Rendering
- `renderText(text, x, y)`: Render text on screen
- `renderTexture(path, x, y, w, h)`: Render custom textures

#### Events
- `registerUpdateCallback(callback)`: Called every frame
- `registerRenderCallback(callback)`: Called during rendering
- `registerBlockPlaceCallback(callback)`: Called when blocks are placed
- `registerBlockBreakCallback(callback)`: Called when blocks are broken

#### Utility
- `log(message)`: Write to console log
- `getTime()`: Get current game time

## Project Structure

```
MinecraftClone/
├── src/
│   ├── Engine/          # Core engine systems
│   │   ├── Game.h/cpp   # Main game class
│   │   ├── ModManager.h/cpp # Mod loading and management
│   │   ├── ModAPI.h/cpp # Mod API implementation
│   │   └── Mod.h        # Base mod class
│   ├── Renderer/        # OpenGL rendering
│   │   ├── Renderer.h/cpp
│   │   ├── Shader.h/cpp
│   │   ├── Camera.h/cpp
│   │   └── Mesh.h/cpp
│   ├── World/           # World generation and management
│   │   ├── World.h/cpp
│   │   ├── Chunk.h/cpp
│   │   ├── Block.h/cpp
│   │   └── WorldGenerator.h/cpp
│   ├── Player/          # Player systems
│   │   ├── Player.h/cpp
│   │   └── Inventory.h/cpp
│   ├── Input/           # Input handling
│   │   └── InputManager.h/cpp
│   └── UI/              # User interface
│       └── UIManager.h/cpp
├── mods/                # Mod source files
│   ├── example_mod.cpp  # Example mod
│   └── CMakeLists.txt   # Mod build configuration
├── resources/           # Game resources
│   ├── shaders/         # GLSL shaders
│   └── textures/        # Block and item textures
├── CMakeLists.txt       # Main build configuration
├── build.sh            # Build script
└── README.md           # This file
```

## Example Mods

### Magic Mod
The included example mod demonstrates:
- Custom block registration (Magic Stone)
- Automatic structure generation
- Timed events (spawning blocks)
- Event handling (block placement)
- Player messaging
- Custom UI rendering

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test thoroughly
5. Submit a pull request

## License

This project is open source and available under the MIT License.

## Technical Details

### Architecture
- **Entity-Component System**: Modular game object architecture
- **Chunk-based World**: Efficient infinite world management
- **Event-driven Mods**: Flexible hook system for mod integration
- **Modern OpenGL**: Shader-based rendering pipeline
- **Cross-platform**: Supports Linux, macOS, and Windows

### Performance
- **Frustum Culling**: Only render visible chunks
- **Greedy Meshing**: Optimized block face generation
- **Multithreaded**: Separate threads for world generation
- **Memory Efficient**: Smart chunk loading/unloading

### Extensibility
- **Plugin Architecture**: Easy mod development and loading
- **API Versioning**: Backward compatibility for mods
- **Resource Management**: Automatic texture and shader loading
- **Configuration**: JSON-based mod configuration support
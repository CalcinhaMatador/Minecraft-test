cmake_minimum_required(VERSION 3.16)

# Include parent project directories
include_directories(${CMAKE_SOURCE_DIR}/src)
include_directories(${CMAKE_SOURCE_DIR}/include)

# Find required packages
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)

# Example Mod
add_library(example_mod SHARED example_mod.cpp)
target_link_libraries(example_mod glfw GLEW::GLEW)
set_target_properties(example_mod PROPERTIES
    PREFIX ""
    SUFFIX ".so"
)

# Additional mods can be added here
# add_library(another_mod SHARED another_mod.cpp)
# target_link_libraries(another_mod glfw GLEW::GLEW)

# Install mods to build directory
install(TARGETS example_mod DESTINATION mods)
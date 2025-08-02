#pragma once

#include "Shader.h"
#include "Camera.h"
#include "Mesh.h"
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <memory>
#include <vector>
#include <map>
#include <string>

class Renderer {
public:
    Renderer();
    ~Renderer();
    
    void initialize();
    void beginFrame();
    void endFrame();
    
    void setViewport(int width, int height);
    void setCamera(Camera* camera);
    
    // Rendering methods
    void renderMesh(const Mesh& mesh, const glm::mat4& modelMatrix);
    void renderCube(const glm::vec3& position, const glm::vec3& scale, const glm::vec3& color);
    void renderText(const std::string& text, float x, float y, const glm::vec3& color);
    
    // Shader management
    void useShader(const std::string& shaderName);
    void loadShader(const std::string& name, const std::string& vertexPath, const std::string& fragmentPath);
    
    // Texture management
    GLuint loadTexture(const std::string& path);
    void bindTexture(GLuint textureId, int slot = 0);
    
    // Getters
    Camera* getCamera() { return camera; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    
private:
    Camera* camera;
    int width, height;
    
    // Shaders
    std::map<std::string, std::unique_ptr<Shader>> shaders;
    Shader* currentShader;
    
    // Basic rendering resources
    GLuint cubeVAO, cubeVBO;
    GLuint quadVAO, quadVBO;
    
    // Textures
    std::map<std::string, GLuint> textures;
    
    void setupBasicGeometry();
    void setupDefaultShaders();
};
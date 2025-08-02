#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoords;
    
    Vertex(const glm::vec3& pos = glm::vec3(0.0f), 
           const glm::vec3& norm = glm::vec3(0.0f, 1.0f, 0.0f),
           const glm::vec2& tex = glm::vec2(0.0f))
        : position(pos), normal(norm), texCoords(tex) {}
};

class Mesh {
public:
    Mesh();
    ~Mesh();
    
    void setVertices(const std::vector<Vertex>& vertices);
    void setIndices(const std::vector<unsigned int>& indices);
    void upload();
    void render();
    
    // Getters
    GLuint getVAO() const { return VAO; }
    int getIndexCount() const { return indexCount; }
    
private:
    GLuint VAO, VBO, EBO;
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    int indexCount;
    bool uploaded;
    
    void setupMesh();
};
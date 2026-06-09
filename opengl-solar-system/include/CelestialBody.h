#pragma once
#include <glm/glm.hpp>
#include "Shader.h"
#include "MeshSphere.h"

class CelestialBody {
public:
    float radius = 1.0f;
    float orbitRadius = 0.0f;
    float orbitSpeed = 0.0f;
    float selfRotateSpeed = 0.0f; // rotation about its own axis (radians/sec)
    float shininess = 32.0f;
    glm::vec3 color = { 1.0f, 1.0f, 1.0f };

    // Texture support
    unsigned int textureID = 0;
    bool hasTexture = false;

    CelestialBody* parent = nullptr;
    glm::mat4 model = glm::mat4(1.0f);

    void update(float time);
    void draw(const Shader& shader, const MeshSphere& sphere) const;
};

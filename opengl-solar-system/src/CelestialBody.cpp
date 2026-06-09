#include "CelestialBody.h"
#include <glm/gtc/matrix_transform.hpp>
#include <GL/glew.h>

void CelestialBody::update(float time) {
    float speedFactor = 1.0f;
    time *= speedFactor;

    // Orbit (translation relative to parent)
    glm::mat4 orbit = glm::mat4(1.0f);
    if (orbitRadius > 0.0f) {
        float orbitAngle = time * orbitSpeed;
        orbit = glm::rotate(orbit, orbitAngle, glm::vec3(0, 1, 0));
        orbit = glm::translate(orbit, glm::vec3(orbitRadius, 0, 0));
    }

    // Self rotation
    glm::mat4 selfRot = glm::mat4(1.0f);
    if (selfRotateSpeed != 0.0f) {
        float selfAngle = time * selfRotateSpeed;
        selfRot = glm::rotate(selfRot, selfAngle, glm::vec3(0, 1, 0));
    }

    // Scale
    glm::mat4 scaleMat = glm::scale(glm::mat4(1.0f), glm::vec3(radius));

    // Final local transform
    glm::mat4 local = orbit * selfRot * scaleMat;

    // Apply parent hierarchy
    if (parent) model = parent->model * local;
    else model = local;
}

void CelestialBody::draw(const Shader& shader, const MeshSphere& sphere) const {
    shader.setMat4("model", model);
    shader.setFloat("shininess", shininess);

    if (hasTexture && textureID) {
        shader.setBool("useTexture", true);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureID);
        shader.setSampler("diffuseMap", 0);
    }
    else {
        shader.setBool("useTexture", false);
        shader.setVec3("objectColor", color);
    }

    //Special case: mark the Sun as emissive
    bool sunFlag = (parent == nullptr && radius > 1.5f);
    shader.setBool("isSun", sunFlag);

    sphere.draw();

    // Reset after drawing (optional safety)
    shader.setBool("isSun", false);
    glBindTexture(GL_TEXTURE_2D, 0);
}

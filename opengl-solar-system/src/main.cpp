#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

#include "Shader.h"
#include "MeshSphere.h"
#include "CelestialBody.h"

#include <vector>
#include <memory>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// --- Camera globals / helper ---
glm::vec3 cameraPos = glm::vec3(0.0f, 30.0f, 40.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, -0.5f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

float lastX = 500.0f, lastY = 350.0f;
bool firstMouse = true;
float yaw = -90.0f;
float pitch = -20.0f;
float fov = 45.0f;

bool captureMouse = true;

// timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// camera modes
enum CameraMode { FREELOOK = 0, ORBIT, CLOSEUP };
CameraMode camMode = ORBIT;
float orbitDistance = 40.0f;
glm::vec3 orbitTarget = glm::vec3(0.0f);
int closeupIndex = 0;

// Input callbacks
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window, std::vector<CelestialBody*>& bodies);

// === Texture Loader ===
unsigned int loadTexture(const char* path) {
    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrChannels;
    unsigned char* data = stbi_load(path, &width, &height, &nrChannels, 0);
    if (data) {
        GLenum format = (nrChannels == 3) ? GL_RGB : GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format,
            GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else {
        std::cerr << "Failed to load texture: " << path << std::endl;
        stbi_image_free(data);
    }
    return textureID;
}

int main() {
    // Init GLFW
    if (!glfwInit()) { std::cerr << "Failed to init GLFW\n"; return -1; }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    const int WIN_W = 1000, WIN_H = 700;
    GLFWwindow* window = glfwCreateWindow(WIN_W, WIN_H, "3D Solar System", NULL, NULL);
    if (!window) { std::cerr << "Failed to create GLFW window\n"; glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) { std::cerr << "Failed to init GLEW\n"; return -1; }

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glEnable(GL_DEPTH_TEST);

    // Build shaders and geometry
    Shader shader("shaders/phong.vs", "shaders/phong.fs");
    MeshSphere sphere; sphere.build(48, 24);

    // === Load Textures ===
    unsigned int earthTex = loadTexture("textures/earth.jpg");
    unsigned int moonTex = loadTexture("textures/moon.jpg");
    unsigned int marsTex = loadTexture("textures/mars.jpg");
    unsigned int jupiterTex = loadTexture("textures/jupiter.jpg");
    unsigned int starsTex = loadTexture("textures/stars.jpg");
    unsigned int mercuryTex = loadTexture("textures/mercury.jpg");
    unsigned int venusTex = loadTexture("textures/venus.jpg");
    unsigned int ganymedeTex = loadTexture("textures/moon.jpg");
    unsigned int sunTex = loadTexture("textures/sun.jpg");


    // === Create celestial bodies ===
    auto sun = std::make_unique<CelestialBody>();
    sun->radius = 2.0f; sun->selfRotateSpeed = 0.05f; sun->shininess = 8.0f;
    sun->textureID = sunTex; sun->hasTexture = true;

    auto earth = std::make_unique<CelestialBody>();
    earth->radius = 0.55f; earth->orbitRadius = 7.0f; earth->orbitSpeed = 0.25f;
    earth->selfRotateSpeed = 0.4f; earth->shininess = 32.0f; earth->parent = sun.get();
    earth->textureID = earthTex; earth->hasTexture = true;

    auto moon = std::make_unique<CelestialBody>();
    moon->radius = 0.15f; moon->orbitRadius = 1.8f; moon->orbitSpeed = 1.5f;
    moon->selfRotateSpeed = 0.2f; moon->shininess = 4.0f; moon->parent = earth.get();
    moon->textureID = moonTex; moon->hasTexture = true;

    auto mars = std::make_unique<CelestialBody>();
    mars->radius = 0.45f; mars->orbitRadius = 9.0f; mars->orbitSpeed = 0.2f;
    mars->selfRotateSpeed = 0.3f; mars->shininess = 12.0f; mars->parent = sun.get();
    mars->textureID = marsTex; mars->hasTexture = true;

    auto jupiter = std::make_unique<CelestialBody>();
    jupiter->radius = 1.2f; jupiter->orbitRadius = 12.0f; jupiter->orbitSpeed = 0.1f;
    jupiter->selfRotateSpeed = 0.5f; jupiter->shininess = 6.0f; jupiter->parent = sun.get();
    jupiter->textureID = jupiterTex; jupiter->hasTexture = true;

    auto mercury = std::make_unique<CelestialBody>();
    mercury->radius = 0.3f; mercury->orbitRadius = 4.0f; mercury->orbitSpeed = 0.5f;
    mercury->selfRotateSpeed = 0.2f; mercury->shininess = 16.0f; mercury->parent = sun.get();
    mercury->textureID = mercuryTex; mercury->hasTexture = true;

    auto venus = std::make_unique<CelestialBody>();
    venus->radius = 0.5f; venus->orbitRadius = 5.5f; venus->orbitSpeed = 0.3f;
    venus->selfRotateSpeed = 0.05f; venus->shininess = 8.0f; venus->parent = sun.get();
    venus->textureID = venusTex; venus->hasTexture = true;

    auto ganymede = std::make_unique<CelestialBody>();
    ganymede->radius = 0.2f; ganymede->orbitRadius = 1.8f; ganymede->orbitSpeed = 0.8f;
    ganymede->selfRotateSpeed = 0.4f; ganymede->shininess = 8.0f; ganymede->parent = jupiter.get();
    ganymede->textureID = ganymedeTex; ganymede->hasTexture = true;

    std::vector<std::unique_ptr<CelestialBody>> owned;
    owned.push_back(std::move(sun)); owned.push_back(std::move(mercury));
    owned.push_back(std::move(venus)); owned.push_back(std::move(earth));
    owned.push_back(std::move(moon)); owned.push_back(std::move(mars));
    owned.push_back(std::move(jupiter)); owned.push_back(std::move(ganymede));

    std::vector<CelestialBody*> bodies; bodies.reserve(owned.size());
    for (auto& p : owned) bodies.push_back(p.get());

    double xpos, ypos; glfwGetCursorPos(window, &xpos, &ypos);
    lastX = (float)xpos; lastY = (float)ypos;

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        processInput(window, bodies);

        for (auto b : bodies) b->update(currentFrame);

        glm::mat4 view;
        if (camMode == FREELOOK) {
            view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        }
        else if (camMode == ORBIT) {
            static float orbitAngle = 0.0f;
            orbitAngle += deltaTime * 0.1f;
            float x = sin(orbitAngle) * orbitDistance;
            float z = cos(orbitAngle) * orbitDistance;
            glm::vec3 pos = glm::vec3(x, orbitDistance * 0.6f, z);
            view = glm::lookAt(pos, orbitTarget, { 0,1,0 });
            cameraPos = pos;
        }
        else { // CLOSEUP
            if (closeupIndex >= 0 && closeupIndex < (int)bodies.size()) {
                glm::vec3 targetPos = glm::vec3(bodies[closeupIndex]->model[3]);
                glm::vec3 pos = targetPos + glm::vec3(
                    0.0f,
                    bodies[closeupIndex]->radius * 5.0f,
                    bodies[closeupIndex]->radius * 10.0f
                );
                view = glm::lookAt(pos, targetPos, { 0,1,0 });
                cameraPos = pos;
            }
            else {
                view = glm::lookAt(cameraPos, { 0,0,0 }, cameraUp);
            }
        }

        glm::mat4 projection = glm::perspective(
            glm::radians(fov),
            (float)WIN_W / (float)WIN_H,
            0.1f, 500.0f
        );

        // Clear screen with black background
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        shader.setVec3("lightPos", { 0,0,0 });
        shader.setVec3("viewPos", cameraPos);

        // Draw planets
        for (auto b : bodies) {
            b->draw(shader, sphere);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

// === Input & callback implementations ===
void processInput(GLFWwindow* window, std::vector<CelestialBody*>& bodies) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    static bool mWasPressed = false;
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS) {
        if (!mWasPressed) {
            captureMouse = !captureMouse;
            glfwSetInputMode(window, GLFW_CURSOR, captureMouse ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
            firstMouse = true;
        }
        mWasPressed = true;
    }
    else mWasPressed = false;

    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) camMode = FREELOOK;
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) camMode = ORBIT;
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) camMode = CLOSEUP;

    static bool cWasPressed = false;
    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
        if (!cWasPressed) {
            closeupIndex = (closeupIndex + 1) % (int)bodies.size();
        }
        cWasPressed = true;
    }
    else cWasPressed = false;

    if (camMode == FREELOOK) {
        float cameraSpeed = 20.0f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) cameraPos += cameraSpeed * cameraFront;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) cameraPos -= cameraSpeed * cameraFront;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) cameraPos += cameraUp * cameraSpeed;
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) cameraPos -= cameraUp * cameraSpeed;
    }

    if (glfwGetKey(window, GLFW_KEY_KP_ADD) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_EQUAL) == GLFW_PRESS) {
        orbitDistance = std::max(5.0f, orbitDistance - 20.0f * deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_KP_SUBTRACT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_MINUS) == GLFW_PRESS) {
        orbitDistance = std::min(150.0f, orbitDistance + 20.0f * deltaTime);
    }
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (!captureMouse) return;

    if (firstMouse) {
        lastX = (float)xpos;
        lastY = (float)ypos;
        firstMouse = false;
    }

    float xoffset = (float)xpos - lastX;
    float yoffset = lastY - (float)ypos;
    lastX = (float)xpos;
    lastY = (float)ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;
    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    fov -= (float)yoffset;
    if (fov < 20.0f) fov = 20.0f;
    if (fov > 90.0f) fov = 90.0f;
}

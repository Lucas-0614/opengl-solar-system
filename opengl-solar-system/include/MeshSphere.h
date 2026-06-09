#pragma once
#include <GL/glew.h>

class MeshSphere {
public:
    unsigned int VAO = 0, VBO = 0, EBO = 0;
    int indexCount = 0;

    ~MeshSphere();  

    void build(int sectorCount, int stackCount);
    void draw() const;
};

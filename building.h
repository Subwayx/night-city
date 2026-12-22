#pragma once
#define GL_SILENCE_DEPRECATION
#include <GLFW/glfw3.h>

class Building {
public:
    float x, z, width, height, depth;
    float r, g, b;
    Building();
    Building(float x, float z, float width, float height, float depth, float r, float g, float b);
    void draw();
private:
    void drawFace(float x1,float y1,float z1, float x2,float y2,float z2,
                  float x3,float y3,float z3, float x4,float y4,float z4,
                  float nx,float ny,float nz);
    void drawWindows();
};

#pragma once
#define GL_SILENCE_DEPRECATION
#include <GLFW/glfw3.h>
class StreetLight {
public:
    float x, z;
    StreetLight();
    StreetLight(float x, float z);
    void draw();
private:
    void drawBox(float x1,float x2,float y1,float y2,float z1,float z2);
};

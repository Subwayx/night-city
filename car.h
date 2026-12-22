#pragma once
#define GL_SILENCE_DEPRECATION
#include <GLFW/glfw3.h>
class Car {
public:
    float x, z, speed, r, g, b;
    Car();
    Car(float x, float z, float speed, float r, float g, float b);
    void update();
    void draw();
private:
    void drawBox(float x1,float x2,float y1,float y2,float z1,float z2);
};

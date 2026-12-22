#include <cmath>
#include "streetlight.h"
StreetLight::StreetLight(){x=0;z=0;}
StreetLight::StreetLight(float x,float z){this->x=x;this->z=z;}
void StreetLight::drawBox(float x1,float x2,float y1,float y2,float z1,float z2){
    glBegin(GL_QUADS);
    glVertex3f(x1,y1,z2);glVertex3f(x2,y1,z2);glVertex3f(x2,y2,z2);glVertex3f(x1,y2,z2);
    glVertex3f(x1,y1,z1);glVertex3f(x1,y2,z1);glVertex3f(x2,y2,z1);glVertex3f(x2,y1,z1);
    glVertex3f(x1,y2,z1);glVertex3f(x1,y2,z2);glVertex3f(x2,y2,z2);glVertex3f(x2,y2,z1);
    glVertex3f(x1,y1,z1);glVertex3f(x2,y1,z1);glVertex3f(x2,y1,z2);glVertex3f(x1,y1,z2);
    glVertex3f(x1,y1,z1);glVertex3f(x1,y1,z2);glVertex3f(x1,y2,z2);glVertex3f(x1,y2,z1);
    glVertex3f(x2,y1,z1);glVertex3f(x2,y2,z1);glVertex3f(x2,y2,z2);glVertex3f(x2,y1,z2);
    glEnd();
}
void StreetLight::draw(){
    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(x,0,z);
    // Pole
    glColor3f(0.35f,0.35f,0.38f);
    drawBox(-0.04f,0.04f, 0.0f,3.2f, -0.04f,0.04f);
    // Arm
    drawBox(0.0f,0.45f, 3.1f,3.2f, -0.04f,0.04f);
    // Lamp housing
    glColor3f(0.25f,0.25f,0.25f);
    drawBox(0.33f,0.55f, 3.0f,3.22f, -0.07f,0.07f);
    // Glow layers (large to small)
    glPointSize(28.0f);
    glColor4f(1.0f,0.7f,0.15f,0.15f);
    glBegin(GL_POINTS); glVertex3f(0.44f,3.11f,0); glEnd();
    glPointSize(16.0f);
    glColor3f(1.0f,0.75f,0.2f);
    glBegin(GL_POINTS); glVertex3f(0.44f,3.11f,0); glEnd();
    glPointSize(7.0f);
    glColor3f(1.0f,1.0f,0.85f);
    glBegin(GL_POINTS); glVertex3f(0.44f,3.11f,0); glEnd();
    // Ground pool of light
    glColor4f(1.0f,0.8f,0.3f,0.08f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.44f,0.01f,0);
    for(int i=0;i<=24;i++){
        float a=i*3.14159f*2/24;
        glVertex3f(0.44f+cosf(a)*1.8f,0.01f,sinf(a)*1.8f);
    }
    glEnd();
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

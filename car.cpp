#include "car.h"
Car::Car(){x=0;z=0;speed=0.05f;r=1;g=0;b=0;}
Car::Car(float x,float z,float speed,float r,float g,float b){
    this->x=x;this->z=z;this->speed=speed;this->r=r;this->g=g;this->b=b;
}
void Car::drawBox(float x1,float x2,float y1,float y2,float z1,float z2){
    glBegin(GL_QUADS);
    glVertex3f(x1,y1,z2);glVertex3f(x2,y1,z2);glVertex3f(x2,y2,z2);glVertex3f(x1,y2,z2);
    glVertex3f(x1,y1,z1);glVertex3f(x1,y2,z1);glVertex3f(x2,y2,z1);glVertex3f(x2,y1,z1);
    glVertex3f(x1,y2,z1);glVertex3f(x1,y2,z2);glVertex3f(x2,y2,z2);glVertex3f(x2,y2,z1);
    glVertex3f(x1,y1,z1);glVertex3f(x2,y1,z1);glVertex3f(x2,y1,z2);glVertex3f(x1,y1,z2);
    glVertex3f(x1,y1,z1);glVertex3f(x1,y1,z2);glVertex3f(x1,y2,z2);glVertex3f(x1,y2,z1);
    glVertex3f(x2,y1,z1);glVertex3f(x2,y2,z1);glVertex3f(x2,y2,z2);glVertex3f(x2,y1,z2);
    glEnd();
}
void Car::update(){
    x += speed;
    if(speed>0 && x> 32.0f) x=-32.0f;
    if(speed<0 && x<-32.0f) x= 32.0f;
}
void Car::draw(){
    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(x,0,z);
    // Body
    glColor3f(r,g,b);
    drawBox(-0.7f,0.7f, 0.0f,0.32f, -0.28f,0.28f);
    // Roof
    glColor3f(r*0.75f,g*0.75f,b*0.75f);
    drawBox(-0.35f,0.35f, 0.32f,0.58f, -0.24f,0.24f);
    // Headlights
    glColor3f(1.0f,1.0f,0.85f);
    drawBox(0.62f,0.72f, 0.06f,0.22f, -0.22f,-0.10f);
    drawBox(0.62f,0.72f, 0.06f,0.22f,  0.10f, 0.22f);
    // Tail lights
    glColor3f(0.9f,0.05f,0.05f);
    drawBox(-0.72f,-0.62f, 0.06f,0.22f, -0.22f,-0.10f);
    drawBox(-0.72f,-0.62f, 0.06f,0.22f,  0.10f, 0.22f);
    // Headlight glow
    glPointSize(6.0f);
    glColor3f(1.0f,1.0f,0.7f);
    glBegin(GL_POINTS);
    glVertex3f(0.73f,0.14f,-0.16f);
    glVertex3f(0.73f,0.14f, 0.16f);
    glEnd();
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

#include "building.h"
#include <cmath>

Building::Building() { x=0;z=0;width=1;height=2;depth=1;r=0.15f;g=0.18f;b=0.25f; }
Building::Building(float x,float z,float w,float h,float d,float r,float g,float b){
    this->x=x;this->z=z;width=w;height=h;depth=d;this->r=r;this->g=g;this->b=b;
}

void Building::drawFace(float x1,float y1,float z1,float x2,float y2,float z2,
                         float x3,float y3,float z3,float x4,float y4,float z4,
                         float nx,float ny,float nz){
    glNormal3f(nx,ny,nz);
    glBegin(GL_QUADS);
    glVertex3f(x1,y1,z1);glVertex3f(x2,y2,z2);
    glVertex3f(x3,y3,z3);glVertex3f(x4,y4,z4);
    glEnd();
}

void Building::drawWindows(){
    float hw=width/2.0f, hd=depth/2.0f;
    float ww=0.09f, wh=0.13f, gap=0.26f;
    glDisable(GL_LIGHTING);
    for(float wy=0.35f; wy<height-0.2f; wy+=gap){
        for(float wx=-hw+0.15f; wx<hw-0.05f; wx+=gap){
            int seed=(int)(wx*17+wy*13+x*7+z*11);
            bool lit=(seed%4 != 0);
            float off=0.012f;
            if(lit) glColor3f(1.0f,0.92f,0.55f);
            else    glColor3f(0.04f,0.04f,0.06f);
            // Front windows
            glBegin(GL_QUADS);
            glVertex3f(wx,wy,hd+off);glVertex3f(wx+ww,wy,hd+off);
            glVertex3f(wx+ww,wy+wh,hd+off);glVertex3f(wx,wy+wh,hd+off);
            glEnd();
            // Right windows
            glBegin(GL_QUADS);
            glVertex3f(hw+off,wy,-(hd-0.15f));glVertex3f(hw+off,wy,-(hd-0.15f)+ww);
            glVertex3f(hw+off,wy+wh,-(hd-0.15f)+ww);glVertex3f(hw+off,wy+wh,-(hd-0.15f));
            glEnd();
        }
    }
    glEnable(GL_LIGHTING);
}

void Building::draw(){
    glPushMatrix();
    glTranslatef(x,0,z);
    float hw=width/2.0f, hd=depth/2.0f;
    // Front
    glColor3f(r*1.3f,g*1.3f,b*1.5f);
    drawFace(-hw,0,hd, hw,0,hd, hw,height,hd, -hw,height,hd, 0,0,1);
    // Back
    glColor3f(r*0.7f,g*0.7f,b*0.8f);
    drawFace(hw,0,-hd,-hw,0,-hd,-hw,height,-hd,hw,height,-hd, 0,0,-1);
    // Left
    glColor3f(r*0.6f,g*0.6f,b*0.7f);
    drawFace(-hw,0,-hd,-hw,0,hd,-hw,height,hd,-hw,height,-hd, -1,0,0);
    // Right
    glColor3f(r*0.9f,g*0.9f,b*1.1f);
    drawFace(hw,0,hd,hw,0,-hd,hw,height,-hd,hw,height,hd, 1,0,0);
    // Top
    glColor3f(r*0.3f,g*0.3f,b*0.4f);
    drawFace(-hw,height,-hd,-hw,height,hd,hw,height,hd,hw,height,-hd, 0,1,0);
    drawWindows();
    glPopMatrix();
}

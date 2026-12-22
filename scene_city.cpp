/*
 * 3D Night City - Professional Version
 * Computer Graphics Project
 * Zhejiang University of Technology
 *
 * Features: Moon, stars, glowing windows, cars with headlights,
 *           street lights, cinematic camera animation
 *
 * ESC = quit
 */

#define GL_SILENCE_DEPRECATION
#include <GLFW/glfw3.h>
#include <cmath>
#include <iostream>
#include <cstdlib>
#include "building.h"
#include "car.h"
#include "streetlight.h"

const int WIDTH  = 900;
const int HEIGHT = 650;

float animTime = 0.0f;
float camX=0, camY=2, camZ=12;
float yaw=180, pitch=0;

Building    buildings[28];
Car         cars[8];
StreetLight lights[12];

// Stars
struct Star { float x,y,z; float brightness; };
Star stars[200];

// ─────────────────────────────────────────
// Draw sky dome (gradient from dark blue to black at top)
// ─────────────────────────────────────────
void drawSky() {
    glDisable(GL_LIGHTING);
    glDepthMask(GL_FALSE);

    // Sky box - large quad behind everything
    // Bottom of sky (dark blue-purple)
    // Top of sky (near black)
    glBegin(GL_QUADS);
        glColor3f(0.02f, 0.04f, 0.12f);  // horizon - dark blue
        glVertex3f(-80, 0,   -80);
        glVertex3f( 80, 0,   -80);
        glVertex3f( 80, 0,    80);
        glVertex3f(-80, 0,    80);

        glColor3f(0.01f,0.01f,0.06f);    // mid sky
        glVertex3f(-80, 20,  -80);
        glVertex3f( 80, 20,  -80);
        glColor3f(0.0f,0.0f,0.03f);      // top - almost black
        glVertex3f( 80, 80,  -80);
        glVertex3f(-80, 80,  -80);
    glEnd();

    // Draw sky as gradient panels
    for(int i=0;i<4;i++){
        float ang = i * 90.0f * 3.14159f/180.0f;
        float nx1 = cosf(ang)*80, nz1 = sinf(ang)*80;
        float nx2 = cosf(ang+1.5708f)*80, nz2 = sinf(ang+1.5708f)*80;
        glBegin(GL_QUADS);
            glColor3f(0.02f,0.04f,0.12f);
            glVertex3f(nx1,  0, nz1);
            glVertex3f(nx2,  0, nz2);
            glColor3f(0.0f,0.0f,0.03f);
            glVertex3f(nx2, 80, nz2);
            glVertex3f(nx1, 80, nz1);
        glEnd();
    }

    glDepthMask(GL_TRUE);
    glEnable(GL_LIGHTING);
}

// ─────────────────────────────────────────
// Draw stars
// ─────────────────────────────────────────
void drawStars() {
    glDisable(GL_LIGHTING);
    glDepthMask(GL_FALSE);
    for(int i=0;i<200;i++){
        float twinkle = 0.7f + 0.3f * sinf(animTime*2.5f + i*0.7f);
        float b = stars[i].brightness * twinkle;
        glPointSize(stars[i].brightness > 0.85f ? 2.5f : 1.5f);
        glColor3f(b, b, b*1.05f);
        glBegin(GL_POINTS);
        glVertex3f(stars[i].x, stars[i].y, stars[i].z);
        glEnd();
    }
    glDepthMask(GL_TRUE);
    glEnable(GL_LIGHTING);
}

// ─────────────────────────────────────────
// Draw moon
// ─────────────────────────────────────────
void drawMoon() {
    glDisable(GL_LIGHTING);
    glDepthMask(GL_FALSE);

    float mx = 25.0f, my = 38.0f, mz = -60.0f;
    float radius = 3.5f;
    int   segs   = 32;

    // Outer glow (large faint circle)
    glColor4f(0.9f,0.9f,0.7f,0.06f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(mx,my,mz);
    for(int i=0;i<=segs;i++){
        float a=i*2*3.14159f/segs;
        glVertex3f(mx+cosf(a)*radius*2.5f, my+sinf(a)*radius*2.5f, mz);
    }
    glEnd();

    // Mid glow
    glColor4f(0.95f,0.95f,0.75f,0.15f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(mx,my,mz);
    for(int i=0;i<=segs;i++){
        float a=i*2*3.14159f/segs;
        glVertex3f(mx+cosf(a)*radius*1.6f, my+sinf(a)*radius*1.6f, mz);
    }
    glEnd();

    // Moon body (bright white-yellow)
    glColor3f(0.97f, 0.97f, 0.88f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(mx,my,mz);
    for(int i=0;i<=segs;i++){
        float a=i*2*3.14159f/segs;
        glVertex3f(mx+cosf(a)*radius, my+sinf(a)*radius, mz);
    }
    glEnd();

    // Moon craters (darker circles)
    glColor3f(0.82f,0.82f,0.75f);
    // Crater 1
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(mx+0.8f, my+0.5f, mz+0.01f);
    for(int i=0;i<=16;i++){
        float a=i*2*3.14159f/16;
        glVertex3f(mx+0.8f+cosf(a)*0.6f, my+0.5f+sinf(a)*0.6f, mz+0.01f);
    }
    glEnd();
    // Crater 2
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(mx-1.0f, my-0.8f, mz+0.01f);
    for(int i=0;i<=16;i++){
        float a=i*2*3.14159f/16;
        glVertex3f(mx-1.0f+cosf(a)*0.4f, my-0.8f+sinf(a)*0.4f, mz+0.01f);
    }
    glEnd();

    glDepthMask(GL_TRUE);
    glEnable(GL_LIGHTING);
}

// ─────────────────────────────────────────
// Draw ground
// ─────────────────────────────────────────
void drawGround() {
    glDisable(GL_LIGHTING);

    // Far ground (dark)
    glColor3f(0.06f,0.06f,0.07f);
    glBegin(GL_QUADS);
    glVertex3f(-50,0,-50); glVertex3f(50,0,-50);
    glVertex3f(50,0,50);   glVertex3f(-50,0,50);
    glEnd();

    // Sidewalk left
    glColor3f(0.14f,0.14f,0.16f);
    glBegin(GL_QUADS);
    glVertex3f(-7,0,-35); glVertex3f(-3,0,-35);
    glVertex3f(-3,0, 35); glVertex3f(-7,0, 35);
    glEnd();

    // Sidewalk right
    glBegin(GL_QUADS);
    glVertex3f(3,0,-35); glVertex3f(7,0,-35);
    glVertex3f(7,0, 35); glVertex3f(3,0, 35);
    glEnd();

    // Road (darkest)
    glColor3f(0.10f,0.10f,0.11f);
    glBegin(GL_QUADS);
    glVertex3f(-3,0,-35); glVertex3f(3,0,-35);
    glVertex3f(3,0, 35);  glVertex3f(-3,0, 35);
    glEnd();

    // Road line markings (white dashes)
    glColor3f(0.75f,0.75f,0.75f);
    for(float z=-32;z<32;z+=3.5f){
        glBegin(GL_QUADS);
        glVertex3f(-0.07f,0.02f,z);   glVertex3f(0.07f,0.02f,z);
        glVertex3f(0.07f,0.02f,z+2);  glVertex3f(-0.07f,0.02f,z+2);
        glEnd();
    }

    // Yellow centre line
    glColor3f(0.9f,0.75f,0.0f);
    glBegin(GL_QUADS);
    glVertex3f(-0.035f,0.02f,-35); glVertex3f(0.035f,0.02f,-35);
    glVertex3f(0.035f,0.02f, 35);  glVertex3f(-0.035f,0.02f, 35);
    glEnd();

    glEnable(GL_LIGHTING);
}

// ─────────────────────────────────────────
// Setup city objects
// ─────────────────────────────────────────
void setupCity() {
    // Seed stars
    srand(42);
    for(int i=0;i<200;i++){
        float a  = (float)rand()/RAND_MAX * 2*3.14159f;
        float el = (float)rand()/RAND_MAX * 0.8f + 0.1f; // elevation 0.1-0.9
        float r  = 55.0f;
        stars[i].x = cosf(a)*cosf(el)*r;
        stars[i].y = sinf(el)*r;
        stars[i].z = sinf(a)*cosf(el)*r;
        stars[i].brightness = 0.5f + (float)rand()/RAND_MAX * 0.5f;
    }

    // Left side buildings (x = -5.5)
    buildings[0]  = Building(-5.5f,-10.0f, 2.0f, 6.5f,2.0f, 0.13f,0.16f,0.22f);
    buildings[1]  = Building(-5.5f, -6.0f, 1.8f, 4.5f,1.8f, 0.16f,0.14f,0.20f);
    buildings[2]  = Building(-5.5f, -2.0f, 2.0f, 9.0f,2.0f, 0.11f,0.14f,0.19f);
    buildings[3]  = Building(-5.5f,  2.0f, 1.8f, 5.5f,1.8f, 0.18f,0.16f,0.14f);
    buildings[4]  = Building(-5.5f,  6.0f, 2.0f, 7.5f,2.0f, 0.13f,0.13f,0.21f);
    buildings[5]  = Building(-5.5f, 10.0f, 1.8f, 5.0f,1.8f, 0.17f,0.19f,0.17f);
    buildings[6]  = Building(-5.5f, 14.0f, 2.0f, 6.0f,2.0f, 0.14f,0.15f,0.20f);

    // Right side buildings (x = +5.5)
    buildings[7]  = Building( 5.5f,-10.0f, 2.0f, 7.0f,2.0f, 0.18f,0.16f,0.14f);
    buildings[8]  = Building( 5.5f, -6.0f, 1.8f, 5.0f,1.8f, 0.13f,0.17f,0.22f);
    buildings[9]  = Building( 5.5f, -2.0f, 2.0f,10.0f,2.0f, 0.16f,0.13f,0.18f);
    buildings[10] = Building( 5.5f,  2.0f, 1.8f, 4.5f,1.8f, 0.11f,0.17f,0.20f);
    buildings[11] = Building( 5.5f,  6.0f, 2.0f, 6.5f,2.0f, 0.19f,0.14f,0.14f);
    buildings[12] = Building( 5.5f, 10.0f, 1.8f, 8.0f,1.8f, 0.13f,0.19f,0.17f);
    buildings[13] = Building( 5.5f, 14.0f, 2.0f, 5.5f,2.0f, 0.16f,0.16f,0.22f);

    // Background left (x = -10)
    buildings[14] = Building(-10.5f,-8.0f, 2.5f,11.0f,2.5f, 0.09f,0.11f,0.14f);
    buildings[15] = Building(-10.5f, 0.0f, 2.5f,14.0f,2.5f, 0.10f,0.09f,0.13f);
    buildings[16] = Building(-10.5f, 8.0f, 2.5f,10.0f,2.5f, 0.09f,0.12f,0.11f);
    buildings[17] = Building(-10.5f,16.0f, 2.5f, 9.0f,2.5f, 0.11f,0.09f,0.12f);

    // Background right (x = +10)
    buildings[18] = Building( 10.5f,-8.0f, 2.5f,12.0f,2.5f, 0.10f,0.11f,0.09f);
    buildings[19] = Building( 10.5f, 0.0f, 2.5f,15.0f,2.5f, 0.09f,0.09f,0.14f);
    buildings[20] = Building( 10.5f, 8.0f, 2.5f,11.0f,2.5f, 0.12f,0.09f,0.11f);
    buildings[21] = Building( 10.5f,16.0f, 2.5f, 8.0f,2.5f, 0.10f,0.12f,0.10f);

    // Very far background (x = ±16)
    buildings[22] = Building(-16.0f,-4.0f, 3.0f,16.0f,3.0f, 0.07f,0.08f,0.11f);
    buildings[23] = Building(-16.0f, 6.0f, 3.0f,18.0f,3.0f, 0.08f,0.07f,0.10f);
    buildings[24] = Building( 16.0f,-4.0f, 3.0f,14.0f,3.0f, 0.07f,0.09f,0.08f);
    buildings[25] = Building( 16.0f, 6.0f, 3.0f,20.0f,3.0f, 0.08f,0.07f,0.11f);
    buildings[26] = Building(-20.0f, 0.0f, 3.5f,22.0f,3.5f, 0.06f,0.07f,0.09f);
    buildings[27] = Building( 20.0f, 0.0f, 3.5f,19.0f,3.5f, 0.07f,0.06f,0.10f);

    // Cars
    cars[0] = Car(-25.0f,  1.4f,  0.09f, 0.75f,0.08f,0.08f);
    cars[1] = Car(-12.0f,  1.4f,  0.07f, 0.08f,0.25f,0.75f);
    cars[2] = Car(  3.0f,  1.4f,  0.11f, 0.75f,0.75f,0.08f);
    cars[3] = Car( 18.0f,  1.4f,  0.06f, 0.55f,0.08f,0.55f);
    cars[4] = Car( 20.0f, -1.4f, -0.08f, 0.08f,0.65f,0.18f);
    cars[5] = Car(  5.0f, -1.4f, -0.10f, 0.80f,0.45f,0.08f);
    cars[6] = Car(-10.0f, -1.4f, -0.06f, 0.25f,0.45f,0.80f);
    cars[7] = Car(-22.0f, -1.4f, -0.07f, 0.70f,0.70f,0.70f);

    // Street lights
    lights[0]  = StreetLight(-3.2f,-12.0f);
    lights[1]  = StreetLight(-3.2f, -6.0f);
    lights[2]  = StreetLight(-3.2f,  0.0f);
    lights[3]  = StreetLight(-3.2f,  6.0f);
    lights[4]  = StreetLight(-3.2f, 12.0f);
    lights[5]  = StreetLight(-3.2f, 18.0f);
    lights[6]  = StreetLight( 3.2f,-12.0f);
    lights[7]  = StreetLight( 3.2f, -6.0f);
    lights[8]  = StreetLight( 3.2f,  0.0f);
    lights[9]  = StreetLight( 3.2f,  6.0f);
    lights[10] = StreetLight( 3.2f, 12.0f);
    lights[11] = StreetLight( 3.2f, 18.0f);
}

// ─────────────────────────────────────────
// Cinematic camera
// ─────────────────────────────────────────
void animateCamera() {
    animTime += 0.0025f;
    float t = animTime;

    if(t < 6.0f){
        float p=t/6.0f;
        camX=0; camY=2.0f; camZ=14.0f-p*26.0f;
        yaw=180; pitch=0;
    } else if(t < 11.0f){
        float p=(t-6.0f)/5.0f;
        camX=-p*2.0f; camY=2.0f; camZ=-12.0f-p*4.0f;
        yaw=180-p*50.0f; pitch=0;
    } else if(t < 17.0f){
        float p=(t-11.0f)/6.0f;
        camX=-2.0f; camY=2.0f+p*12.0f; camZ=-16.0f;
        yaw=130+p*40.0f; pitch=-p*30.0f;
    } else if(t < 25.0f){
        float p=(t-17.0f)/8.0f;
        float a=p*2*3.14159f;
        camX=sinf(a)*15.0f; camY=14.0f; camZ=cosf(a)*15.0f;
        yaw=-a*180/3.14159f+180; pitch=-22.0f;
    } else if(t < 31.0f){
        float p=(t-25.0f)/6.0f;
        camX=0; camY=14.0f-p*12.0f; camZ=14.0f;
        yaw=180; pitch=-22.0f+p*22.0f;
    } else if(t < 38.0f){
        float p=(t-31.0f)/7.0f;
        camX=-6.0f; camY=1.0f; camZ=10.0f-p*20.0f;
        yaw=95; pitch=0;
    } else if(t < 44.0f){
        float p=(t-38.0f)/6.0f;
        camX=-3.0f; camY=0.6f; camZ=-5.0f;
        yaw=90; pitch=p*55.0f;
    } else if(t < 52.0f){
        float p=(t-44.0f)/8.0f;
        camX=0; camY=2.0f; camZ=-14.0f+p*28.0f;
        yaw=0; pitch=0;
    } else {
        animTime=0;
    }
}

// ─────────────────────────────────────────
// Apply camera
// ─────────────────────────────────────────
void applyCamera(){
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    float yr=yaw*3.14159f/180.0f;
    float pr=pitch*3.14159f/180.0f;
    float fx=sinf(yr)*cosf(pr);
    float fy=sinf(pr);
    float fz=-cosf(yr)*cosf(pr);
    float len=sqrtf(fx*fx+fy*fy+fz*fz);
    fx/=len;fy/=len;fz/=len;
    float sx=fy*0-fz*1, sy=fz*0-fx*0, sz=fx*1-fy*0;
    len=sqrtf(sx*sx+sy*sy+sz*sz);
    if(len>0){sx/=len;sy/=len;sz/=len;}
    float ux=sy*fz-sz*fy, uy=sz*fx-sx*fz, uz=sx*fy-sy*fx;
    float m[16]={
        sx,ux,-fx,0, sy,uy,-fy,0, sz,uz,-fz,0,
        -(sx*camX+sy*camY+sz*camZ),
        -(ux*camX+uy*camY+uz*camZ),
         (fx*camX+fy*camY+fz*camZ),1
    };
    glLoadMatrixf(m);
}

// ─────────────────────────────────────────
// Setup projection
// ─────────────────────────────────────────
void setupProjection(){
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float fov=65.0f*3.14159f/180.0f;
    float aspect=(float)WIDTH/(float)HEIGHT;
    float nz=0.1f,fz=150.0f;
    float f=1.0f/tanf(fov/2.0f);
    float p[16]={f/aspect,0,0,0, 0,f,0,0,
        0,0,(fz+nz)/(nz-fz),-1,
        0,0,(2*fz*nz)/(nz-fz),0};
    glLoadMatrixf(p);
}

// ─────────────────────────────────────────
// Setup lighting
// ─────────────────────────────────────────
void setupLighting(){
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE);
    GLfloat amb[]={0.04f,0.04f,0.07f,1};
    GLfloat dif[]={0.20f,0.18f,0.12f,1};
    GLfloat pos[]={5.0f,20.0f,5.0f,1};
    glLightfv(GL_LIGHT0,GL_AMBIENT,amb);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,dif);
    glLightfv(GL_LIGHT0,GL_POSITION,pos);
    GLfloat ga[]={0.02f,0.02f,0.04f,1};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ga);
}

// ─────────────────────────────────────────
// Render
// ─────────────────────────────────────────
void render(GLFWwindow* window){
    glClearColor(0.0f,0.0f,0.02f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

    animateCamera();
    setupProjection();
    applyCamera();

    // Sky, stars, moon (no lighting)
    drawSky();
    drawStars();
    drawMoon();

    setupLighting();
    drawGround();

    for(int i=0;i<28;i++) buildings[i].draw();
    for(int i=0;i<8; i++){ cars[i].update(); cars[i].draw(); }
    for(int i=0;i<12;i++) lights[i].draw();

    glfwSwapBuffers(window);
}

// ─────────────────────────────────────────
// Main
// ─────────────────────────────────────────
int main(){
    if(!glfwInit()){std::cerr<<"GLFW failed\n";return -1;}
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,1);
    GLFWwindow* w=glfwCreateWindow(WIDTH,HEIGHT,"3D Night City",NULL,NULL);
    if(!w){std::cerr<<"Window failed\n";glfwTerminate();return -1;}
    glfwMakeContextCurrent(w);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    setupCity();
    while(!glfwWindowShouldClose(w)){
        if(glfwGetKey(w,GLFW_KEY_ESCAPE)==GLFW_PRESS)
            glfwSetWindowShouldClose(w,true);
        render(w);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}

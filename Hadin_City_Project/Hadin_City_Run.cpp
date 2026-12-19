#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <fstream>
#include <windows.h>
#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>
#define CTRL_COUNT 100
#define MAX_RAINDROPS 600
#define MAX_SPLASHES 200
#define PI 3.1416
#ifndef MOUSE_HANDLER_H
#define MOUSE_HANDLER_H
#endif

bool Hadin = true;
bool Jannat = false;
bool Junayet = false;
bool Hemal = false;

//for day night effect
bool isNight = false; // Start with night view (set to 0 for day view)

//for rain
bool isRaining = false;
float rainTargetYMin = 0.0f;
float rainTargetYMax = 50.0f;
//truck
int triangleAmount = 20;
GLfloat twicePi = 2.0f * PI;

//for Lightning effect
bool lightningActive = false;
bool lightningActive2 = false;
float boltX = 50.0f, boltY = 90.0f;

//for cloud
float cloudX1 = 0.0f;
float cloudX2 = 30.0f;
float cloudX3 = 60.0f;
float cloudSpeed = 0.04f;
float minCloudSpeed = 0.05f;
float maxCloudSpeed = 0.5f;
float normalCloudSpeed = 0.1f;

//for plane
float planeX = -20.0f;
float planeSpeed = 0.2f;

float planeX2 = 120.0f;
float planeSpeed2 = 0.4f;

//for my boat
float boatX = 25.0f;
float boatSpeed = 0.3f;

//Bus & Car
float carX1 = -30.0f;    // First car start X
float carSpeed1 = 0.5f; // First car speed

float carX2 = 120.0f;    // Second car start X (from right side)
float carSpeed2 = -0.4f; // Second car speed (move left)

float carX3 = -40.0f;
float carSpeed3 = 0.6f;

float carX4 = 150.0f;
float carSpeed4 = -0.5f;

bool nightLight = false;

// Draw circle for tree leafs
void drawCircle(float cx, float cy, float r, int segments) {
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * PI * i / segments;
        float x = r * cosf(angle);
        float y = r * sinf(angle);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

// Draw triangle for tree leafs
void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3) {
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}

// Draw rectangle given two opposite corners
void drawRectangle(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

// Object ID: OBJ1
void drawRiver(float R, float G, float B) {

    glColor3f(R, G, B);  // RGB(65, 105, 225) - Royal Blue
    glBegin(GL_QUADS);             //River
    glVertex2f(0.0, 0.0);
    glVertex2f(100.0, 0.0);
    glVertex2f(100.0, 20.0);
    glVertex2f(0.0, 20.0);
    glEnd();

}

// Object ID: OBJ2
void drawSky(float R, float G, float B) {

    glColor3f(R, G, B);  // RGB(135, 206, 235) - Sky Blue
    glBegin(GL_QUADS);             //River
    glVertex2f(0.0, 50.0);
    glVertex2f(100.0, 50.0);
    glVertex2f(100.0, 90.0);
    glVertex2f(0.0, 90.0);
    glEnd();
}

// Object ID: OBJ4
void drawBorder() {

    int index = 0;
    for (float x = 0.0f; x < 100.0f; x += 3.0f, index++) {

        if (index % 2 == 0) {
            glColor3f(1.0f, 1.0f, 1.0f); // white
        }
        else {
            glColor3f(0.0f, 0.0f, 0.0f); // black
        }

        glBegin(GL_QUADS);
        glVertex2f(x, 20.0f);
        glVertex2f(x + 3.0f, 20.0f);
        glVertex2f(x + 3.0f, 22.0f);
        glVertex2f(x, 22.0f);
        glEnd();
    }


    glColor3f(0.45f, 0.36f, 0.22f);  // mud/soil color for rail border
    glBegin(GL_QUADS);              //rail border base (44-50)
    glVertex2f(0.0, 44.0);
    glVertex2f(100.0, 44.0);
    glVertex2f(100.0, 50.0);
    glVertex2f(0.0, 50.0);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);     // White border for road divider
    glBegin(GL_QUADS);              //road divider
    glVertex2f(0.0, 32.0);
    glVertex2f(100.0, 32.0);
    glVertex2f(100.0, 34.0);
    glVertex2f(0.0, 34.0);
    glEnd();

    for (float x = 5.0f; x < 100.0f; x += 10.0f) {

        // Road signalLine base

        glColor3f(1.0f, 1.0f, 1.0f); // white color
        glBegin(GL_QUADS);
        glVertex2f(x, 38.0f);
        glVertex2f(x + 5.0f, 38.0f);
        glVertex2f(x + 5.0f, 40.0f);
        glVertex2f(x, 40.0f);
        glEnd();

        // optional outline (thin black line)
        glColor3f(0.0f, 0.0f, 0.0f);
        glLineWidth(1.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(x, 38.0f);
        glVertex2f(x + 5.0f, 38.0f);
        glVertex2f(x + 5.0f, 40.0f);
        glVertex2f(x, 40.0f);
        glEnd();
    }

    for (float x = 0.0f; x < 100.0f; x += 10.0f) {

        // Road signalLine base

        glColor3f(1.0f, 1.0f, 1.0f); // white color
        glBegin(GL_QUADS);
        glVertex2f(x, 26.0f);
        glVertex2f(x + 5.0f, 26.0f);
        glVertex2f(x + 5.0f, 28.0f);
        glVertex2f(x, 28.0f);
        glEnd();

        // optional outline (thin black line)
        glColor3f(0.0f, 0.0f, 0.0f);
        glLineWidth(1.0f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(x, 26.0f);
        glVertex2f(x + 5.0f, 26.0f);
        glVertex2f(x + 5.0f, 28.0f);
        glVertex2f(x, 28.0f);
        glEnd();
    }

}

// Object ID: OBJ4
void drawRailPath() {

    for (float x = 0.0f; x < 100.0f; x += 2.0f) {

        // optional outline (thin black line)
        glColor3f(0.0f, 0.0f, 0.0f);
        glLineWidth(1.3f);
        glBegin(GL_LINE_LOOP);
        glVertex2f(x, 46.0f);
        glVertex2f(x + 2.0f, 46.0f);
        glVertex2f(x + 2.0f, 48.0f);
        glVertex2f(x, 48.0f);
        glEnd();

    }
}

// Object ID: OBJ5
void drawTree(float trunkX, float trunkY, float X1, float Y1) {

    // Draw trunk
    glColor3f(0.55f, 0.27f, 0.07f); // Brown
    glBegin(GL_POLYGON);
    glVertex2f(trunkX, trunkY);
    glVertex2f(trunkX + 3.0f, trunkY);
    glVertex2f(X1 + 1.0f, Y1);
    glVertex2f(X1, Y1);
    glEnd();

    // Draw leaves as 3 circles
    glColor3f(0.0f, 0.6f, 0.0f); // Green
    drawCircle(X1 - 4.0f, Y1, 4.0f, 100);         // Left leaf
    drawCircle(X1 + 5.0f, Y1, 4.0f, 100);         // Right leaf
    drawCircle(X1 + 0.5f, Y1 + 3.0f, 4.0f, 100);    // Top leaf
}

// trunkX, trunkY are the bottom-left of the trunk at (45, 50)
void drawTree(float trunkX, float trunkY) {
    // Trunk: width = 1, height = 6 (from 50 to 56)
    glColor3f(0.55f, 0.27f, 0.07f); // Brown
    glBegin(GL_QUADS);
    glVertex2f(trunkX, trunkY);
    glVertex2f(trunkX + 1.0f, trunkY);
    glVertex2f(trunkX + 1.0f, trunkY + 6.0f);
    glVertex2f(trunkX, trunkY + 6.0f);
    glEnd();

    // Draw leaf triangles
    glColor3f(0.6f, 1.0f, 0.6f);     // Light green
    glColor3f(0.6f, 0.9f, 0.2f);    //Yellow-Green
    glColor3f(0.0f, 1.0f, 0.5f);    //Spring Green
    glColor3f(0.75f, 1.0f, 0.0f);   //Lime


    // Triangle 1: relative to trunk
    drawTriangle(trunkX - 1.0f, trunkY + 3.0f,
        trunkX + 2.0f, trunkY + 3.0f,
        trunkX + 0.5f, trunkY + 15.0f);

    // Triangle 2
    drawTriangle(trunkX - 2.0f, trunkY + 4.0f,
        trunkX + 3.0f, trunkY + 4.0f,
        trunkX + 0.5f, trunkY + 12.0f);

    // Triangle 3
    drawTriangle(trunkX - 3.0f, trunkY + 5.0f,
        trunkX + 4.0f, trunkY + 5.0f,
        trunkX + 0.5f, trunkY + 9.0f);
}

// Object ID: OBJ6
void drawBuildingTop(float x1, float y1, float x2, float y2, float R, float G, float B, float BR, float BG, float BB) {

    glColor3f(R, G, B); // Building color
    glBegin(GL_POLYGON);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();

    // Draw Building border
    glColor3f(BR, BG, BB); // Building border
    glBegin(GL_LINE_LOOP);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1);
    glVertex2i(x2, y2);
    glVertex2i(x1, y2);
    glEnd();

    glLineWidth(1.5f);

}

void drawBuilding(float x1, float y1, float x2, float y2, float R, float G, float B, float BR, float BG, float BB) {

    glColor3f(R, G, B); // Building color
    glBegin(GL_POLYGON);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();

    // Draw Building border
    glColor3f(BR, BG, BB); // Building border
    glBegin(GL_LINE_LOOP);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1);
    glVertex2i(x2, y2);
    glVertex2i(x1, y2);
    glEnd();

    glLineWidth(1.5f);

}

void drawSideBuildingTop(float x1, float y1, float x2, float y2, float y3, float R, float G, float B, float BR, float BG, float BB) {

    glColor3f(R, G, B); // Building color
    glBegin(GL_POLYGON);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y3);
    glEnd();

    // Draw Building border
    glColor3f(BR, BG, BB); // Building border
    glBegin(GL_LINE_LOOP);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1);
    glVertex2i(x2, y2);
    glVertex2f(x1, y3);
    glEnd();

    glLineWidth(1.5f);

}

void drawBuildingSide(float x1, float y1, float x2, float y2, float y3, float R, float G, float B, float BR, float BG, float BB) {

    glColor3f(R, G, B); // Building color
    glBegin(GL_POLYGON);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y3);
    glEnd();

    // Draw Building border
    glColor3f(BR, BG, BB); // Building border
    glBegin(GL_LINE_LOOP);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1);
    glVertex2i(x2, y2);
    glVertex2f(x1, y3);
    glEnd();

    glLineWidth(1.5f);

}

void drawWindow(int x, int y, float R, float G, float B, float BR, float BG, float BB) {
    int x1 = x;
    int y1 = y;
    int x2 = x + 2;
    int y2 = y + 2;

    glColor3f(R, G, B); // Window color
    glBegin(GL_POLYGON);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1);
    glVertex2i(x2, y2);
    glVertex2i(x1, y2);
    glEnd();

    // Draw Building border
    glColor3f(BR, BG, BB); // Building border
    glBegin(GL_LINE_LOOP);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1);
    glVertex2i(x2, y2);
    glVertex2i(x1, y2);
    glEnd();

    glLineWidth(1.5f);
}

void drawWindowGrid(int startX, int startY, int rows, int cols, int xSpacing, int ySpacing, float R, float G, float B, float BR, float BG, float BB) {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            int x = startX + col * (2 + xSpacing); // 2 = window width
            int y = startY + row * (2 + ySpacing); // 2 = window height
            drawWindow(x, y, R, G, B, BR, BG, BB);
        }
    }
}

void drawSideWindow(int x, int y, float R, float G, float B, float BR, float BG, float BB) {
    int x1 = x;
    int y1 = y;
    int x2 = x + 2;
    int y2 = y + 2;

    glColor3f(R, G, B); // Window color
    glBegin(GL_POLYGON);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1 + 1);
    glVertex2i(x2, y2 + 1);
    glVertex2i(x1, y2);
    glEnd();

    // Draw Building border
    glColor3f(BR, BG, BB); // Building border
    glBegin(GL_LINE_LOOP);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1 + 1);
    glVertex2i(x2, y2 + 1);
    glVertex2i(x1, y2);
    glEnd();

    glLineWidth(1.5f);

}

void drawSideWindowGrid(int startX, int startY, int rows, int cols, int xSpacing, int ySpacing, float R, float G, float B, float BR, float BG, float BB) {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            int x = startX + col * (2 + xSpacing); // 2 = window width
            int y = startY + row * (2 + ySpacing); // 2 = window height
            drawSideWindow(x, y, R, G, B, BR, BG, BB);
        }
    }
}

void drawDoor1(int x, int y, float R, float G, float B, float BR, float BG, float BB) {
    // Window size is 2 units wide and 2 units tall (from your coords)
    int x1 = x;
    int y1 = y;
    int x2 = x + 2;
    int y2 = y + 3;

    // Draw filled DOOR
    glColor3f(R, G, B);
    glBegin(GL_POLYGON);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1);
    glVertex2i(x2, y2);
    glVertex2i(x1, y2);
    glEnd();

    // Draw Building border
    glColor3f(BR, BG, BB); // Building border
    glBegin(GL_LINE_LOOP);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1);
    glVertex2i(x2, y2);
    glVertex2i(x1, y2);
    glEnd();

    glLineWidth(1.5f);

}

void drawDoorGrid(int startX, int startY, int rows, int cols, int xGap, int yGap, float R, float G, float B, float BR, float BG, float BB) {
    int doorWidth = 2;
    int doorHeight = 3;

    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            int x = startX + col * (doorWidth + xGap);
            int y = startY + row * (doorHeight + yGap);
            drawDoor1(x, y, R, G, B, BR, BG, BB);
        }
    }
}

// Object ID: OBJ7
//all about sky elements
void drawStars() {
    glColor3f(1.0f, 1.0f, 1.0f); // White stars
    srand(42); // Fixed seed for consistent star positions

    for (int i = 0; i < 100; i++) {
        float x = rand() % 100;
        float y = 60 + rand() % 40;
        drawCircle(x, y, 0.2, 100);
    }
}

// Object ID: OBJ8
void drawSun(float x, float y, float radius) {
    // Main sun body
    glColor3f(1.0f, 0.843f, 0.0f); // Gold color
    drawCircle(x, y, radius, 100);

    // Sun glow effect (optional)
    glColor4f(1.0f, 0.843f, 0.0f, 0.3f); // Semi-transparent gold
    drawCircle(x, y, radius * 1.5f, 100);
}

void drawCrescentMoon(float x, float y, float radius) {
    // Full moon base (bright)
    glColor3f(1.0f, 1.0f, 0.8f);  // pale yellow
    drawCircle(x, y, radius, 100);

    // Overlapping circle to form crescent
    glColor3f(0.05f, 0.05f, 0.2f); // night sky color (to "cut" moon)
    drawCircle(x + radius * 0.2f, y + radius * 0.1f, radius * 0.85f, 100);
}

// Object ID: OBJ9
//Animation Function ID: ANM1
void updateClouds(int value) {
    cloudX1 += cloudSpeed;  // Update cloud position based on speed
    cloudX2 -= cloudSpeed;
    cloudX3 += cloudSpeed;

    // Reset cloud positions to create a looping effect
    if (cloudX1 > 110.0f) cloudX1 = -30.0f;
    if (cloudX2 < -20.0f) cloudX2 = 120.0f;
    if (cloudX3 > 110.0f) cloudX3 = -35.0f;

    glutPostRedisplay();  // Request a redraw
    glutTimerFunc(30, updateClouds, 0);  // Recursive call to keep the animation going
}

// Object ID: OBJ11
void drawPlane2(float axis_y) {
    glPushMatrix();
    // Plane will move with planeX2 horizontally, at axis_y vertically
    glTranslatef(planeX2, axis_y, 0.0f);

    // Positive scale so it's not mirrored, Z scale = 1
    glScalef(-16.0f, 30.0f, 1.0f);

    // ================= Plane Body =================
    glBegin(GL_POLYGON);
    glColor3f(0.8f, 0.8f, 0.8f);
    glVertex2f(-0.4214f, 0.2920f);
    glVertex2f(-0.8376f, 0.2912f);
    glVertex2f(-0.9320f, 0.2881f);
    glVertex2f(-0.9289f, 0.2556f);
    glVertex2f(-0.9041f, 0.2378f);
    glVertex2f(-0.8732f, 0.2278f);
    glVertex2f(-0.8453f, 0.2193f);
    glVertex2f(-0.8144f, 0.2108f);
    glVertex2f(-0.7842f, 0.2069f);
    glVertex2f(-0.7440f, 0.2077f);
    glVertex2f(-0.3897f, 0.2092f);
    glVertex2f(-0.3603f, 0.2131f);
    glEnd();

    // ================= Plane Head =================
    glBegin(GL_POLYGON);
    glColor3f(0.8f, 0.8f, 0.8f);
    glVertex2f(-0.4214f, 0.2920f);
    glVertex2f(-0.4044f, 0.2893f);
    glVertex2f(-0.3832f, 0.2803f);
    glVertex2f(-0.3546f, 0.2671f);
    glVertex2f(-0.3381f, 0.2622f);
    glVertex2f(-0.3238f, 0.2573f);
    glVertex2f(-0.3177f, 0.2518f);
    glVertex2f(-0.3122f, 0.2463f);
    glVertex2f(-0.3100f, 0.2400f);
    glVertex2f(-0.3098f, 0.2357f);
    glVertex2f(-0.3100f, 0.2300f);
    glVertex2f(-0.3138f, 0.2259f);
    glVertex2f(-0.3204f, 0.2228f);
    glVertex2f(-0.3281f, 0.2191f);
    glVertex2f(-0.3379f, 0.2157f);
    glVertex2f(-0.3500f, 0.2128f);
    glVertex2f(-0.3603f, 0.2131f);
    glEnd();

    // ================= Head Windows =================
    glBegin(GL_POLYGON);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(-0.3819f, 0.2759f);
    glVertex2f(-0.3881f, 0.2729f);
    glVertex2f(-0.3772f, 0.2609f);
    glVertex2f(-0.3705f, 0.2634f);
    glVertex2f(-0.3661f, 0.2658f);
    glVertex2f(-0.3609f, 0.2696f);
    glVertex2f(-0.3787f, 0.2782f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(-0.3989f, 0.2687f);
    glVertex2f(-0.4099f, 0.2680f);
    glVertex2f(-0.4085f, 0.2627f);
    glVertex2f(-0.4031f, 0.2556f);
    glVertex2f(-0.3926f, 0.2562f);
    glVertex2f(-0.3805f, 0.2589f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(-0.4128f, 0.2603f);
    glVertex2f(-0.4148f, 0.2668f);
    glVertex2f(-0.4318f, 0.2669f);
    glVertex2f(-0.4323f, 0.2604f);
    glVertex2f(-0.4296f, 0.2515f);
    glVertex2f(-0.4078f, 0.2526f);
    glEnd();

    // ================= Front Door =================
    glBegin(GL_QUADS);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(-0.4540f, 0.2650f);
    glVertex2f(-0.4772f, 0.2641f);
    glVertex2f(-0.4757f, 0.2159f);
    glVertex2f(-0.4517f, 0.2157f);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3f(0.4f, 0.4f, 0.4f);
    glVertex2f(-0.4540f, 0.2650f);
    glVertex2f(-0.4772f, 0.2641f);
    glVertex2f(-0.4757f, 0.2159f);
    glVertex2f(-0.4517f, 0.2157f);
    glEnd();

    // Door Handle
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(-0.4696f, 0.2426f);
    glVertex2f(-0.4728f, 0.2424f);
    glVertex2f(-0.4726f, 0.2379f);
    glVertex2f(-0.4693f, 0.2381f);
    glEnd();

    // ================= Wings =================
    // Upper Wing
    glBegin(GL_QUADS);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(-0.5498f, 0.2873f);
    glVertex2f(-0.6218f, 0.3771f);
    glVertex2f(-0.6566f, 0.3778f);
    glVertex2f(-0.6489f, 0.2916f);
    glEnd();

    // Lower Wing
    glBegin(GL_POLYGON);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(-0.8513f, 0.1241f);
    glVertex2f(-0.8653f, 0.1246f);
    glVertex2f(-0.8522f, 0.1102f);
    glVertex2f(-0.8291f, 0.1111f);
    glVertex2f(-0.5056f, 0.2087f);
    glVertex2f(-0.7115f, 0.2078f);
    glEnd();

    // Lower Wing Back
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.5f, 0.5f);
    glVertex2f(-0.8479f, 0.2812f);
    glVertex2f(-0.9293f, 0.2448f);
    glVertex2f(-0.9793f, 0.2453f);
    glVertex2f(-0.9320f, 0.2881f);
    glEnd();

    // Upper Wing Back
    glBegin(GL_POLYGON);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(-0.8229f, 0.3036f);
    glVertex2f(-0.8415f, 0.3121f);
    glVertex2f(-0.8562f, 0.3283f);
    glVertex2f(-0.9057f, 0.3910f);
    glVertex2f(-0.9428f, 0.3894f);
    glVertex2f(-0.9320f, 0.2881f);
    glVertex2f(-0.7618f, 0.2914f);
    glVertex2f(-0.7935f, 0.2959f);
    glVertex2f(-0.8097f, 0.2989f);
    glEnd();

    // ================= Back Door =================
    glBegin(GL_QUADS);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(-0.7514f, 0.2701f);
    glVertex2f(-0.7756f, 0.2687f);
    glVertex2f(-0.7743f, 0.2286f);
    glVertex2f(-0.7496f, 0.2281f);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3f(0.4f, 0.4f, 0.4f);
    glVertex2f(-0.7514f, 0.2701f);
    glVertex2f(-0.7756f, 0.2687f);
    glVertex2f(-0.7743f, 0.2286f);
    glVertex2f(-0.7496f, 0.2281f);
    glEnd();

    // Back Door Handle
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(-0.7679f, 0.2511f);
    glVertex2f(-0.7709f, 0.2509f);
    glVertex2f(-0.7708f, 0.2474f);
    glVertex2f(-0.7677f, 0.2477f);
    glEnd();

    // ================= Windows =================
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.2f, 0.2f);

    // Window 1
    glVertex2f(-0.7151f, 0.2669f);
    glVertex2f(-0.7145f, 0.2435f);
    glVertex2f(-0.6963f, 0.2435f);
    glVertex2f(-0.6976f, 0.2669f);

    // Window 2
    glVertex2f(-0.6820f, 0.2682f);
    glVertex2f(-0.6813f, 0.2441f);
    glVertex2f(-0.6638f, 0.2445f);
    glVertex2f(-0.6641f, 0.2678f);

    // Window 3
    glVertex2f(-0.6501f, 0.2669f);
    glVertex2f(-0.6492f, 0.2448f);
    glVertex2f(-0.6316f, 0.2445f);
    glVertex2f(-0.6329f, 0.2672f);

    // Window 4
    glVertex2f(-0.6196f, 0.2672f);
    glVertex2f(-0.6183f, 0.2451f);
    glVertex2f(-0.6014f, 0.2448f);
    glVertex2f(-0.6030f, 0.2669f);

    // Window 5
    glVertex2f(-0.5858f, 0.2662f);
    glVertex2f(-0.5852f, 0.2458f);
    glVertex2f(-0.5702f, 0.2454f);
    glVertex2f(-0.5712f, 0.2669f);

    // Window 6
    glVertex2f(-0.5533f, 0.2669f);
    glVertex2f(-0.5520f, 0.2454f);
    glVertex2f(-0.5371f, 0.2448f);
    glVertex2f(-0.5394f, 0.2669f);

    // Window 7
    glVertex2f(-0.5228f, 0.2665f);
    glVertex2f(-0.5208f, 0.2432f);
    glVertex2f(-0.5040f, 0.2435f);
    glVertex2f(-0.5056f, 0.2669f);

    glEnd();

    glPopMatrix();
}

//Animation Function ID: ANM2
void updatePlane(int value) {
    planeX += planeSpeed;
    if (planeX > 120.0f) planeX = -30.0f; // Reset if it goes off right side

    planeX2 -= planeSpeed2;
    if (planeX2 < -20.0f) planeX2 = 120.0f; // Reset if it goes off right side

    glutPostRedisplay();
    glutTimerFunc(30, updatePlane, 0);

}

void drawCloud(float x, float y, float scale, float r, float g, float b) {
    glColor3f(r, g, b); // Set cloud color

    drawCircle(x, y, 4.0f * scale, 100);
    drawCircle(x + 3.0f * scale, y + 1.0f * scale, 4.5f * scale, 100);
    drawCircle(x + 6.0f * scale, y, 4.0f * scale, 100);
    drawCircle(x + 3.0f * scale, y - 1.5f * scale, 4.0f * scale, 100);
}

// Object ID: OBJ12

// Train position variables
float trainX = -100.0f;  // Starting x-position
float trainSpeed = 1.0f;  // Speed of movement

// Draw circle function (for wheels)
void circle(float cx, float cy, float r) {
    int num_segments = 50;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for(int i = 0; i <= num_segments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(num_segments);
        glVertex2f(cx + r * cos(theta), cy + r * sin(theta));
    }
    glEnd();
}

// Draw full train
void drawTrain(float xOffset) {
    float scale = 0.08f;
    float yOffset = 30.0f;

    // ===== Car 1 =====
    glColor3f(0.0, 0.2, 0.7);
    glBegin(GL_QUADS);
    glVertex2f(xOffset + 0*scale, 200*scale + yOffset);
    glVertex2f(xOffset + 200*scale, 200*scale + yOffset);
    glVertex2f(xOffset + 200*scale, 300*scale + yOffset);
    glVertex2f(xOffset + 0*scale, 300*scale + yOffset);
    glEnd();

    glColor3f(1.0, 0.6, 0.2); // stripe
    glBegin(GL_QUADS);
    glVertex2f(xOffset + 0*scale, 210*scale + yOffset);
    glVertex2f(xOffset + 200*scale, 210*scale + yOffset);
    glVertex2f(xOffset + 200*scale, 220*scale + yOffset);
    glVertex2f(xOffset + 0*scale, 220*scale + yOffset);
    glEnd();

    glColor3f(0.0,0.0,0.1); // roof
    glBegin(GL_QUADS);
    glVertex2f(xOffset + 0*scale,300*scale + yOffset);
    glVertex2f(xOffset + 200*scale,300*scale + yOffset);
    glVertex2f(xOffset + 220*scale,320*scale + yOffset);
    glVertex2f(xOffset + 30*scale,320*scale + yOffset);
    glEnd();

    glColor3f(0.0,0.0,0.2); // slope
    glBegin(GL_QUADS);
    glVertex2f(xOffset + 200*scale,300*scale + yOffset);
    glVertex2f(xOffset + 220*scale,320*scale + yOffset);
    glVertex2f(xOffset + 220*scale,230*scale + yOffset);
    glVertex2f(xOffset + 200*scale,200*scale + yOffset);
    glEnd();

    // windows + door
    glColor3f(1.0f,1.0f,1.0f);
    glBegin(GL_QUADS); glVertex2f(xOffset + 10*scale,250*scale + yOffset); glVertex2f(xOffset + 40*scale,250*scale + yOffset); glVertex2f(xOffset + 40*scale,280*scale + yOffset); glVertex2f(xOffset + 10*scale,280*scale + yOffset); glEnd();
    glBegin(GL_QUADS); glVertex2f(xOffset + 50*scale,250*scale + yOffset); glVertex2f(xOffset + 80*scale,250*scale + yOffset); glVertex2f(xOffset + 80*scale,280*scale + yOffset); glVertex2f(xOffset + 50*scale,280*scale + yOffset); glEnd();
    glBegin(GL_QUADS); glVertex2f(xOffset + 90*scale,250*scale + yOffset); glVertex2f(xOffset + 120*scale,250*scale + yOffset); glVertex2f(xOffset + 120*scale,280*scale + yOffset); glVertex2f(xOffset + 90*scale,280*scale + yOffset); glEnd();
    glBegin(GL_QUADS); glVertex2f(xOffset + 130*scale,220*scale + yOffset); glVertex2f(xOffset + 165*scale,220*scale + yOffset); glVertex2f(xOffset + 165*scale,280*scale + yOffset); glVertex2f(xOffset + 130*scale,280*scale + yOffset); glEnd();

    // ===== Car 2 =====
    glColor3f(0.0,0.2,0.7);
    glBegin(GL_QUADS);
    glVertex2f(xOffset + 220*scale,200*scale + yOffset);
    glVertex2f(xOffset + 420*scale,200*scale + yOffset);
    glVertex2f(xOffset + 420*scale,300*scale + yOffset);
    glVertex2f(xOffset + 220*scale,300*scale + yOffset);
    glEnd();

    glColor3f(1.0,0.6,0.2);
    glBegin(GL_QUADS);
    glVertex2f(xOffset + 220*scale,210*scale + yOffset);
    glVertex2f(xOffset + 420*scale,210*scale + yOffset);
    glVertex2f(xOffset + 420*scale,220*scale + yOffset);
    glVertex2f(xOffset + 220*scale,220*scale + yOffset);
    glEnd();

    glColor3f(0.0,0.0,0.1);
    glBegin(GL_QUADS);
    glVertex2f(xOffset + 220*scale,300*scale + yOffset);
    glVertex2f(xOffset + 420*scale,300*scale + yOffset);
    glVertex2f(xOffset + 440*scale,320*scale + yOffset);
    glVertex2f(xOffset + 250*scale,320*scale + yOffset);
    glEnd();

    glColor3f(0.0,0.0,0.2);
    glBegin(GL_QUADS);
    glVertex2f(xOffset + 420*scale,300*scale + yOffset);
    glVertex2f(xOffset + 440*scale,320*scale + yOffset);
    glVertex2f(xOffset + 440*scale,230*scale + yOffset);
    glVertex2f(xOffset + 420*scale,200*scale + yOffset);
    glEnd();

    glColor3f(1.0f,1.0f,1.0f);
    glBegin(GL_QUADS); glVertex2f(xOffset + 230*scale,250*scale + yOffset); glVertex2f(xOffset + 260*scale,250*scale + yOffset); glVertex2f(xOffset + 260*scale,280*scale + yOffset); glVertex2f(xOffset + 230*scale,280*scale + yOffset); glEnd();
    glBegin(GL_QUADS); glVertex2f(xOffset + 270*scale,250*scale + yOffset); glVertex2f(xOffset + 300*scale,250*scale + yOffset); glVertex2f(xOffset + 300*scale,280*scale + yOffset); glVertex2f(xOffset + 270*scale,280*scale + yOffset); glEnd();
    glBegin(GL_QUADS); glVertex2f(xOffset + 310*scale,250*scale + yOffset); glVertex2f(xOffset + 340*scale,250*scale + yOffset); glVertex2f(xOffset + 340*scale,280*scale + yOffset); glVertex2f(xOffset + 310*scale,280*scale + yOffset); glEnd();
    glBegin(GL_QUADS); glVertex2f(xOffset + 355*scale,220*scale + yOffset); glVertex2f(xOffset + 390*scale,220*scale + yOffset); glVertex2f(xOffset + 390*scale,280*scale + yOffset); glVertex2f(xOffset + 355*scale,280*scale + yOffset); glEnd();

    // ===== Car 3 =====
    glColor3f(0.0,0.2,0.7);
    glBegin(GL_QUADS);
    glVertex2f(xOffset + 440*scale,200*scale + yOffset);
    glVertex2f(xOffset + 640*scale,200*scale + yOffset);
    glVertex2f(xOffset + 640*scale,300*scale + yOffset);
    glVertex2f(xOffset + 440*scale,300*scale + yOffset);
    glEnd();

    glColor3f(1.0,0.6,0.2);
    glBegin(GL_QUADS);
    glVertex2f(xOffset + 440*scale,210*scale + yOffset);
    glVertex2f(xOffset + 640*scale,210*scale + yOffset);
    glVertex2f(xOffset + 640*scale,220*scale + yOffset);
    glVertex2f(xOffset + 440*scale,220*scale + yOffset);
    glEnd();

    glColor3f(0.0,0.0,0.1);
    glBegin(GL_QUADS);
    glVertex2f(xOffset + 440*scale,300*scale + yOffset);
    glVertex2f(xOffset + 640*scale,300*scale + yOffset);
    glVertex2f(xOffset + 660*scale,320*scale + yOffset);
    glVertex2f(xOffset + 470*scale,320*scale + yOffset);
    glEnd();

    glColor3f(0.0,0.0,0.2);
    glBegin(GL_QUADS);
    glVertex2f(xOffset + 640*scale,300*scale + yOffset);
    glVertex2f(xOffset + 660*scale,320*scale + yOffset);
    glVertex2f(xOffset + 660*scale,230*scale + yOffset);
    glVertex2f(xOffset + 640*scale,200*scale + yOffset);
    glEnd();

    glColor3f(1.0f,1.0f,1.0f);
    glBegin(GL_QUADS); glVertex2f(xOffset + 450*scale,250*scale + yOffset); glVertex2f(xOffset + 480*scale,250*scale + yOffset); glVertex2f(xOffset + 480*scale,280*scale + yOffset); glVertex2f(xOffset + 450*scale,280*scale + yOffset); glEnd();
    glBegin(GL_QUADS); glVertex2f(xOffset + 490*scale,250*scale + yOffset); glVertex2f(xOffset + 520*scale,250*scale + yOffset); glVertex2f(xOffset + 520*scale,280*scale + yOffset); glVertex2f(xOffset + 490*scale,280*scale + yOffset); glEnd();
    glBegin(GL_QUADS); glVertex2f(xOffset + 530*scale,250*scale + yOffset); glVertex2f(xOffset + 560*scale,250*scale + yOffset); glVertex2f(xOffset + 560*scale,280*scale + yOffset); glVertex2f(xOffset + 530*scale,280*scale + yOffset); glEnd();
    glBegin(GL_QUADS); glVertex2f(xOffset + 580*scale,220*scale + yOffset); glVertex2f(xOffset + 615*scale,220*scale + yOffset); glVertex2f(xOffset + 615*scale,280*scale + yOffset); glVertex2f(xOffset + 580*scale,280*scale + yOffset); glEnd();

    // ===== Engine =====
    glColor3f(0.0,0.2,0.7);
    glBegin(GL_POLYGON);
    glVertex2f(xOffset + 660*scale,200*scale + yOffset); glVertex2f(xOffset + 860*scale,200*scale + yOffset);
    glVertex2f(xOffset + 860*scale,250*scale + yOffset); glVertex2f(xOffset + 760*scale,300*scale + yOffset); glVertex2f(xOffset + 660*scale,300*scale + yOffset);
    glEnd();

    glColor3f(1.0,0.6,0.2);
    glBegin(GL_QUADS);
    glVertex2f(xOffset + 660*scale,210*scale + yOffset); glVertex2f(xOffset + 860*scale,210*scale + yOffset);
    glVertex2f(xOffset + 860*scale,220*scale + yOffset); glVertex2f(xOffset + 660*scale,220*scale + yOffset);
    glEnd();

    glColor3f(0.0,0.0,0.1);
    glBegin(GL_POLYGON);
    glVertex2f(xOffset + 660*scale,300*scale + yOffset); glVertex2f(xOffset + 760*scale,300*scale + yOffset);
    glVertex2f(xOffset + 790*scale,320*scale + yOffset); glVertex2f(xOffset + 690*scale,320*scale + yOffset);
    glEnd();

    glColor3f(0.0,0.6,0.7);
    glBegin(GL_POLYGON);
    glVertex2f(xOffset + 760*scale,300*scale + yOffset); glVertex2f(xOffset + 790*scale,320*scale + yOffset);
    glVertex2f(xOffset + 880*scale,270*scale + yOffset); glVertex2f(xOffset + 860*scale,250*scale + yOffset);
    glEnd();

    glColor3f(0.7,0.0,0.0);
    glBegin(GL_POLYGON);
    glVertex2f(xOffset + 860*scale,200*scale + yOffset); glVertex2f(xOffset + 860*scale,250*scale + yOffset);
    glVertex2f(xOffset + 880*scale,270*scale + yOffset); glVertex2f(xOffset + 880*scale,225*scale + yOffset);
    glEnd();

    glColor3f(1.0f,1.0f,1.0f);
    glBegin(GL_QUADS); glVertex2f(xOffset + 680*scale,220*scale + yOffset); glVertex2f(xOffset + 720*scale,220*scale + yOffset); glVertex2f(xOffset + 720*scale,280*scale + yOffset); glVertex2f(xOffset + 680*scale,280*scale + yOffset); glEnd();
    glBegin(GL_QUADS); glVertex2f(xOffset + 730*scale,250*scale + yOffset); glVertex2f(xOffset + 760*scale,250*scale + yOffset); glVertex2f(xOffset + 760*scale,280*scale + yOffset); glVertex2f(xOffset + 730*scale,280*scale + yOffset); glEnd();

    // ===== Wheels =====
    glColor3f(0.0,0.0,0.0);
    int wheelX[] = {10,60,110,170, 250,300,350,400, 460,510,560,620, 680,730,780,830};
    for(int i=0;i<16;i++) circle(xOffset + wheelX[i]*scale, 200*scale + yOffset, 10*scale);
}

// Timer function to update train position
void updateTrain(int value) {
    trainX += trainSpeed;
    if(trainX > 240.0f) trainX = -200.0f; // Reset to left

    glutPostRedisplay();
    glutTimerFunc(30, updateTrain, 0);
}

// Object ID: OBJ14
void drawTaxi() {
    glPushMatrix();
    glTranslatef(carX1, 26.0f, 0.0f);
    glScalef(1.8f, 1.8f, 1.0f);

    // --- Body ---
    glColor3f(1.0f, 0.5f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-8.0f, -2.0f);
    glVertex2f(-1.0f, -2.0f);
    glVertex2f(-1.0f, 1.0f);
    glVertex2f(-8.0f, 1.0f);
    glEnd();

    // --- Taxi's roof---
    glBegin(GL_QUADS);
    glVertex2f(-6.5f, 1.0f);
    glVertex2f(-2.5f, 1.0f);
    glVertex2f(-3.0f, 3.0f);
    glVertex2f(-6.0f, 3.0f);
    glEnd();

    // --- (Roof light) ---
    glColor3f(1.0f, 0.2f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-4.6f, 3.0f);
    glVertex2f(-4.2f, 3.0f);
    glVertex2f(-4.4f, 3.8f);
    glEnd();

    // ---(Windows) ---
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-6.0f, 1.0f);
    glVertex2f(-4.5f, 1.0f);
    glVertex2f(-4.8f, 2.7f);
    glVertex2f(-6.0f, 2.7f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(-4.5f, 1.0f);
    glVertex2f(-3.0f, 1.0f);
    glVertex2f(-3.2f, 2.7f);
    glVertex2f(-4.8f, 2.7f);
    glEnd();

    // --- Write Down Taxi ---
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(-7.5f, 0.0f);
    const char* text = "TAXI";
    for (int i = 0; text[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }

    // --- Divided Door---
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(-4.8f, -2.0f);
    glVertex2f(-4.8f, 1.0f);
    glEnd();

    // --- Handle ---
    glBegin(GL_QUADS);
    glVertex2f(-5.5f, 0.0f);
    glVertex2f(-5.1f, 0.0f);
    glVertex2f(-5.1f, -0.3f);
    glVertex2f(-5.5f, -0.3f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(-3.9f, 0.0f);
    glVertex2f(-3.5f, 0.0f);
    glVertex2f(-3.5f, -0.3f);
    glVertex2f(-3.9f, -0.3f);
    glEnd();

    // --- Wheel ---
    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(-2.0f, -2.0f, 1.0f, 100);
    drawCircle(-7.0f, -2.0f, 1.0f, 100);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle(-2.0f, -2.0f, 0.5f, 100);
    drawCircle(-7.0f, -2.0f, 0.5f, 100);

    // ================= Optional: Night light beam =================
if (nightLight == true) {

    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 200);
    glVertex2f(0.3f, -0.45f);
    glVertex2f(1.0f, -0.7f);
    glVertex2f(1.0f, -0.1f);
    glVertex2f(0.3f, -0.3f);
    glEnd();

}

    glPopMatrix();
}

void drawMiniCar() {
    glPushMatrix();
    glTranslatef(carX2, 40.0f, 0.0f);  // Move car onto road
    glScalef(-7.5, 7.5, 1);           // Maintain flipping

    // ================= Wheels =================
    drawCircle(0.1f, -0.52f, 0.1f, 100);     // Rear wheel
    drawCircle(-0.4f, -0.52f, 0.1f, 100);    // Front wheel

    // ================= Car Body =================
    glBegin(GL_QUADS);
    glColor3f(1.0f, 0.0f, 0.0f);  // Bright red
    glVertex2f(0.3f, -0.2f);
    glVertex2f(0.3f, -0.5f);
    glVertex2f(-0.6f, -0.5f);
    glVertex2f(-0.6f, -0.2f);
    glEnd();

    // ================= Roof and Windshield =================
    glBegin(GL_POLYGON);
    glColor3f(0.6f, 0.8f, 1.0f);  // Light blue for windshield
    glVertex2f(0.15f, -0.2f);
    glVertex2f(0.05f, 0.02f);
    glVertex2f(-0.3f, 0.02f);
    glVertex2f(-0.4f, -0.2f);
    glEnd();

    // Roof outline
    glBegin(GL_LINE_LOOP);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(0.15f, -0.2f);
    glVertex2f(0.05f, 0.02f);
    glVertex2f(-0.3f, 0.02f);
    glVertex2f(-0.4f, -0.2f);
    glEnd();

    // ================= Headlights =================
    glColor3f(1.0f, 1.0f, 1.0f);  // White lights
    drawCircle(0.25f, -0.33f, 0.05f, 100);
    drawCircle(-0.55f, -0.33f, 0.05f, 100);

    // ================= Front Grille =================
    glBegin(GL_POLYGON);
    glColor3f(0.1f, 0.1f, 0.1f);  // Dark grey grille
    glVertex2f(-0.55f, -0.4f);
    glVertex2f(-0.45f, -0.5f);
    glVertex2f(0.2f, -0.5f);
    glVertex2f(0.3f, -0.4f);
    glEnd();

    // ================= Hood Stripes =================
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(0.15f, -0.2f);
    glVertex2f(0.15f, -0.45f);
    glVertex2f(0.05f, -0.2f);
    glVertex2f(0.05f, -0.45f);
    glEnd();

    // ================= Door Outline =================
    glBegin(GL_LINE_LOOP);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(-0.05f, -0.2f);
    glVertex2f(-0.05f, -0.45f);
    glVertex2f(-0.45f, -0.45f);
    glVertex2f(-0.45f, -0.2f);
    glEnd();

    // ================= Seat =================
    glBegin(GL_QUADS);
    glColor3f(0.1f, 0.1f, 0.1f);  // Black seat
    glVertex2f(-0.3f, -0.2f);
    glVertex2f(-0.3f, -0.05f);
    glVertex2f(-0.1f, -0.05f);
    glVertex2f(-0.1f, -0.2f);
    glEnd();

    // ================= Side Mirror =================
    drawCircle(0.28f, -0.22f, 0.025f, 20); // Right mirror

    // ================= Optional: Night light beam =================
    if (nightLight == true) {
        glBegin(GL_POLYGON);
        glColor3ub(192, 192, 192);
        glVertex2f(0.3f, -0.45f);
        glVertex2f(0.8f, -0.6f);
        glVertex2f(0.8f, -0.1f);
        glVertex2f(0.3f, -0.3f);
        glEnd();
    }

    glPopMatrix();
}

// Object ID: OBJ15
void drawMegendaBus() {
    glPushMatrix();
glTranslatef(carX2, 65.0f, 0.0f);  // Truck position shifted up by 10
glScalef(-28.0f, 28.0f, 1.0f);

    // === Truck Body with 3D gradient ===
    glBegin(GL_QUADS);
    glColor3f(0.55f, 0.0f, 0.55f);  // Dark left
    glVertex2f(0.0f, -0.85f);
    glVertex2f(0.45f, -0.85f);
    glColor3f(0.75f, 0.0f, 0.75f);  // Light right
    glVertex2f(0.45f, -0.65f);
    glVertex2f(0.0f, -0.65f);
    glEnd();

    // === Cabin / Front with curved 3D hood ===
    glBegin(GL_POLYGON);
    glColor3f(0.25f, 0.25f, 0.25f);  // Shadow
    glVertex2f(0.45f, -0.85f);
    glVertex2f(0.55f, -0.85f);
    glColor3f(0.5f, 0.5f, 0.5f);     // Highlight
    glVertex2f(0.55f, -0.65f);
    glVertex2f(0.465f, -0.65f);
    glVertex2f(0.45f, -0.70f);       // Hood curve
    glEnd();

    // === Windshield with gradient for 3D reflection ===
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.5f, 0.9f);  // bottom
    glVertex2f(0.465f, -0.72f);
    glVertex2f(0.545f, -0.72f);
    glColor3f(0.6f, 0.8f, 1.0f);  // top
    glVertex2f(0.545f, -0.665f);
    glVertex2f(0.47f, -0.665f);
    glEnd();

    // === Side Window 3D ===
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.4f, 0.9f);  // bottom
    glVertex2f(0.47f, -0.78f);
    glVertex2f(0.535f, -0.78f);
    glColor3f(0.5f, 0.7f, 0.95f); // top
    glVertex2f(0.535f, -0.72f);
    glVertex2f(0.47f, -0.72f);
    glEnd();

    // === Door outline + handle ===
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(0.465f, -0.85f);
    glVertex2f(0.535f, -0.85f);
    glVertex2f(0.535f, -0.72f);
    glVertex2f(0.465f, -0.72f);
    glEnd();

    glBegin(GL_QUADS);  // Handle
    glVertex2f(0.485f, -0.80f);
    glVertex2f(0.495f, -0.80f);
    glVertex2f(0.495f, -0.81f);
    glVertex2f(0.485f, -0.81f);
    glEnd();

    // === Front Grille (vertical lines) ===
    for (float y = -0.80f; y > -0.85f; y -= 0.012f) {
        glBegin(GL_LINES);
        glVertex2f(0.54f, y);
        glVertex2f(0.55f, y);
        glEnd();
    }

    // === Headlights 3D ===
    float lightY[] = {-0.77f, -0.83f};
    for (int i = 0; i < 2; i++) {
        glBegin(GL_QUADS);
        glColor3f(1.0f, 1.0f, 0.0f); // Outer yellow
        glVertex2f(0.545f, lightY[i]);
        glVertex2f(0.555f, lightY[i]);
        glVertex2f(0.555f, lightY[i]-0.02f);
        glVertex2f(0.545f, lightY[i]-0.02f);
        glEnd();

        glBegin(GL_QUADS);
        glColor3f(1.0f, 1.0f, 1.0f); // Inner white
        glVertex2f(0.548f, lightY[i]-0.008f);
        glVertex2f(0.555f, lightY[i]-0.008f);
        glVertex2f(0.555f, lightY[i]-0.016f);
        glVertex2f(0.548f, lightY[i]-0.016f);
        glEnd();
    }

    // === Roof Light Bar ===
    glBegin(GL_QUADS);
    glColor3f(1.0f, 0.3f, 0.0f);
    glVertex2f(0.46f, -0.645f);
    glVertex2f(0.545f, -0.645f);
    glVertex2f(0.545f, -0.66f);
    glVertex2f(0.46f, -0.66f);
    glEnd();

    // === Side Mirrors 3D ===
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(0.455f, -0.735f);
    glVertex2f(0.44f, -0.735f);
    glVertex2f(0.44f, -0.755f);
    glVertex2f(0.455f, -0.755f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(0.545f, -0.735f);
    glVertex2f(0.56f, -0.735f);
    glVertex2f(0.56f, -0.755f);
    glVertex2f(0.545f, -0.755f);
    glEnd();

    // === Wheels with 3D shading ===
    float wheelX[] = {0.12f, 0.32f, 0.52f};
    float wheelY = -0.87f;
    float radiusOuter = 0.04f, radiusInner = 0.02f;
    int triangleAmount = 40;
    float twicePi = 2.0f * 3.1415926f;

    for (int w = 0; w < 3; w++) {
        glBegin(GL_TRIANGLE_FAN);
        glColor3f(0.05f, 0.05f, 0.05f);
        glVertex2f(wheelX[w], wheelY);
        for (int i = 0; i <= triangleAmount; i++) {
            float angle = i * twicePi / triangleAmount;
            glColor3f(0.05f + 0.05f*cos(angle), 0.05f + 0.05f*sin(angle), 0.05f);
            glVertex2f(wheelX[w] + radiusOuter * cos(angle),
                       wheelY + radiusOuter * sin(angle));
        }
        glEnd();

        glColor3f(0.8f, 0.8f, 0.8f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(wheelX[w], wheelY);
        for (int i = 0; i <= triangleAmount; i++) {
            glVertex2f(wheelX[w] + radiusInner * cos(i * twicePi / triangleAmount),
                       wheelY + radiusInner * sin(i * twicePi / triangleAmount));
        }
        glEnd();
    }

    // === Night Mode Headlight Beam ===
 // === Night Mode Headlight Beam (Smaller Area) ===
if (nightLight) {
    // Inner bright cone (smaller)
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 180);
    glVertex2f(0.55f, -0.75f); // front right headlight
    glVertex2f(0.9f, -0.82f);
    glVertex2f(0.9f, -0.68f);
    glVertex2f(0.55f, -0.73f);
    glEnd();

    // Outer faint cone (smaller)
    glBegin(GL_POLYGON);
    glColor3ub(230, 230, 180);
    glVertex2f(0.55f, -0.75f);
    glVertex2f(1.0f, -0.85f);
    glVertex2f(1.0f, -0.65f);
    glVertex2f(0.55f, -0.73f);
    glEnd();
}

    glPopMatrix();
}


void drawTruck() {
   glPushMatrix();
  glTranslatef(carX1, 34.0f, 0.0f);
    glScalef(-1.0f, 1.0f, 1.0f);

    glPushMatrix();
    glTranslatef(-25.0f, 5.0f, 0.0f);

    // ========== Body ==========
   glBegin(GL_QUADS);
    glColor3f(0.0f, 0.5f, 0.0f);
    glVertex2f(21.0f, 0.875f);
    glVertex2f(21.0f, -1.0f);
    glVertex2f(16.0f, -1.0f);
    glVertex2f(16.5f, 0.875f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.5f, 0.0f);
    glVertex2f(21.0f, -1.0f);
    glVertex2f(21.0f, -3.35f);
    glVertex2f(15.0f, -3.35f);
    glVertex2f(15.0f, -1.0f);
    glEnd();

    // ========== Front Light ==========
    glBegin(GL_QUADS);
    glColor3f(1.0f, 0.038f, 0.27f);
    glVertex2f(15.3f, -1.0f);
    glVertex2f(15.45f, -1.6f);
    glVertex2f(15.0f, -1.6f);
    glVertex2f(15.0f, -1.0f);
    glEnd();

    // ========== Night Beam ==========
    if (nightLight == true) {
        glBegin(GL_QUADS);
        glColor3f(1.0f, 0.6f, 0.2f);
        glVertex2f(15.0f, -1.25f);
        glVertex2f(15.0f, -1.6f);
        glColor3f(1.0f, 1.0f, 0.79f);
        glVertex2f(14.0f, -3.35f);
        glVertex2f(12.5f, -3.35f);
        glEnd();
    }

    // ========== Back Light ==========
    glBegin(GL_QUADS);
    glColor3f(1.0f, 0.38f, 0.27f);
    glVertex2f(21.0f, -2.0f);
    glVertex2f(20.65f, -2.0f);
    glVertex2f(20.65f, -2.7f);
    glVertex2f(21.0f, -2.7f);
    glEnd();

    // ========== Wheel Box ==========
    glBegin(GL_QUADS);
    glColor3f(0.8f, 1.0f, 1.0f);
    glVertex2f(21.0f, -0.9f);
    glVertex2f(21.25f, -0.9f);
    glVertex2f(21.25f, -2.5f);
    glVertex2f(21.0f, -2.65f);
    glEnd();

    // ========== Windows ==========
    glColor3f(0.8f, 1.0f, 1.0f);
    glBegin(GL_QUADS); // Window 1
    glVertex2f(17.6f, 0.75f);
    glVertex2f(17.6f, -1.0f);
    glVertex2f(16.25f, -1.0f);
    glVertex2f(16.7f, 0.75f);
    glEnd();

    glBegin(GL_QUADS); // Window 2
    glVertex2f(17.7f, 0.75f);
    glVertex2f(17.7f, -1.0f);
    glVertex2f(18.7f, -1.0f);
    glVertex2f(18.7f, 0.75f);
    glEnd();

    glBegin(GL_QUADS); // Window 3
    glVertex2f(20.5f, 0.75f);
    glVertex2f(20.5f, -1.0f);
    glVertex2f(18.8f, -1.0f);
    glVertex2f(18.8f, 0.75f);
    glEnd();

    // ========== Doors ==========
    glBegin(GL_QUADS); // Door 1
    glVertex2f(17.6f, -1.15f);
    glVertex2f(17.6f, -1.35f);
    glVertex2f(17.2f, -1.35f);
    glVertex2f(17.2f, -1.15f);
    glEnd();

    glBegin(GL_QUADS); // Door 2
    glVertex2f(18.65f, -1.15f);
    glVertex2f(18.65f, -1.35f);
    glVertex2f(18.35f, -1.35f);
    glVertex2f(18.35f, -1.15f);
    glEnd();

    // ========== Wheels ==========
    int triangleAmount = 40;
    float twicePi = 2.0f * M_PI;

    // Wheel 1
    float xc1 = 16.5f, yc1 = -3.35f, r1 = 0.75f;
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(xc1, yc1);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            xc1 + (r1 * cos(i * twicePi / triangleAmount)),
            yc1 + (r1 * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();

    // Rim
    float r1_inner = 0.4f;
    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(xc1, yc1);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            xc1 + (r1_inner * cos(i * twicePi / triangleAmount)),
            yc1 + (r1_inner * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();

    // Wheel 2
    float xc2 = 19.5f, yc2 = -3.35f;
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(xc2, yc2);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            xc2 + (r1 * cos(i * twicePi / triangleAmount)),
            yc2 + (r1 * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();

    // Rim 2
    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(xc2, yc2);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            xc2 + (r1_inner * cos(i * twicePi / triangleAmount)),
            yc2 + (r1_inner * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();

    glPopMatrix();
    glPopMatrix();
}

//Animation Function ID: ANM4
void updateCars(int value) {
    // Move first car right
    carX1 += carSpeed1;
    if (carX1 > 120.0f) carX1 = -30.0f; // Loop left to right

    // Move second car left
    carX2 += carSpeed2;
    if (carX2 < -30.0f) carX2 = 120.0f; // Loop right to left

    carX3 += carSpeed3;
    if (carX3 > 160.0f) carX3 = -40.0f; // Loop left to right

    carX4 += carSpeed4;
    if (carX4 < -50.0f) carX4 = 150.0f;

    glutPostRedisplay();
    glutTimerFunc(30, updateCars, 0);
glColor3f(1.0f, 1.0f, 1.0f);
drawCircle(-0.14f, -0.3f, 0.03f, 30);

// ===== Optional: Night Mode Headlight Beam =====
if (nightLight == true) {
    // Inner bright cone
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 180);
    glVertex2f(-0.14f, -0.3f);
    glVertex2f(1.0f, -0.7f);
    glVertex2f(1.0f, -0.1f);
    glVertex2f(-0.14f, -0.25f);
    glEnd();

    // Outer faint cone
    glBegin(GL_POLYGON);
    glColor3ub(230, 230, 180);
    glVertex2f(-0.14f, -0.3f);
    glVertex2f(1.5f, -0.8f);
    glVertex2f(1.5f, 0.15f);
    glVertex2f(-0.14f, -0.25f);
    glEnd();
}

}

// Object ID: OBJ16
//all about River elements

// Object ID: OBJ17
void drawBoat(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);  // Move boat to desired position
    glScalef(1.4f, 0.8f, 1.0f); // Adjust scale to better fit scene (you can tweak this)

    // Top red body
    glColor3f(1, 0, 0);
    glBegin(GL_POLYGON);
    glVertex2f(3.5, 5.5);
    glVertex2f(3.5, 8.5);
    glVertex2f(19.5, 8.5);
    glVertex2f(19.5, 5.5);
    glEnd();

    // Bottom blue hull
    glColor3f(0.0, 0.0, 1.0);
    glBegin(GL_POLYGON);
    glVertex2f(1, 5.5);
    glVertex2f(4, 1);
    glVertex2f(19, 1);
    glVertex2f(21.5, 5.5);
    glEnd();

    // Mast
    glColor3f(0.7, 0.4, 0.2);
    glBegin(GL_POLYGON);
    glVertex2f(4, 5.5);
    glVertex2f(4, 8);
    glVertex2f(5, 8);
    glVertex2f(5, 5.5);
    glEnd();

    // Windows
    glColor3f(0.9, 0.9, 0.9);
    float wx[][4] = { {7,7.5,10,8}, {11.5,7.5,15,8}, {16,7.5,19,8} };
    for (auto& w : wx) {
        glBegin(GL_POLYGON);
        glVertex2f(w[0], w[1]);
        glVertex2f(w[0], w[3]);
        glVertex2f(w[2], w[3]);
        glVertex2f(w[2], w[1]);
        glEnd();
    }

    // Top Deck
    glColor3f(0.5, 0.5, 0.5);
    glBegin(GL_POLYGON);
    glVertex2f(4.5, 8.5);
    glVertex2f(4.5, 10);
    glVertex2f(18.5, 10);
    glVertex2f(18.5, 8.5);
    glEnd();

    // Chimneys
    float chimneyX[] = { 5.5, 8.5, 11.5, 14.5 };
    for (int i = 0; i < 4; ++i) {
        float cx = chimneyX[i];

        // Base
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_POLYGON);
        glVertex2f(cx, 10);
        glVertex2f(cx, 12.9);
        glVertex2f(cx + 1.5, 12.9);
        glVertex2f(cx + 1.5, 10);
        glEnd();

        // Cap
        glColor3f(0.9, 0.5, 0.2);
        glBegin(GL_POLYGON);
        glVertex2f(cx, 12.9);
        glVertex2f(cx, 13.5);
        glVertex2f(cx + 1.5, 13.5);
        glVertex2f(cx + 1.5, 12.9);
        glEnd();
    }

    glPopMatrix();
}

//Animation Function ID: ANM6
void updateBoat(int value) {
    boatX += boatSpeed;
    if (boatX > 130.0f) boatX = -30.0f; // Reset once off screen right
    glutPostRedisplay();
    glutTimerFunc(30, updateBoat, 0);
}

//all about Rain
typedef struct {
    float x, y;
    float targetY;
} RainDrop;

typedef struct {
    float x, y;
    float radius;
    int active;
    float alpha;
} Splash;

RainDrop rain[MAX_RAINDROPS];
Splash splashes[MAX_SPLASHES];
float rainSpeed = 0.6f;

float randomRange(float min, float max) {
    return min + ((float)rand() / RAND_MAX) * (max - min);
}

void initRain() {
    for (int i = 0; i < MAX_RAINDROPS; i++) {
        rain[i].x = rand() % 100;
        rain[i].y = 100 + rand() % 50;
        rain[i].targetY = randomRange(rainTargetYMin, rainTargetYMax);
    }
    for (int i = 0; i < MAX_SPLASHES; i++) {
        splashes[i].active = 0;
    }
}

void addSplash(float x, float y) {
    for (int i = 0; i < MAX_SPLASHES; i++) {
        if (!splashes[i].active) {
            splashes[i].x = x;
            splashes[i].y = y;
            splashes[i].radius = 0.01f;
            splashes[i].alpha = 1.0f;
            splashes[i].active = 1;
            break;
        }
    }
}

// Object ID: OBJ18
void drawRain() {
    glColor3f(0.7f, 0.8f, 1.0f);
    glBegin(GL_LINES);
    for (int i = 0; i < MAX_RAINDROPS; i++) {
        glVertex2f(rain[i].x, rain[i].y);
        glVertex2f(rain[i].x, rain[i].y - 2.0f);
    }
    glEnd();
}

// Object ID: OBJ19
void drawSplashes() {
    for (int i = 0; i < MAX_SPLASHES; i++) {
        if (splashes[i].active) {
            glColor4f(1.0f, 1.0f, 1.0f, splashes[i].alpha);
            glBegin(GL_LINE_LOOP);
            for (int j = 0; j < 12; j++) {
                float angle = 2 * PI * j / 12;
                float dx = splashes[i].radius * cos(angle);
                float dy = splashes[i].radius * sin(angle);
                glVertex2f(splashes[i].x + dx, splashes[i].y + dy);
            }
            glEnd();
        }
    }
}

//Animation Function ID: ANM7
void updateRain(int value) {
    for (int i = 0; i < MAX_RAINDROPS; i++) {
        rain[i].y -= rainSpeed;

        // Check if it has reached the target splash point
        if (rain[i].y <= rain[i].targetY) {
            addSplash(rain[i].x, rain[i].targetY);

            // Reset raindrop
            rain[i].x = rand() % 100;
            rain[i].y = 100 + rand() % 50;
            rain[i].targetY = randomRange(rainTargetYMin, rainTargetYMax);
        }
    }

    // Update splashes
    for (int i = 0; i < MAX_SPLASHES; i++) {
        if (splashes[i].active) {
            splashes[i].radius += 0.03f;
            splashes[i].alpha -= 0.03f;
            if (splashes[i].alpha <= 0.0f) {
                splashes[i].active = 0;
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, updateRain, 0);
}

// Object ID: OBJ20
void drawLightningBolt(float x, float y) {
    glColor3f(1.0f, 1.0f, 1.0f); // Bright white bolt
    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(x, y);
    glVertex2f(x + 2, y - 8);
    glVertex2f(x - 2, y - 16);
    glVertex2f(x + 1, y - 24);
    glEnd();
}

void drawLightningFlash() {
    if (lightningActive) {
        // White semi-transparent screen flash
        glColor4f(1.0f, 1.0f, 1.0f, 0.3f);
        glBegin(GL_QUADS);
        glVertex2f(0.0f, 60.0f);
        glVertex2f(100.0f, 60.0f);
        glVertex2f(100.0f, 100.0f);
        glVertex2f(0.0f, 100.0f);
        glEnd();
        drawBorder();
        drawRiver(0.682f, 0.863f, 0.949f);
        drawSky(0.529f, 0.808f, 0.922f);
        drawRailPath();
        drawCloud(cloudX1, 85.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        drawCloud(cloudX2, 90.0f, 1.2f, 0.95f, 0.95f, 0.95f);
        drawCloud(cloudX3, 88.0f, 0.8f, 0.9f, 0.9f, 0.9f);
        drawBuildingSide(94.0f, 50.0f, 96.0f, 71.0f, 70.0f, 0.463f, 0.286f, 0.216f, 0.506f, 0.322f, 0.235f);
        drawBuilding(90.0f, 50.0f, 94.0f, 70.0f, 0.737f, 0.435f, 0.294f, 0.506f, 0.322f, 0.235f);
        drawWindowGrid(91, 55, 4, 1, 0, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
        drawDoorGrid(91, 50, 1, 1, 1, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);

        drawBuilding(96.0f, 50.0f, 100.0f, 75.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
        drawWindowGrid(97, 55, 5, 1, 0, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
        drawDoorGrid(97, 50, 1, 1, 1, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);

        drawSideBuildingTop(31.0f, 80.0f, 35.0f, 83.0f, 82.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
        drawBuildingSide(32.0f, 50.0f, 36.0f, 81.0f, 80.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
        drawBuildingTop(20.0f, 80.0f, 31.0f, 82.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
        drawBuilding(18.0f, 50.0f, 32.0f, 80.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
        drawWindowGrid(20, 54, 6, 3, 2, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
        drawSideWindowGrid(33, 54, 6, 1, 2, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
        drawDoorGrid(22, 50, 1, 3, 0, 0, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);


        drawSideBuildingTop(59.0f, 70.0f, 65.0f, 74.0f, 73.0f, 0.361f, 0.275f, 0.224f, 0.506f, 0.322f, 0.235f);
        drawBuildingSide(60.0f, 50.0f, 66.0f, 71.0f, 70.0f, 0.361f, 0.275f, 0.224f, 0.506f, 0.322f, 0.235f);
        drawBuildingTop(51.0f, 70.0f, 59.0f, 73.0f, 0.596f, 0.388f, 0.275f, 0.506f, 0.322f, 0.235f);
        drawBuilding(50.0f, 50.0f, 60.0f, 70.0f, 0.596f, 0.388f, 0.275f, 0.506f, 0.322f, 0.235f);
        drawWindowGrid(52, 58, 3, 2, 2, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
        drawSideWindowGrid(62, 54, 4, 1, 2, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
        drawDoorGrid(53, 50, 2, 2, 0, 0, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);



        drawBuildingSide(75.0f, 50.0f, 80.0f, 70.0f, 67.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
        drawBuilding(67.0f, 50.0f, 75.0f, 67.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
        drawWindowGrid(69, 54, 3, 2, 1.5, 2, 0.506f, 0.322f, 0.235, 0.506f, 0.322f, 0.235f);
        glColor3f(0.506f, 0.322f, 0.235f); // Window color
        glBegin(GL_POLYGON);
        glVertex2i(67, 67);
        glVertex2i(75, 67);
        glVertex2i(80, 70);
        glVertex2i(72, 70);
        glEnd();

        // Draw bolt using current random coordinates
        drawLightningBolt(boltX, boltY);
        drawLightningBolt(boltX + 10, boltY - 20);
        drawLightningBolt(boltX - 10, boltY - 20);
    }
}

//Animation Function ID: ANM8
void updateLightning(int value) {
    if (isRaining) {
        lightningActive = true;

        // Randomize bolt position
        boltX = rand() % 80 + 10;
        boltY = rand() % 10 + 80;

        // Turn off lightning after 2 seconds
        glutTimerFunc(30, [](int) {
            lightningActive = false;
            glutPostRedisplay();
            }, 0);
    }

    glutPostRedisplay();
    glutTimerFunc(5000, updateLightning, 0); // Repeat every 5 seconds
}

void drawLightningBolt2(float x, float y) {
    glColor3f(1.0f, 1.0f, 1.0f); // Bright white bolt
    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(x, y);
    glVertex2f(x + 2, y - 8);
    glVertex2f(x - 2, y - 16);
    glVertex2f(x + 1, y - 24);
    glEnd();
}

void drawLightningFlash2() {
    if (lightningActive2) {
        // Draw bolt using current random coordinates
        drawLightningBolt2(boltX, boltY);
        drawLightningBolt2(boltX + 5, boltY + 20);
        drawLightningBolt2(boltX - 10, boltY + 20);
    }
}

void updateLightning2(int value) {
    if (isRaining) {
        lightningActive2 = true;

        // Randomize bolt position
        boltX = rand() % 80 + 10;
        boltY = rand() % 10 + 80;

        // Turn off lightning after 2 seconds
        glutTimerFunc(800, [](int) {
            lightningActive2 = false;
            glutPostRedisplay();
            }, 0);
    }

    glutPostRedisplay();
    glutTimerFunc(7000, updateLightning2, 0); // Repeat every 5 seconds
}

//all Scene

//Animation Function ID: ANM9
void drawDayScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();


    drawBorder();
    drawRiver(0.682f, 0.863f, 0.949f);
    drawSky(0.529f, 0.808f, 0.922f);
    drawRailPath();
    drawSun(85.0f, 85.0f, 4.0f);
    drawCloud(cloudX1, 85.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    drawCloud(cloudX2, 90.0f, 1.2f, 0.95f, 0.95f, 0.95f);
    drawCloud(cloudX3, 88.0f, 0.8f, 0.9f, 0.9f, 0.9f);

        // --------------------  Building3 --------------------

    drawSideBuildingTop(91.0f, 80.0f, 95.0f, 83.0f, 82.0f, 0.4f, 0.5f, 0.6f, 0.2f, 0.3f, 0.4f);
    drawBuildingSide(92.0f, 50.0f, 96.0f, 81.0f, 80.0f, 0.4f, 0.5f, 0.6f, 0.2f, 0.3f, 0.4f);
    drawBuildingTop(80.0f, 80.0f, 91.0f, 82.0f, 0.5f, 0.6f, 0.7f, 0.2f, 0.3f, 0.4f);
    drawBuilding(78.0f, 50.0f, 92.0f, 80.0f, 0.5f, 0.6f, 0.7f, 0.2f, 0.3f, 0.4f);
    drawWindowGrid(80, 54, 6, 3, 2, 2, 0.2f, 0.3f, 0.4f, 0.2f, 0.3f, 0.4f);
    drawSideWindowGrid(93, 54, 6, 1, 2, 2, 0.2f, 0.3f, 0.4f, 0.2f, 0.3f, 0.4f);
    drawDoorGrid(82, 50, 1, 3, 0, 0, 0.2f, 0.3f, 0.4f, 0.2f, 0.3f, 0.4f);

    // --------------------  Building1 --------------------
    drawBuildingSide(94.0f, 50.0f, 96.0f, 71.0f, 70.0f, 0.463f, 0.286f, 0.216f, 0.506f, 0.322f, 0.235f);
    drawBuilding(90.0f, 50.0f, 94.0f, 70.0f, 0.737f, 0.435f, 0.294f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(91, 55, 4, 1, 0, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
    drawDoorGrid(91, 50, 1, 1, 1, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);

    // --------------------  Building2 --------------------

    drawBuilding(96.0f, 50.0f, 100.0f, 75.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(97, 55, 5, 1, 0, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
    drawDoorGrid(97, 50, 1, 1, 1, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);



    // -------------------- Hotel Building4 --------------------

    drawBuilding(65.0f, 50.0f, 81.0f, 85.0f, 0.75f, 0.65f, 0.55f, 0.45f, 0.35f, 0.25f);
    drawWindowGrid(66 + 0, 58, 6, 5, 1, 2, 0.45f, 0.35f, 0.25f, 0.55f, 0.45f, 0.35f);  // Added one more column (5 windows wide)
    drawDoorGrid(74, 50, 2, 1, 0, 1, 0.3f, 0.25f, 0.2f, 0.4f, 0.35f, 0.3f);  // Shifted door 4 units right from 70 to 74

    // -------------------- Skyscraper Building9 --------------------

    drawSideBuildingTop(16.0f, 140.0f, 20.0f, 144.0f, 143.0f, 0.18f, 0.3f, 0.45f, 0.1f, 0.1f, 0.1f);
    drawBuildingSide(17.0f, 50.0f, 21.0f, 142.0f, 140.0f, 0.18f, 0.3f, 0.45f, 0.1f, 0.1f, 0.1f);
    drawBuildingTop(0.0f, 140.0f, 16.0f, 143.0f, 0.22f, 0.4f, 0.6f, 0.1f, 0.1f, 0.1f);
    drawBuilding(-2.0f, 50.0f, 17.0f, 140.0f, 0.22f, 0.4f, 0.6f, 0.1f, 0.1f, 0.1f);
    drawWindowGrid(1, 55, 11, 4, 2, 3, 0.75f, 0.9f, 1.0f, 0.15f, 0.15f, 0.15f);
    drawSideWindowGrid(18, 55, 11, 1, 2, 3, 0.75f, 0.9f, 1.0f, 0.15f, 0.15f, 0.15f);
    drawDoorGrid(5, 50, 1, 2, 3, 0, 0.25f, 0.2f, 0.15f, 0.1f, 0.1f, 0.1f);

    // --------------------  Building7 --------------------

    drawSideBuildingTop(51.0f, 80.0f, 55.0f, 83.0f, 82.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
    drawBuildingSide(52.0f, 50.0f, 56.0f, 81.0f, 80.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
    drawBuildingTop(40.0f, 80.0f, 51.0f, 82.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawBuilding(38.0f, 50.0f, 52.0f, 80.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(40, 54, 6, 3, 2, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
    drawSideWindowGrid(53, 54, 6, 1, 2, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
    drawDoorGrid(42, 50, 1, 3, 0, 0, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);


    // --------------------  Building8 --------------------
    drawSideBuildingTop(31.0f, 80.0f, 35.0f, 83.0f, 82.0f, 0.2f, 0.4f, 0.6f, 0.2f, 0.2f, 0.2f);
    drawBuildingSide(32.0f, 50.0f, 36.0f, 81.0f, 80.0f, 0.2f, 0.4f, 0.6f, 0.2f, 0.2f, 0.2f);
    drawBuildingTop(20.0f, 80.0f, 31.0f, 82.0f, 0.4f, 0.6f, 0.8f, 0.2f, 0.2f, 0.2f);
    drawBuilding(18.0f, 50.0f, 32.0f, 80.0f, 0.3f, 0.5f, 0.7f, 0.2f, 0.2f, 0.2f);
    drawWindowGrid(20, 54, 6, 3, 2, 2, 0.75f, 0.9f, 1.0f, 0.1f, 0.1f, 0.1f);
    drawSideWindowGrid(33, 54, 6, 1, 2, 2, 0.75f, 0.9f, 1.0f, 0.1f, 0.1f, 0.1f);
    drawDoorGrid(22, 50, 1, 3, 0, 0, 0.25f, 0.2f, 0.15f, 0.1f, 0.1f, 0.1f);

    // --------------------  Building6 --------------------

    drawSideBuildingTop(59.0f, 70.0f, 65.0f, 74.0f, 73.0f, 0.361f, 0.275f, 0.224f, 0.506f, 0.322f, 0.235f);
    drawBuildingSide(60.0f, 50.0f, 66.0f, 71.0f, 70.0f, 0.361f, 0.275f, 0.224f, 0.506f, 0.322f, 0.235f);
    drawBuildingTop(51.0f, 70.0f, 59.0f, 73.0f, 0.596f, 0.388f, 0.275f, 0.506f, 0.322f, 0.235f);
    drawBuilding(50.0f, 50.0f, 60.0f, 70.0f, 0.596f, 0.388f, 0.275f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(52, 58, 3, 2, 2, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
    drawSideWindowGrid(62, 54, 4, 1, 2, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
    drawDoorGrid(53, 50, 2, 2, 0, 0, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);


    // --------------------  Building5 --------------------

    drawBuildingSide(75.0f, 50.0f, 80.0f, 70.0f, 67.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
    drawBuilding(67.0f, 50.0f, 75.0f, 67.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(69, 54, 3, 2, 1.5, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
    glColor3f(0.506f, 0.322f, 0.235f); // Window color
    glBegin(GL_POLYGON);
    glVertex2i(67, 67);
    glVertex2i(75, 67);
    glVertex2i(80, 70);
    glVertex2i(72, 70);
    glEnd();

    drawTree(10.0f, 50.0f, 11.0f, 63.0f); // Original tree
    drawTree(38.0f, 50.0f, 39.0f, 60.0f); // 2nd tree
    drawTree(45.0f, 50.0f);               // 3rd tree
    drawTree(83.0f, 50.0f);               // 4th tree
    drawTree(89.0f, 50.0f);               // 4th tree

    drawTrain(trainX);   // Right-to-left ট্রেন
//    drawTrain2(trainX2); // Left-to-right ট্রেন
    drawBoat(boatX, 5.0f);
    drawMiniCar();
    drawTruck();
    drawTaxi();
    drawMegendaBus();
//    drawPlane();
    drawPlane2(75.0f);

    glutSwapBuffers();
}

//Animation Function ID: ANM10
void drawNightScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();


    drawBorder();
    drawRiver(0.376f, 0.553f, 0.769f);
    drawSky(0.05f, 0.05f, 0.2f);
    drawRailPath();
    drawStars();
    drawCrescentMoon(80.0f, 85.0f, 3.0f);
    // Dark grayish-blue clouds
    drawCloud(cloudX1, 80.0f, 1.0f, 0.3f, 0.3f, 0.4f);
    drawCloud(cloudX2, 85.0f, 1.2f, 0.35f, 0.35f, 0.45f);
    drawCloud(cloudX3, 78.0f, 0.9f, 0.25f, 0.25f, 0.35f);

     // --------------------  Building3 --------------------

    drawSideBuildingTop(91.0f, 80.0f, 95.0f, 83.0f, 82.0f, 0.4f, 0.5f, 0.6f, 0.2f, 0.3f, 0.4f);
    drawBuildingSide(92.0f, 50.0f, 96.0f, 81.0f, 80.0f, 0.4f, 0.5f, 0.6f, 0.2f, 0.3f, 0.4f);
    drawBuildingTop(80.0f, 80.0f, 91.0f, 82.0f, 0.5f, 0.6f, 0.7f, 0.2f, 0.3f, 0.4f);
    drawBuilding(78.0f, 50.0f, 92.0f, 80.0f, 0.5f, 0.6f, 0.7f, 0.2f, 0.3f, 0.4f);
    drawWindowGrid(80, 54, 6, 3, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawSideWindowGrid(93, 54, 6, 1, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(82, 50, 1, 3, 0, 0, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);


    // --------------------  Building1 --------------------
    drawBuildingSide(94.0f, 50.0f, 96.0f, 71.0f, 70.0f, 0.463f, 0.286f, 0.216f, 0.506f, 0.322f, 0.235f);
    drawBuilding(90.0f, 50.0f, 94.0f, 70.0f, 0.737f, 0.435f, 0.294f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(91, 55, 4, 1, 0, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(91, 50, 1, 1, 1, 2, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);

    // --------------------  Building2 --------------------

    drawBuilding(96.0f, 50.0f, 100.0f, 75.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(97, 55, 5, 1, 0, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(97, 50, 1, 1, 1, 2, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);



    // -------------------- Hotel Building4 --------------------

    drawBuilding(65.0f, 50.0f, 81.0f, 85.0f, 0.75f, 0.65f, 0.55f, 0.45f, 0.35f, 0.25f);
    drawWindowGrid(66, 58, 6, 5, 1, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(74, 50, 2, 1, 0, 1, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);

    // -------------------- Skyscraper Building9 --------------------

    drawSideBuildingTop(16.0f, 140.0f, 20.0f, 144.0f, 143.0f, 0.18f, 0.3f, 0.45f, 0.1f, 0.1f, 0.1f);
    drawBuildingSide(17.0f, 50.0f, 21.0f, 142.0f, 140.0f, 0.18f, 0.3f, 0.45f, 0.1f, 0.1f, 0.1f);
    drawBuildingTop(0.0f, 140.0f, 16.0f, 143.0f, 0.22f, 0.4f, 0.6f, 0.1f, 0.1f, 0.1f);
    drawBuilding(-2.0f, 50.0f, 17.0f, 140.0f, 0.22f, 0.4f, 0.6f, 0.1f, 0.1f, 0.1f);
    drawWindowGrid(1, 55, 11, 4, 2, 3, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawSideWindowGrid(18, 55, 11, 1, 2, 3, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(5, 50, 1, 2, 3, 0, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);

    // --------------------  Building7 --------------------

    drawSideBuildingTop(51.0f, 80.0f, 55.0f, 83.0f, 82.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
    drawBuildingSide(52.0f, 50.0f, 56.0f, 81.0f, 80.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
    drawBuildingTop(40.0f, 80.0f, 51.0f, 82.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawBuilding(38.0f, 50.0f, 52.0f, 80.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(40, 54, 6, 3, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawSideWindowGrid(53, 54, 6, 1, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(42, 50, 1, 3, 0, 0, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);


    // --------------------  Building8 --------------------
    drawSideBuildingTop(31.0f, 80.0f, 35.0f, 83.0f, 82.0f, 0.2f, 0.4f, 0.6f, 0.2f, 0.2f, 0.2f);
    drawBuildingSide(32.0f, 50.0f, 36.0f, 81.0f, 80.0f, 0.2f, 0.4f, 0.6f, 0.2f, 0.2f, 0.2f);
    drawBuildingTop(20.0f, 80.0f, 31.0f, 82.0f, 0.4f, 0.6f, 0.8f, 0.2f, 0.2f, 0.2f);
    drawBuilding(18.0f, 50.0f, 32.0f, 80.0f, 0.3f, 0.5f, 0.7f, 0.2f, 0.2f, 0.2f);
    drawWindowGrid(20, 54, 6, 3, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawSideWindowGrid(33, 54, 6, 1, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(22, 50, 1, 3, 0, 0, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);

    // --------------------  Building6 --------------------

    drawSideBuildingTop(59.0f, 70.0f, 65.0f, 74.0f, 73.0f, 0.361f, 0.275f, 0.224f, 0.506f, 0.322f, 0.235f);
    drawBuildingSide(60.0f, 50.0f, 66.0f, 71.0f, 70.0f, 0.361f, 0.275f, 0.224f, 0.506f, 0.322f, 0.235f);
    drawBuildingTop(51.0f, 70.0f, 59.0f, 73.0f, 0.596f, 0.388f, 0.275f, 0.506f, 0.322f, 0.235f);
    drawBuilding(50.0f, 50.0f, 60.0f, 70.0f, 0.596f, 0.388f, 0.275f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(52, 58, 3, 2, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawSideWindowGrid(62, 54, 4, 1, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(53, 50, 2, 2, 0, 0, 1.0f, 0.9f, 0.6f, 1.0f, 0.9f, 0.6f);

    // --------------------  Building5 --------------------

    drawBuildingSide(75.0f, 50.0f, 80.0f, 70.0f, 67.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
    drawBuilding(67.0f, 50.0f, 75.0f, 67.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(69, 54, 3, 2, 1.5f, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);

    glColor3f(0.506f, 0.322f, 0.235f); // Window color
    glBegin(GL_POLYGON);
    glVertex2i(67, 67);
    glVertex2i(75, 67);
    glVertex2i(80, 70);
    glVertex2i(72, 70);
    glEnd();

    drawTree(10.0f, 50.0f, 11.0f, 63.0f); // Original tree
    drawTree(38.0f, 50.0f, 39.0f, 60.0f); // 2nd tree
    drawTree(45.0f, 50.0f);               // 3rd tree
    drawTree(83.0f, 50.0f);               // 4th tree
    drawTree(89.0f, 50.0f);               // 4th tree

    drawTrain(trainX);
//    drawTrain2(trainX2);
    drawBoat(boatX, 5.0f);
    drawMiniCar();
    drawTruck();
    drawTaxi();
    drawMegendaBus();
    drawPlane2(75.0f);

    glutSwapBuffers();
}

//Animation Function ID: ANM11
void drawDayRainScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    drawBorder();
    drawRiver(0.682f, 0.863f, 0.949f);
    drawSky(0.6f, 0.7f, 0.75f);
    drawRailPath();
    drawCloud(cloudX1, 85.0f, 1.0f, 0.4f, 0.4f, 0.4f);
    drawCloud(cloudX2, 90.0f, 1.2f, 0.65f, 0.65f, 0.65);
    drawCloud(cloudX3, 88.0f, 0.8f, 0.2f, 0.2f, 0.2f);
    drawCloud(10, 77.0f, 0.9f, 0.25f, 0.25f, 0.35f);
    drawCloud(70, 75.0f, 0.9f, 0.25f, 0.25f, 0.35f);

        // --------------------  Building3 --------------------

    drawSideBuildingTop(91.0f, 80.0f, 95.0f, 83.0f, 82.0f, 0.4f, 0.5f, 0.6f, 0.2f, 0.3f, 0.4f);
    drawBuildingSide(92.0f, 50.0f, 96.0f, 81.0f, 80.0f, 0.4f, 0.5f, 0.6f, 0.2f, 0.3f, 0.4f);
    drawBuildingTop(80.0f, 80.0f, 91.0f, 82.0f, 0.5f, 0.6f, 0.7f, 0.2f, 0.3f, 0.4f);
    drawBuilding(78.0f, 50.0f, 92.0f, 80.0f, 0.5f, 0.6f, 0.7f, 0.2f, 0.3f, 0.4f);
    drawWindowGrid(80, 54, 6, 3, 2, 2, 0.2f, 0.3f, 0.4f, 0.2f, 0.3f, 0.4f);
    drawSideWindowGrid(93, 54, 6, 1, 2, 2, 0.2f, 0.3f, 0.4f, 0.2f, 0.3f, 0.4f);
    drawDoorGrid(82, 50, 1, 3, 0, 0, 0.2f, 0.3f, 0.4f, 0.2f, 0.3f, 0.4f);

    // --------------------  Building1 --------------------
    drawBuildingSide(94.0f, 50.0f, 96.0f, 71.0f, 70.0f, 0.463f, 0.286f, 0.216f, 0.506f, 0.322f, 0.235f);
    drawBuilding(90.0f, 50.0f, 94.0f, 70.0f, 0.737f, 0.435f, 0.294f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(91, 55, 4, 1, 0, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
    drawDoorGrid(91, 50, 1, 1, 1, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);

    // --------------------  Building2 --------------------

    drawBuilding(96.0f, 50.0f, 100.0f, 75.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(97, 55, 5, 1, 0, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
    drawDoorGrid(97, 50, 1, 1, 1, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);

    // -------------------- Hotel Building4 --------------------

    drawBuilding(65.0f, 50.0f, 81.0f, 85.0f, 0.75f, 0.65f, 0.55f, 0.45f, 0.35f, 0.25f);
    drawWindowGrid(66 + 0, 58, 6, 5, 1, 2, 0.45f, 0.35f, 0.25f, 0.55f, 0.45f, 0.35f);  // Added one more column (5 windows wide)
    drawDoorGrid(74, 50, 2, 1, 0, 1, 0.3f, 0.25f, 0.2f, 0.4f, 0.35f, 0.3f);  // Shifted door 4 units right from 70 to 74

    // -------------------- Skyscraper Building9 --------------------

    drawSideBuildingTop(16.0f, 140.0f, 20.0f, 144.0f, 143.0f, 0.18f, 0.3f, 0.45f, 0.1f, 0.1f, 0.1f);
    drawBuildingSide(17.0f, 50.0f, 21.0f, 142.0f, 140.0f, 0.18f, 0.3f, 0.45f, 0.1f, 0.1f, 0.1f);
    drawBuildingTop(0.0f, 140.0f, 16.0f, 143.0f, 0.22f, 0.4f, 0.6f, 0.1f, 0.1f, 0.1f);
    drawBuilding(-2.0f, 50.0f, 17.0f, 140.0f, 0.22f, 0.4f, 0.6f, 0.1f, 0.1f, 0.1f);
    drawWindowGrid(1, 55, 11, 4, 2, 3, 0.75f, 0.9f, 1.0f, 0.15f, 0.15f, 0.15f);
    drawSideWindowGrid(18, 55, 11, 1, 2, 3, 0.75f, 0.9f, 1.0f, 0.15f, 0.15f, 0.15f);
    drawDoorGrid(5, 50, 1, 2, 3, 0, 0.25f, 0.2f, 0.15f, 0.1f, 0.1f, 0.1f);

    // --------------------  Building7 --------------------

    drawSideBuildingTop(51.0f, 80.0f, 55.0f, 83.0f, 82.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
    drawBuildingSide(52.0f, 50.0f, 56.0f, 81.0f, 80.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
    drawBuildingTop(40.0f, 80.0f, 51.0f, 82.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawBuilding(38.0f, 50.0f, 52.0f, 80.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(40, 54, 6, 3, 2, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
    drawSideWindowGrid(53, 54, 6, 1, 2, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
    drawDoorGrid(42, 50, 1, 3, 0, 0, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);


    // --------------------  Building8 --------------------
    drawSideBuildingTop(31.0f, 80.0f, 35.0f, 83.0f, 82.0f, 0.2f, 0.4f, 0.6f, 0.2f, 0.2f, 0.2f);
    drawBuildingSide(32.0f, 50.0f, 36.0f, 81.0f, 80.0f, 0.2f, 0.4f, 0.6f, 0.2f, 0.2f, 0.2f);
    drawBuildingTop(20.0f, 80.0f, 31.0f, 82.0f, 0.4f, 0.6f, 0.8f, 0.2f, 0.2f, 0.2f);
    drawBuilding(18.0f, 50.0f, 32.0f, 80.0f, 0.3f, 0.5f, 0.7f, 0.2f, 0.2f, 0.2f);
    drawWindowGrid(20, 54, 6, 3, 2, 2, 0.75f, 0.9f, 1.0f, 0.1f, 0.1f, 0.1f);
    drawSideWindowGrid(33, 54, 6, 1, 2, 2, 0.75f, 0.9f, 1.0f, 0.1f, 0.1f, 0.1f);
    drawDoorGrid(22, 50, 1, 3, 0, 0, 0.25f, 0.2f, 0.15f, 0.1f, 0.1f, 0.1f);

    // --------------------  Building6 --------------------

    drawSideBuildingTop(59.0f, 70.0f, 65.0f, 74.0f, 73.0f, 0.361f, 0.275f, 0.224f, 0.506f, 0.322f, 0.235f);
    drawBuildingSide(60.0f, 50.0f, 66.0f, 71.0f, 70.0f, 0.361f, 0.275f, 0.224f, 0.506f, 0.322f, 0.235f);
    drawBuildingTop(51.0f, 70.0f, 59.0f, 73.0f, 0.596f, 0.388f, 0.275f, 0.506f, 0.322f, 0.235f);
    drawBuilding(50.0f, 50.0f, 60.0f, 70.0f, 0.596f, 0.388f, 0.275f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(52, 58, 3, 2, 2, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
    drawSideWindowGrid(62, 54, 4, 1, 2, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);
    drawDoorGrid(53, 50, 2, 2, 0, 0, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);


    // --------------------  Building5 --------------------

    drawBuildingSide(75.0f, 50.0f, 80.0f, 70.0f, 67.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
    drawBuilding(67.0f, 50.0f, 75.0f, 67.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(69, 54, 3, 2, 1.5, 2, 0.506f, 0.322f, 0.235f, 0.506f, 0.322f, 0.235f);

    glColor3f(0.506f, 0.322f, 0.235f); // Window color
    glBegin(GL_POLYGON);
    glVertex2i(67, 67);
    glVertex2i(75, 67);
    glVertex2i(80, 70);
    glVertex2i(72, 70);
    glEnd();

    drawTree(10.0f, 50.0f, 11.0f, 63.0f); // Original tree
    drawTree(38.0f, 50.0f, 39.0f, 60.0f); // 2nd tree
    drawTree(45.0f, 50.0f);               // 3rd tree
    drawTree(83.0f, 50.0f);               // 4th tree
    drawTree(89.0f, 50.0f);               // 4th tree


    drawRain();
    drawSplashes();
    drawLightningFlash();
    drawLightningFlash2();

    drawTrain(trainX);
    drawMiniCar();
    drawTruck();
    drawTaxi();
    drawMegendaBus();
    drawBoat(boatX, 5.0f);


    glutSwapBuffers();
}

//Animation Function ID: ANM12
void drawNightRainScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();


    drawBorder();
    drawRiver(0.376f, 0.553f, 0.769f);
    drawSky(0.05f, 0.05f, 0.2f);
    drawRailPath();
    // Dark grayish-blue clouds
    drawCloud(cloudX1, 80.0f, 1.0f, 0.3f, 0.3f, 0.4f);
    drawCloud(cloudX2, 85.0f, 1.2f, 0.35f, 0.35f, 0.45f);
    drawCloud(cloudX3, 78.0f, 0.9f, 0.25f, 0.25f, 0.35f);
    drawCloud(60, 70.0f, 0.9f, 0.25f, 0.25f, 0.35f);
    drawCloud(20, 80.0f, 0.9f, 0.25f, 0.25f, 0.35f);

     // --------------------  Building3 --------------------

    drawSideBuildingTop(91.0f, 80.0f, 95.0f, 83.0f, 82.0f, 0.4f, 0.5f, 0.6f, 0.2f, 0.3f, 0.4f);
    drawBuildingSide(92.0f, 50.0f, 96.0f, 81.0f, 80.0f, 0.4f, 0.5f, 0.6f, 0.2f, 0.3f, 0.4f);
    drawBuildingTop(80.0f, 80.0f, 91.0f, 82.0f, 0.5f, 0.6f, 0.7f, 0.2f, 0.3f, 0.4f);
    drawBuilding(78.0f, 50.0f, 92.0f, 80.0f, 0.5f, 0.6f, 0.7f, 0.2f, 0.3f, 0.4f);
    drawWindowGrid(80, 54, 6, 3, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawSideWindowGrid(93, 54, 6, 1, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(82, 50, 1, 3, 0, 0, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);


    // --------------------  Building1 --------------------
    drawBuildingSide(94.0f, 50.0f, 96.0f, 71.0f, 70.0f, 0.463f, 0.286f, 0.216f, 0.506f, 0.322f, 0.235f);
    drawBuilding(90.0f, 50.0f, 94.0f, 70.0f, 0.737f, 0.435f, 0.294f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(91, 55, 4, 1, 0, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(91, 50, 1, 1, 1, 2, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);

    // --------------------  Building2 --------------------

    drawBuilding(96.0f, 50.0f, 100.0f, 75.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(97, 55, 5, 1, 0, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(97, 50, 1, 1, 1, 2, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);

    // -------------------- Hotel Building4 --------------------

    drawBuilding(65.0f, 50.0f, 81.0f, 85.0f, 0.75f, 0.65f, 0.55f, 0.45f, 0.35f, 0.25f);
    drawWindowGrid(66, 58, 6, 5, 1, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(74, 50, 2, 1, 0, 1, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);

    // -------------------- Skyscraper Building9 --------------------

    drawSideBuildingTop(16.0f, 140.0f, 20.0f, 144.0f, 143.0f, 0.18f, 0.3f, 0.45f, 0.1f, 0.1f, 0.1f);
    drawBuildingSide(17.0f, 50.0f, 21.0f, 142.0f, 140.0f, 0.18f, 0.3f, 0.45f, 0.1f, 0.1f, 0.1f);
    drawBuildingTop(0.0f, 140.0f, 16.0f, 143.0f, 0.22f, 0.4f, 0.6f, 0.1f, 0.1f, 0.1f);
    drawBuilding(-2.0f, 50.0f, 17.0f, 140.0f, 0.22f, 0.4f, 0.6f, 0.1f, 0.1f, 0.1f);
    drawWindowGrid(1, 55, 11, 4, 2, 3, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawSideWindowGrid(18, 55, 11, 1, 2, 3, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(5, 50, 1, 2, 3, 0, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);

    // --------------------  Building7 --------------------

    drawSideBuildingTop(51.0f, 80.0f, 55.0f, 83.0f, 82.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
    drawBuildingSide(52.0f, 50.0f, 56.0f, 81.0f, 80.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
    drawBuildingTop(40.0f, 80.0f, 51.0f, 82.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawBuilding(38.0f, 50.0f, 52.0f, 80.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(40, 54, 6, 3, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawSideWindowGrid(53, 54, 6, 1, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(42, 50, 1, 3, 0, 0, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);


    // --------------------  Building8 --------------------
    drawSideBuildingTop(31.0f, 80.0f, 35.0f, 83.0f, 82.0f, 0.2f, 0.4f, 0.6f, 0.2f, 0.2f, 0.2f);
    drawBuildingSide(32.0f, 50.0f, 36.0f, 81.0f, 80.0f, 0.2f, 0.4f, 0.6f, 0.2f, 0.2f, 0.2f);
    drawBuildingTop(20.0f, 80.0f, 31.0f, 82.0f, 0.4f, 0.6f, 0.8f, 0.2f, 0.2f, 0.2f);
    drawBuilding(18.0f, 50.0f, 32.0f, 80.0f, 0.3f, 0.5f, 0.7f, 0.2f, 0.2f, 0.2f);
    drawWindowGrid(20, 54, 6, 3, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawSideWindowGrid(33, 54, 6, 1, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(22, 50, 1, 3, 0, 0, 1.0f, 0.9f, 0.6f, 0.8f, 0.7f, 0.2f);

    // --------------------  Building6 --------------------

    drawSideBuildingTop(59.0f, 70.0f, 65.0f, 74.0f, 73.0f, 0.361f, 0.275f, 0.224f, 0.506f, 0.322f, 0.235f);
    drawBuildingSide(60.0f, 50.0f, 66.0f, 71.0f, 70.0f, 0.361f, 0.275f, 0.224f, 0.506f, 0.322f, 0.235f);
    drawBuildingTop(51.0f, 70.0f, 59.0f, 73.0f, 0.596f, 0.388f, 0.275f, 0.506f, 0.322f, 0.235f);
    drawBuilding(50.0f, 50.0f, 60.0f, 70.0f, 0.596f, 0.388f, 0.275f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(52, 58, 3, 2, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawSideWindowGrid(62, 54, 4, 1, 2, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);
    drawDoorGrid(53, 50, 2, 2, 0, 0, 1.0f, 0.9f, 0.6f, 1.0f, 0.9f, 0.6f);

    // --------------------  Building5 --------------------

    drawBuildingSide(75.0f, 50.0f, 80.0f, 70.0f, 67.0f, 0.624f, 0.439f, 0.302f, 0.506f, 0.322f, 0.235f);
    drawBuilding(67.0f, 50.0f, 75.0f, 67.0f, 0.839f, 0.600f, 0.388f, 0.506f, 0.322f, 0.235f);
    drawWindowGrid(69, 54, 3, 2, 1.5f, 2, 1.0f, 1.0f, 0.6f, 0.8f, 0.8f, 0.2f);

    glColor3f(0.506f, 0.322f, 0.235f); // Window color
    glBegin(GL_POLYGON);
    glVertex2i(67, 67);
    glVertex2i(75, 67);
    glVertex2i(80, 70);
    glVertex2i(72, 70);
    glEnd();

    drawTree(10.0f, 50.0f, 11.0f, 63.0f); // Original tree
    drawTree(38.0f, 50.0f, 39.0f, 60.0f); // 2nd tree
    drawTree(45.0f, 50.0f);               // 3rd tree
    drawTree(83.0f, 50.0f);               // 4th tree
    drawTree(89.0f, 50.0f);               // 4th tree

    drawRain();
    drawSplashes();
    drawLightningFlash();
    drawLightningFlash2();

    drawBoat(boatX, 5.0f);
    drawTrain(trainX);

    drawMiniCar();
    drawTruck();
    drawTaxi();
    drawMegendaBus();
    drawPlane2(65);

    glutSwapBuffers();
}



// ================= HADIN CITY-ONLY APPLICATION ENTRY =================
// This small application wrapper runs only the City scene.
// The City drawing/animation code above is retained from the original source.

void displayCityOnly() {
    if (isNight && isRaining) {
        drawNightRainScene();
    } else if (isNight) {
        drawNightScene();
    } else if (isRaining) {
        drawDayRainScene();
    } else {
        drawDayScene();
    }
}

void resizeCityOnly(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 100.0, 0.0, 90.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void keyboardCityOnly(unsigned char key, int, int) {
    switch (key) {
        case 'n': case 'N': isNight = true; nightLight = true; break;
        case 'd': case 'D': isNight = false; nightLight = false; break;
        case 'r': case 'R': isRaining = true; break;
        case 's': case 'S': isRaining = false; break;
        case '+': rainSpeed += 0.1f; if (rainSpeed > 5.0f) rainSpeed = 5.0f; break;
        case '-': rainSpeed -= 0.1f; if (rainSpeed < 0.1f) rainSpeed = 0.1f; break;
        case '1':
            cloudSpeed = maxCloudSpeed;
            planeSpeed *= 2.0f; planeSpeed2 *= 2.0f;
            trainSpeed *= 2.0f; boatSpeed *= 2.0f;
            carSpeed1 *= 2.0f; carSpeed2 *= 2.0f;
            carSpeed3 *= 2.0f; carSpeed4 *= 2.0f;
            break;
        case '2':
            cloudSpeed = minCloudSpeed;
            planeSpeed *= 0.5f; planeSpeed2 *= 0.5f;
            trainSpeed *= 0.5f; boatSpeed *= 0.5f;
            carSpeed1 *= 0.5f; carSpeed2 *= 0.5f;
            carSpeed3 *= 0.5f; carSpeed4 *= 0.5f;
            break;
        case '3':
            cloudSpeed = normalCloudSpeed;
            planeSpeed = 0.2f; planeSpeed2 = 0.4f;
            trainSpeed = 1.0f; boatSpeed = 0.3f;
            carSpeed1 = 0.5f; carSpeed2 = -0.4f;
            carSpeed3 = 0.6f; carSpeed4 = -0.5f;
            rainSpeed = 0.6f;
            break;
        case 27: std::exit(0);
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    std::srand(static_cast<unsigned int>(std::time(0)));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1280, 720);
    glutInitWindowPosition(100, 60);
    glutCreateWindow("Four Shades of Living - Hadin City Scene");

    glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
    initRain();

    glutDisplayFunc(displayCityOnly);
    glutReshapeFunc(resizeCityOnly);
    glutKeyboardFunc(keyboardCityOnly);

    glutTimerFunc(0, updateClouds, 0);
    glutTimerFunc(0, updateRain, 0);
    glutTimerFunc(0, updatePlane, 0);
    glutTimerFunc(0, updateTrain, 0);
    glutTimerFunc(0, updateBoat, 0);
    glutTimerFunc(0, updateCars, 0);
    glutTimerFunc(0, updateLightning, 0);
    glutTimerFunc(0, updateLightning2, 0);

    glutMainLoop();
    return 0;
}

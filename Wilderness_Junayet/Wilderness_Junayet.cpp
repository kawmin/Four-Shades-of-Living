// ============================================================
//  Four Shades of Living - Wilderness (Camp) Scene
//  Author : Junayet
//  Scene  : Camp site with tents, campfire, river, boat,
//           mountains, trees, day / night / rain
//  Build  : C++ / OpenGL (GLUT), Windows (Code::Blocks)
//  Sound  : Junayet.wav must be in the same folder as the .exe
// ============================================================
#include <iostream>
#include <cstdlib>
#include <cmath>
#include <fstream>
#include <windows.h>
#include <mmsystem.h>
#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>
#define MAX_RAINDROPS 600
#define MAX_SPLASHES 200
#define PI 3.1416

// ---------- shared state (used only by this scene) ----------
bool isNight = false;
bool isRaining = false;
float rainTargetYMin = 0.0f;
float rainTargetYMax = 50.0f;

// clouds
float cloudX1 = 0.0f;
float cloudX2 = 30.0f;
float cloudX3 = 60.0f;
float cloudSpeed = 0.04f;

// plane
float planeX = -20.0f;
float planeSpeed = 0.2f;
float planeX2 = 120.0f;
float planeSpeed2 = 0.4f;

// ---------- basic shape helpers ----------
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

// ---------- rain ----------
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

// ================= Start Junayet =================

//for boat
float boatX_A = 0.0f;
bool movingRight_A = true; // Direction flag
bool boatMoving = true;

float tree1_X_A = 0.0;
float treeSpeed1_A = 0.01f; // First car speed
bool moveTreeRight_A = true;




void DownGround() {
    glColor3f(0.12f, 0.55f, 0.43f); //backgren
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(100.0f, 0.0f);
    glVertex2f(100.0f, 55.0f);
    glVertex2f(0.0f, 55.0f);
    glEnd();
}

void UpperSky(float r, float g, float b) {
    glColor3f(r, g, b);

    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 55.0f);
    glVertex2f(100.0f, 55.0f);
    glVertex2f(100.0f, 80.0f);
    glVertex2f(0.0f, 80.0f);
    glEnd();
}

void LTree1() {

    // Draw tree trunk (brown rectangle)
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown
    glBegin(GL_QUADS);
    glVertex2f(3.0f, 0.0f);
    glVertex2f(5.0f, 0.0f);
    glVertex2f(5.0f, 40.0f);
    glVertex2f(3.0f, 40.0f);
    glEnd();
    glColor3f(0.5137f, 0.3059f, 0.3059f); // lBrown
    glBegin(GL_QUADS);
    glVertex2f(4.0f, 0.0f);
    glVertex2f(5.0f, 0.0f);
    glVertex2f(5.0f, 40.0f);
    glVertex2f(4.0f, 40.0f);
    glEnd();

    glPushMatrix();
    glTranslatef(tree1_X_A, 0.0f, 0.0f); // Move car onto road (Y=26.0f is road level)

    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 40.0f);
    glVertex2f(4.0f, 38.0f);
    glVertex2f(19.0f, 40.0f);
    glVertex2f(14.0f, 50.0f);
    glVertex2f(0.0f, 50.0f);
    glVertex2f(-3.0f, 45.0f);
    glEnd();

    glColor3f(0.07f, 0.32f, 0.27f);// ldGreen
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 50.0f);
    glVertex2f(4.0f, 48.0f);
    glVertex2f(14.5f, 50.0f);
    glVertex2f(10.0f, 60.0f);
    glVertex2f(1.5f, 60.0f);
    glVertex2f(0.0f, 57.0f);
    glVertex2f(-2.0f, 53.0f);
    glEnd();

    glColor3f(0.09f, 0.38f, 0.33f);// lldGreen
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 60.0f);
    glVertex2f(4.0f, 58.0f);
    glVertex2f(10.5f, 60.0f);
    glVertex2f(4.0f, 70.0f);
    glVertex2f(0.0f, 60.0f);
    glEnd();

    glPopMatrix();

}

void LTree2() {

    // Draw tree trunk (brown rectangle)
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown
    glBegin(GL_QUADS);
    glVertex2f(15.0f, 30.0f);
    glVertex2f(17.0f, 30.0f);
    glVertex2f(17.0f, 55.0f);
    glVertex2f(15.0f, 55.0f);
    glEnd();
    glColor3f(0.5137f, 0.3059f, 0.3059f); // lBrown
    glBegin(GL_QUADS);
    glVertex2f(16.0f, 30.0f);
    glVertex2f(17.0f, 30.0f);
    glVertex2f(17.0f, 55.0f);
    glVertex2f(16.0f, 55.0f);
    glEnd();

    glPushMatrix();
    glTranslatef(tree1_X_A, 0.0f, 0.0f); // Move car onto road (Y=26.0f is road level)

    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(8.0f, 55.0f);
    glVertex2f(16.0f, 50.0f);
    glVertex2f(27.0f, 55.0f);
    glVertex2f(23.0f, 64.0f);
    glVertex2f(11.0f, 64.0f);
    glVertex2f(8.0f, 55.0f);
    glEnd();

    glColor3f(0.07f, 0.32f, 0.27f);// ldGreen
    glBegin(GL_POLYGON);
    glVertex2f(10.0f, 64.0f);
    glVertex2f(16.0f, 62.0f);
    glVertex2f(24.5f, 64.0f);
    glVertex2f(20.0f, 70.0f);
    glVertex2f(14.0f, 70.0f);
    glVertex2f(10.0f, 64.0f);
    glEnd();

    glColor3f(0.09f, 0.38f, 0.33f);// lldGreen
    glBegin(GL_POLYGON);
    glVertex2f(12.0f, 70.0f);
    glVertex2f(16.0f, 68.0f);
    glVertex2f(21.0f, 70.0f);
    glVertex2f(16.0f, 75.0f);
    glVertex2f(12.0f, 70.0f);
    glEnd();

    glPopMatrix();

}

void LTree3() {

    // Draw tree trunk (brown rectangle)
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown
    glBegin(GL_QUADS);
    glVertex2f(24.0f, 43.0f);
    glVertex2f(25.0f, 43.0f);
    glVertex2f(25.0f, 60.0f);
    glVertex2f(24.0f, 60.0f);
    glEnd();
    glColor3f(0.5137f, 0.3059f, 0.3059f); // lBrown
    glBegin(GL_QUADS);
    glVertex2f(24.5f, 43.0f);
    glVertex2f(25.0f, 43.0f);
    glVertex2f(25.0f, 60.0f);
    glVertex2f(24.5f, 60.0f);
    glEnd();

    glPushMatrix();
    glTranslatef(tree1_X_A, 0.0f, 0.0f); // Move car onto road (Y=26.0f is road level)
    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(18.0f, 60.0f);
    glVertex2f(24.5f, 58.0f);
    glVertex2f(32.0f, 60.0f);
    glVertex2f(29.0f, 65.0f);
    glVertex2f(20.0f, 65.0f);
    glVertex2f(18.0f, 60.0f);
    glEnd();

    glColor3f(0.07f, 0.32f, 0.27f);// ldGreen
    glBegin(GL_POLYGON);
    glVertex2f(19.0f, 65.0f);
    glVertex2f(24.5f, 63.0f);
    glVertex2f(30.0f, 65.0f);
    glVertex2f(27.0f, 70.0f);
    glVertex2f(22.0f, 70.0f);
    glVertex2f(19.0f, 65.0f);
    glEnd();

    glColor3f(0.09f, 0.38f, 0.33f);// lldGreen
    glBegin(GL_POLYGON);
    glVertex2f(21.0f, 70.0f);
    glVertex2f(24.5f, 68.0f);
    glVertex2f(28.0f, 70.0f);
    glVertex2f(24.5f, 75.0f);
    glVertex2f(21.0f, 70.0f);
    glEnd();

    glPopMatrix();
    //TRUNKS1
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown
    glBegin(GL_QUADS);
    glVertex2f(20.0f, 42.0f);
    glVertex2f(21.0f, 42.0f);
    glVertex2f(21.0f, 55.0f);
    glVertex2f(20.0f, 55.0f);
    glEnd();
    glColor3f(0.5137f, 0.3059f, 0.3059f); // lBrown
    glBegin(GL_QUADS);
    glVertex2f(20.5f, 42.0f);
    glVertex2f(21.0f, 42.0f);
    glVertex2f(21.0f, 55.0f);
    glVertex2f(20.5f, 55.0f);
    glEnd();
    //backtree

    glPushMatrix();
    glTranslatef(tree1_X_A, 0.0f, 0.0f); // Move car onto road (Y=26.0f is road level)
    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(3.0f, 65.0f);
    glVertex2f(9.0f, 60.0f);
    glVertex2f(15.0f, 65.0f);
    glVertex2f(12.0f, 67.0f);
    glVertex2f(5.0f, 67.0f);
    glVertex2f(3.0f, 65.0f);
    glEnd();

    glColor3f(0.07f, 0.32f, 0.27f);// ldGreen
    glBegin(GL_POLYGON);
    glVertex2f(4.0f, 67.0f);
    glVertex2f(9.0f, 66.0f);
    glVertex2f(13.0f, 67.0f);
    glVertex2f(11.0f, 71.0f);
    glVertex2f(6.0f, 71.0f);
    glVertex2f(4.0f, 67.0f);
    glEnd();

    glColor3f(0.09f, 0.38f, 0.33f);// lldGreen
    glBegin(GL_POLYGON);
    glVertex2f(5.0f, 71.0f);
    glVertex2f(9.0f, 70.0f);
    glVertex2f(12.5f, 71.0f);
    glVertex2f(9.0f, 75.0f);
    glVertex2f(5.0f, 71.0f);
    glEnd();

    glPopMatrix();

}

//bush_A
void Bush_A() {
    glColor3f(0.07f, 0.32f, 0.27f);// ldGreen
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(11.0f, 0.0f);
    glVertex2f(17.0f, 7.0f);
    glVertex2f(13.0f, 5.0f);
    glVertex2f(15.0f, 10.0f);
    glVertex2f(9.0f, 8.0f);
    glVertex2f(12.0f, 13.0f);
    glVertex2f(8.0f, 11.0f);
    glVertex2f(6.0f, 18.0f);
    glVertex2f(2.0f, 10.0f);
    glVertex2f(0.0f, 13.0f);
    glVertex2f(0.0f, 0.0f);
    glEnd();
    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(11.0f, 0.0f);
    glVertex2f(15.0f, 5.0f);
    glVertex2f(10.0f, 3.0f);
    glVertex2f(11.0f, 8.0f);
    glVertex2f(7.0f, 5.0f);
    glVertex2f(6.0f, 16.0f);
    glVertex2f(2.0f, 5.0f);
    glVertex2f(1.0f, 10.0f);
    glVertex2f(0.0f, 8.0f);
    glVertex2f(0.0f, 0.0f);
    glEnd();

    //bush_A2
    glColor3f(0.07f, 0.32f, 0.27f);// ldGreen
    glBegin(GL_POLYGON);
    glVertex2f(12.0f, 30.0f);
    glVertex2f(20.0f, 30.0f);
    glVertex2f(21.0f, 35.0f);
    glVertex2f(19.0f, 33.0f);
    glVertex2f(19.0f, 38.0f);
    glVertex2f(16.0f, 33.0f);
    glVertex2f(14.0f, 37.0f);
    glVertex2f(13.0f, 33.0f);
    glVertex2f(11.0f, 36.0f);
    glVertex2f(12.0f, 30.0f);

    glEnd();
    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(12.0f, 30.0f);
    glVertex2f(20.0f, 30.0f);
    glVertex2f(21.0f, 33.0f);
    glVertex2f(19.0f, 32.0f);
    glVertex2f(20.0f, 35.0f);
    glVertex2f(17.0f, 32.0f);
    glVertex2f(16.0f, 37.0f);
    glVertex2f(15.0f, 33.0f);
    glVertex2f(12.0f, 36.0f);
    glVertex2f(13.0f, 32.0f);
    glVertex2f(10.0f, 34.0f);
    glVertex2f(12.0f, 30.0f);
    glEnd();
    //bush_A3
    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(20.0f, 42.0f);
    glVertex2f(21.0f, 42.0f);
    glVertex2f(23.0f, 45.0f);
    glVertex2f(21.0f, 44.0f);
    glVertex2f(20.5f, 47.0f);
    glVertex2f(20.0f, 44.0f);
    glVertex2f(18.0f, 45.0f);
    glVertex2f(20.0f, 42.0f);
    glEnd();

    //bush_A4r
    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(90.0f, 50.0f);
    glVertex2f(93.0f, 50.0f);
    glVertex2f(94.0f, 52.0f);
    glVertex2f(92.0f, 51.0f);
    glVertex2f(91.5f, 53.0f);
    glVertex2f(91.0f, 51.0f);
    glVertex2f(89.0f, 52.0f);
    glVertex2f(90.0f, 50.0f);
    glEnd();

    //bush_A5r
    glColor3f(0.07f, 0.32f, 0.27f);// ldGreen
    glBegin(GL_POLYGON);
    glVertex2f(85.0f, 40.0f);
    glVertex2f(90.0f, 40.0f);
    glVertex2f(90.0f, 44.0f);
    glVertex2f(87.0f, 40.0f);
    glVertex2f(86.5f, 44.0f);
    glVertex2f(85.0f, 40.0f);
    glEnd();

    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(85.0f, 40.0f);
    glVertex2f(90.0f, 40.0f);
    glVertex2f(92.0f, 44.0f);
    glVertex2f(89.0f, 42.0f);
    glVertex2f(88.0f, 45.0f);
    glVertex2f(87.0f, 42.0f);
    glVertex2f(83.0f, 44.0f);
    glVertex2f(85.0f, 40.0f);
    glEnd();

    //bush_A6r
    glColor3f(0.07f, 0.32f, 0.27f);// ldGreen
    glBegin(GL_POLYGON);
    glVertex2f(88.0f, 0.0f);
    glVertex2f(100.0f, 0.0f);
    glVertex2f(100.0f, 10.0f);
    glVertex2f(99.0f, 11.0f);
    glVertex2f(96.0f, 8.0f);
    glVertex2f(94.0f, 12.0f);
    glVertex2f(90.0f, 5.0f);
    glVertex2f(86.0f, 6.0f);
    glVertex2f(88.0f, 0.0f);
    glEnd();

    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(90.0f, 0.0f);
    glVertex2f(100.0f, 0.0f);
    glVertex2f(100.0f, 5.0f);
    glVertex2f(98.0f, 8.0f);
    glVertex2f(95.0f, 4.0f);
    glVertex2f(93.0f, 10.0f);
    glVertex2f(90.0f, 4.0f);
    glVertex2f(85.0f, 5.0f);
    glVertex2f(90.0f, 0.0f);
    glEnd();
}

//Mountain
void Mountain() {
    glColor3f(0.18f, 0.25f, 0.35f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 55.0f);
    glVertex2f(30.0f, 55.0f);
    glVertex2f(30.0f, 60.0f);
    glVertex2f(0.0f, 60.0f);
    glEnd();
    glColor3f(0.09f, 0.14f, 0.20f);
    glBegin(GL_POLYGON);
    glVertex2f(22.0f, 55.0f);
    glVertex2f(44.0f, 55.0f);
    glVertex2f(33.5f, 65.0f);
    glVertex2f(22.0f, 55.0f);
    glEnd();
    glColor3f(0.18f, 0.25f, 0.35f);
    glBegin(GL_POLYGON);
    glVertex2f(30.0f, 55.0f);
    glVertex2f(50.0f, 55.0f);
    glVertex2f(40.0f, 63.0f);
    glVertex2f(30.0f, 55.0f);
    glEnd();

    glColor3f(0.18f, 0.25f, 0.35f);
    glBegin(GL_POLYGON);
    glVertex2f(80.0f, 55.0f);
    glVertex2f(100.0f, 55.0f);
    glVertex2f(100.0f, 60.0f);
    glVertex2f(80.0f, 60.0f);
    glEnd();
    glColor3f(0.18f, 0.25f, 0.35f);
    glBegin(GL_POLYGON);
    glVertex2f(65.0f, 55.0f);
    glVertex2f(85.0f, 55.0f);
    glVertex2f(75.0f, 66.0f);

    glEnd();
    glColor3f(0.09f, 0.14f, 0.20f);
    glBegin(GL_POLYGON);
    glVertex2f(59.0f, 55.0f);
    glVertex2f(81.0f, 55.0f);
    glVertex2f(70.0f, 65.0f);
    glVertex2f(59.0f, 55.0f);
    glEnd();
    glColor3f(0.18f, 0.25f, 0.35f);
    glBegin(GL_POLYGON);
    glVertex2f(45.0f, 55.0f);
    glVertex2f(68.0f, 55.0f);
    glVertex2f(55.0f, 69.0f);
    glVertex2f(45.0f, 55.0f);
    glEnd();

    glColor3f(0.32f, 0.44f, 0.52f);
    glBegin(GL_POLYGON);
    glVertex2f(35.0f, 55.0f);
    glVertex2f(65.0f, 55.0f);
    glVertex2f(50.0f, 70.0f);
    glVertex2f(35.0f, 55.0f);
    glEnd();

}

void RTree3() {

    // Draw tree trunk (brown rectangle)
    glColor3f(0.5137f, 0.3059f, 0.3059f); // lBrown
    glBegin(GL_QUADS);
    glVertex2f(81.0f, 49.0f);
    glVertex2f(82.0f, 49.0f);
    glVertex2f(82.0f, 60.0f);
    glVertex2f(81.0f, 60.0f);
    glEnd();
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown
    glBegin(GL_QUADS);
    glVertex2f(81.5f, 49.0f);
    glVertex2f(82.0f, 49.0f);
    glVertex2f(82.0f, 60.0f);
    glVertex2f(81.5f, 60.0f);
    glEnd();

    glPushMatrix();
    glTranslatef(tree1_X_A, 0.0f, 0.0f); //

    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(75.0f, 59.0f);
    glVertex2f(81.5f, 56.0f);
    glVertex2f(86.0f, 59.0f);
    glVertex2f(84.0f, 65.0f);
    glVertex2f(79.0f, 65.0f);
    glVertex2f(75.0f, 59.0f);
    glEnd();

    glColor3f(0.07f, 0.32f, 0.27f);// ldGreen
    glBegin(GL_POLYGON);
    glVertex2f(77.0f, 65.0f);
    glVertex2f(81.5f, 63.0f);
    glVertex2f(86.0f, 65.0f);
    glVertex2f(84.0f, 69.0f);
    glVertex2f(80.0f, 69.0f);
    glVertex2f(77.0f, 65.0f);
    glEnd();

    glColor3f(0.09f, 0.38f, 0.33f);// lldGreen
    glBegin(GL_POLYGON);
    glVertex2f(78.0f, 69.0f);
    glVertex2f(81.5f, 68.0f);
    glVertex2f(85.0f, 69.0f);
    glVertex2f(81.5f, 73.0f);
    glVertex2f(78.0f, 69.0f);
    glEnd();

    glPopMatrix();

    glColor3f(0.5137f, 0.3059f, 0.3059f); // lBrown
    glBegin(GL_QUADS);
    glVertex2f(84.0f, 48.0f);
    glVertex2f(85.0f, 48.0f);
    glVertex2f(85.0f, 60.0f);
    glVertex2f(84.0f, 60.0f);
    glEnd();
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown
    glBegin(GL_QUADS);
    glVertex2f(84.5f, 48.0f);
    glVertex2f(85.0f, 48.0f);
    glVertex2f(85.0f, 60.0f);
    glVertex2f(84.5f, 60.0f);
    glEnd();

    glColor3f(0.5137f, 0.3059f, 0.3059f); // lBrown
    glBegin(GL_QUADS);
    glVertex2f(91.0f, 50.0f);
    glVertex2f(92.0f, 50.0f);
    glVertex2f(92.0f, 60.0f);
    glVertex2f(91.0f, 60.0f);
    glEnd();
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown
    glBegin(GL_QUADS);
    glVertex2f(91.5f, 50.0f);
    glVertex2f(92.0f, 50.0f);
    glVertex2f(92.0f, 60.0f);
    glVertex2f(91.5f, 60.0f);
    glEnd();

}

void RTree2() {

    // Draw tree trunk (brown rectangle)
    glColor3f(0.5137f, 0.3059f, 0.3059f); // lBrown
    glBegin(GL_QUADS);
    glVertex2f(87.0f, 42.0f);
    glVertex2f(89.0f, 42.0f);
    glVertex2f(89.0f, 60.0f);
    glVertex2f(87.0f, 60.0f);
    glEnd();
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown
    glBegin(GL_QUADS);
    glVertex2f(88.0f, 42.0f);
    glVertex2f(89.0f, 42.0f);
    glVertex2f(89.0f, 60.0f);
    glVertex2f(88.0f, 60.0f);
    glEnd();

    glPushMatrix();
    glTranslatef(tree1_X_A, 0.0f, 0.0f); // Move car onto road (Y=26.0f is road level)

    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(79.0f, 59.0f);
    glVertex2f(88.0f, 56.0f);
    glVertex2f(95.0f, 59.0f);
    glVertex2f(92.0f, 66.0f);
    glVertex2f(85.0f, 66.0f);
    glVertex2f(79.0f, 59.0f);
    glEnd();

    glColor3f(0.07f, 0.32f, 0.27f);// ldGreen
    glBegin(GL_POLYGON);
    glVertex2f(81.0f, 65.0f);
    glVertex2f(88.0f, 64.0f);
    glVertex2f(93.0f, 66.0f);
    glVertex2f(90.0f, 70.0f);
    glVertex2f(85.0f, 70.0f);
    glVertex2f(81.0f, 65.0f);
    glEnd();

    glColor3f(0.09f, 0.38f, 0.33f);// lldGreen
    glBegin(GL_POLYGON);
    glVertex2f(84.0f, 70.0f);
    glVertex2f(88.0f, 69.0f);
    glVertex2f(92.0f, 70.0f);
    glVertex2f(88.0f, 75.0f);
    glVertex2f(84.0f, 70.0f);
    glEnd();

    glPopMatrix();

}

void RTree1() {

    // Draw tree trunk (brown rectangle)
    glColor3f(0.5137f, 0.3059f, 0.3059f); // lBrown
    glBegin(GL_QUADS);
    glVertex2f(95.0f, 36.0f);
    glVertex2f(97.0f, 36.0f);
    glVertex2f(97.0f, 60.0f);
    glVertex2f(95.0f, 60.0f);
    glEnd();
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown
    glBegin(GL_QUADS);
    glVertex2f(96.0f, 36.0f);
    glVertex2f(97.0f, 36.0f);
    glVertex2f(97.0f, 60.0f);
    glVertex2f(96.0f, 60.0f);
    glEnd();

    glPushMatrix();
    glTranslatef(tree1_X_A, 0.0f, 0.0f); // Move car onto road (Y=26.0f is road level)

    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(85.0f, 59.0f);
    glVertex2f(96.0f, 55.0f);
    glVertex2f(100.0f, 57.0f);
    glVertex2f(103.0f, 60.0f);
    glVertex2f(100.0f, 63.0f);
    glVertex2f(90.0f, 63.0f);
    glVertex2f(85.0f, 59.0f);
    glEnd();

    glColor3f(0.07f, 0.32f, 0.27f);// ldGreen
    glBegin(GL_POLYGON);
    glVertex2f(88.0f, 64.0f);
    glVertex2f(96.0f, 62.0f);
    glVertex2f(100.0f, 63.0f);
    glVertex2f(102.0f, 66.0f);
    glVertex2f(100.0f, 68.0f);
    glVertex2f(98.0f, 70.0f);
    glVertex2f(93.0f, 70.0f);
    glVertex2f(88.0f, 64.0f);

    glEnd();

    glColor3f(0.09f, 0.38f, 0.33f);// lldGreen
    glBegin(GL_POLYGON);
    glVertex2f(92.0f, 70.0f);
    glVertex2f(96.0f, 68.0f);
    glVertex2f(100.0f, 70.0f);
    glVertex2f(96.0f, 75.0f);
    glVertex2f(92.0f, 70.0f);
    glEnd();

    glPopMatrix();

}

void updatetree_A(int value) {
    // Update tree position based on direction
    if (moveTreeRight_A) {
        tree1_X_A += treeSpeed1_A;
        if (tree1_X_A >= 1.0) {
            moveTreeRight_A = false; // Change direction to left
        }
    }
    else {
        tree1_X_A -= treeSpeed1_A;
        if (tree1_X_A <= -1.0) {
            moveTreeRight_A = true; // Change direction to right
        }
    }

    glutPostRedisplay();
    glutTimerFunc(30, updatetree_A, 0);
}

void Tent1_A(float r, float g, float b) {
    glColor3f(0.59f, 0.37f, 0.61f); // Tent body
    glBegin(GL_POLYGON);
        glVertex2f(18.0f, 12.5f);
        glVertex2f(19.0f, 14.5f);
        glVertex2f(20.0f, 16.5f);
        glVertex2f(21.0f, 18.5f);
        glVertex2f(22.0f, 20.5f);
        glVertex2f(23.0f, 22.5f);
        glVertex2f(24.0f, 24.5f);
        glVertex2f(25.0f, 26.5f);
        glVertex2f(26.0f, 27.5f);
        glVertex2f(27.0f, 28.0f);
        glVertex2f(28.0f, 28.5f); // top-center
        glVertex2f(29.0f, 28.0f);
        glVertex2f(30.0f, 27.5f);
        glVertex2f(31.0f, 26.5f);
        glVertex2f(32.0f, 24.5f);
        glVertex2f(33.0f, 22.5f);
        glVertex2f(34.0f, 20.5f);
        glVertex2f(35.0f, 18.5f);
        glVertex2f(36.0f, 16.5f);
        glVertex2f(37.0f, 14.5f);
        glVertex2f(38.0f, 12.5f);
    glEnd();

    // Door
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLES);
        glVertex2f(28.0f, 23.0f); // top of door
        glVertex2f(25.0f, 12.5f); // bottom-left
        glVertex2f(31.0f, 12.5f); // bottom-right
    glEnd();

    // Ropes
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_LINES);
        glVertex2f(18.0f, 12.5f);
        glVertex2f(15.0f, 9.5f);

        glVertex2f(38.0f, 12.5f);
        glVertex2f(41.0f, 9.5f);
    glEnd();

    // Stakes
    glPointSize(5.0f);
    glBegin(GL_POINTS);
        glVertex2f(15.0f, 9.5f);
        glVertex2f(41.0f, 9.5f);
    glEnd();
}

void Tent2_A(float r, float g, float b) {
    glColor3f(0.72f, 0.33f, 0.28f);
    glBegin(GL_TRIANGLES);
        glVertex2f(24.5f, 33.5f);
        glVertex2f(38.5f, 33.5f);
        glVertex2f(31.5f, 51.5f);
    glEnd();

    glColor3f(r, g, b);
    glBegin(GL_TRIANGLES);
        glVertex2f(28.5f, 33.5f);
        glVertex2f(34.5f, 33.5f);
        glVertex2f(31.5f, 45.5f);
    glEnd();

    glColor3f(0.99f, 0.78f, 0.55f);
    glBegin(GL_TRIANGLES);
        glVertex2f(28.5f, 33.5f);
        glVertex2f(31.5f, 45.5f);
        glVertex2f(31.5f, 33.5f);
    glEnd();

    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_LINES);
        glVertex2f(24.5f, 33.5f);
        glVertex2f(22.5f, 31.5f);
        glVertex2f(38.5f, 33.5f);
        glVertex2f(40.5f, 31.5f);
    glEnd();

    glPointSize(5.0f);
    glBegin(GL_POINTS);
        glVertex2f(22.5f, 31.5f);
        glVertex2f(40.5f, 31.5f);
    glEnd();
}

void Tent3_A(float r, float g, float b) {
    // Tent body (smaller A-frame)
    glColor3f(0.36f, 0.24f, 0.46f);
    glBegin(GL_TRIANGLES);
        glVertex2f(78.0f, 29.0f);  // top peak
        glVertex2f(70.0f, 14.0f);  // bottom-left
        glVertex2f(86.0f, 14.0f);  // bottom-right
    glEnd();

    // Tent back panel (depth)
    glColor3f(0.59f, 0.37f, 0.61f);
    glBegin(GL_TRIANGLES);
        glVertex2f(78.0f, 29.0f);  // top peak
        glVertex2f(86.0f, 14.0f);  // front bottom-right
        glVertex2f(90.0f, 17.0f);  // back-bottom-right
    glEnd();

    glBegin(GL_TRIANGLES);
        glVertex2f(78.0f, 29.0f);  // top peak
        glVertex2f(70.0f, 14.0f);  // front bottom-left
        glVertex2f(66.0f, 17.0f);  // back-bottom-left
    glEnd();

    // Door (front)
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLES);
        glVertex2f(78.0f, 24.0f);  // top of door
        glVertex2f(73.0f, 14.0f);  // bottom-left
        glVertex2f(83.0f, 14.0f);  // bottom-right
    glEnd();

    // Ropes
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_LINES);
        // Left back rope
        glVertex2f(66.0f, 17.0f);
        glVertex2f(63.0f, 12.0f);  // left back stake

        // Right back rope
        glVertex2f(90.0f, 17.0f);
        glVertex2f(93.0f, 12.0f);  // right back stake

        // Left front rope
        glVertex2f(70.0f, 14.0f);
        glVertex2f(67.0f, 9.0f);  // left front stake

        // Right front rope
        glVertex2f(86.0f, 14.0f);
        glVertex2f(89.0f, 9.0f);  // right front stake
    glEnd();

    // Stakes
    glPointSize(5.0f);
    glBegin(GL_POINTS);
        glVertex2f(63.0f, 12.0f);  // left back stake
        glVertex2f(93.0f, 12.0f);  // right back stake
        glVertex2f(67.0f, 9.0f);   // left front stake
        glVertex2f(89.0f, 9.0f);   // right front stake
    glEnd();
}

void Tent4_A(float r, float g, float b) {
    glColor3f(0.2f, 0.5f, 0.8f);
    glBegin(GL_POLYGON);
        glVertex2f(72.0f, 32.0f); // bottom-left
        glVertex2f(80.0f, 44.0f); // top peak
        glVertex2f(88.0f, 32.0f); // bottom-right
    glEnd();

    glColor3f(0.6f, 0.8f, 1.0f);
    glBegin(GL_POLYGON);
        glVertex2f(80.0f, 44.0f); // top peak
        glVertex2f(88.0f, 32.0f); // front bottom-right
        glVertex2f(91.0f, 34.0f); // back bottom-right
        glVertex2f(83.0f, 46.0f); // back top
    glEnd();

    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
        glVertex2f(80.0f, 39.0f); // top of door
        glVertex2f(76.0f, 32.0f); // bottom-left
        glVertex2f(84.0f, 32.0f); // bottom-right
    glEnd();

    // Ropes
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_LINES);
        // Left rope
        glVertex2f(72.0f, 32.0f);
        glVertex2f(69.0f, 29.0f);
        // Right rope
        glVertex2f(88.0f, 32.0f);
        glVertex2f(91.0f, 29.0f);
        // Side flap rope
        glVertex2f(91.0f, 34.0f);
        glVertex2f(93.0f, 32.0f);
    glEnd();

    // Stakes
    glPointSize(5.0f);
    glBegin(GL_POINTS);
        glVertex2f(69.0f, 29.0f); // left front stake
        glVertex2f(91.0f, 29.0f); // right front stake
        glVertex2f(93.0f, 32.0f); // back stake for flap
    glEnd();
}

void drawRiver_A() {
    glColor3f(0.20f, 0.41f, 0.64f);
    glBegin(GL_TRIANGLES);
    glVertex2f(35.0f, 55.0f);
    glVertex2f(60.0f, 53.0f);
    glVertex2f(65.0f, 55.0f);
    glEnd();

    glColor3f(0.20f, 0.41f, 0.64f);
    glBegin(GL_QUADS);
    glVertex2f(35.0f, 55.0f);
    glVertex2f(50.0f, 50.0f);
    glVertex2f(70.0f, 48.0f);
    glVertex2f(60.0f, 53.0f);
    glEnd();

    glColor3f(0.20f, 0.41f, 0.64f);
    glBegin(GL_QUADS);
    glVertex2f(50.0f, 50.0f);
    glVertex2f(35.0f, 45.0f);
    glVertex2f(55.0f, 44.0f);
    glVertex2f(70.0f, 48.0f);
    glEnd();

    glColor3f(0.20f, 0.41f, 0.64f);
    glBegin(GL_QUADS);
    glVertex2f(35.0f, 45.0f);
    glVertex2f(45.0f, 40.0f);
    glVertex2f(65.0f, 40.0f);
    glVertex2f(55.0f, 44.0f);
    glEnd();

    glColor3f(0.09f, 0.38f, 0.33f);
    glBegin(GL_QUADS);
    glVertex2f(50.0f, 50.0f);
    glVertex2f(35.0f, 45.0f);
    glVertex2f(36.2f, 44.5f);
    glVertex2f(50.0f, 49.0f);

    glEnd();


    glColor3f(0.09f, 0.38f, 0.33f);
    glBegin(GL_QUADS);
    glVertex2f(60.0f, 53.0f);
    glVertex2f(60.0f, 52.0f);
    glVertex2f(68.6f, 47.5f);
    glVertex2f(70.0f, 48.0f);
    glEnd();

    glColor3f(0.09f, 0.38f, 0.33f);
    glBegin(GL_QUADS);
    glVertex2f(55.0f, 44.0f);
    glVertex2f(55.0f, 43.0f);
    glVertex2f(63.f, 40.0f);
    glVertex2f(65.0f, 40.0f);

    glEnd();

}

void river() {
    glColor3f(0.20f, 0.41f, 0.64f);
    glBegin(GL_QUADS);
    glVertex2f(45.0f, 0.0f);
    glVertex2f(70.0f, 0.0f);
    glVertex2f(50.0f, 15.0f);
    glVertex2f(40.0f, 5.0f);

    glEnd();
    glColor3f(0.09f, 0.38f, 0.33f);
    glBegin(GL_QUADS);
    glVertex2f(41.0f, 4.0f);
    glVertex2f(50.0f, 14.0f);
    glVertex2f(50.0f, 15.0f);
    glVertex2f(40.0f, 5.0f);

    glEnd();
    glColor3f(0.09f, 0.38f, 0.33f);
    glBegin(GL_QUADS);
    glVertex2f(50.0f, 14.0f);
    glVertex2f(69.0f, 0.0f);
    glVertex2f(70.0f, 0.0f);
    glVertex2f(50.0f, 15.0f);

    glEnd();

}

void Stone_A() {
    glColor3f(0.18f, 0.25f, 0.35f);

    glBegin(GL_POLYGON);
    glVertex2f(23.0f, 6.0f); // Center point
    glVertex2f(27.0f, 6.0f);
    glVertex2f(27.0f, 7.0f);
    glVertex2f(25.0f, 8.0f);
    glVertex2f(24.0f, 9.0f);
    glVertex2f(22.0f, 7.0f);

    glEnd();

    glColor3f(0.18f, 0.25f, 0.35f);
    glBegin(GL_POLYGON);
    glVertex2f(70.0f, 6.0f); // Center point
    glVertex2f(74.0f, 6.0f);
    glVertex2f(75.0f, 5.0f);
    glVertex2f(77.0f, 3.0f);
    glVertex2f(80.0f, 5.0f);
    glVertex2f(78.0f, 10.0f);
    glVertex2f(76.0f, 11.0f);
    glVertex2f(75.0f, 10.0f);
    glVertex2f(71.0f, 10.0f);
    glVertex2f(68.0f, 8.0f);
    glEnd();

    glColor3f(0.18f, 0.25f, 0.35f);
    glBegin(GL_POLYGON);
    glVertex2f(73.0f, 44.0f); // Center point
    glVertex2f(79.0f, 44.0f);
    glVertex2f(78.0f, 45.0f);
    glVertex2f(78.0f, 46.0f);
    glVertex2f(76.0f, 46.0f);
    glVertex2f(75.0f, 47.0f);
    glVertex2f(73.0f, 46.0f);

    glEnd();

}

void fire_Astick_A() {
    glColor3f(0.33f, 0.20f, 0.22f);

    glBegin(GL_POLYGON);
    glVertex2f(50.0f, 23.0f); // Center point
    glVertex2f(51.0f, 22.0f);
    glVertex2f(55.0f, 26.0f);
    glVertex2f(54.0f, 27.0f);

    glEnd();

    glColor3f(0.33f, 0.20f, 0.22f);

    glBegin(GL_POLYGON);
    glVertex2f(55.0f, 21.0f); // Center point
    glVertex2f(57.0f, 21.0f);
    glVertex2f(57.0f, 26.0f);
    glVertex2f(55.0f, 26.0f);

    glEnd();

    glColor3f(0.33f, 0.20f, 0.22f);

    glBegin(GL_POLYGON);
    glVertex2f(57.0f, 26.0f); // Center point
    glVertex2f(61.0f, 22.0f);
    glVertex2f(62.0f, 23.0f);
    glVertex2f(58.0f, 27.0f);

    glEnd();
}

void fire_A() {
    glColor3f(0.95f, 0.50f, 0.39f);

    glBegin(GL_POLYGON);
    glVertex2f(53.0f, 29.0f);
    glVertex2f(59.0f, 29.0f);
    glVertex2f(59.0f, 33.0f);
    glVertex2f(58.0f, 32.0f);
    glVertex2f(56.0f, 35.0f);
    glVertex2f(54.0f, 32.0f);
    glVertex2f(53.0f, 33.0f);

    glEnd();

    // Time-based left-right wobble using sine wave

    float time = glutGet(GLUT_ELAPSED_TIME) / 1000.0f; // seconds
    float offsetX = sin(time * 5.0f) * 0.3f; // Adjust speed and distance

    glColor3f(0.97f, 0.73f, 0.43f);
    glBegin(GL_POLYGON);
    glVertex2f(54.0f + offsetX, 29.0f);
    glVertex2f(58.0f + offsetX, 29.0f);
    glVertex2f(58.0f + offsetX, 32.0f);
    glVertex2f(57.0f + offsetX, 30.0f);
    glVertex2f(56.0f + offsetX, 33.0f);
    glVertex2f(55.0f + offsetX, 30.0f);
    glVertex2f(54.0f + offsetX, 31.0f);
    glEnd();
}

void meat() {
    glColor3f(0.42f, 0.13f, 0.01f);

    glBegin(GL_QUADS);
    glVertex2f(53.0f, 36.0f);
    glVertex2f(60.0f, 36.0f);
    glVertex2f(60.0f, 38.0f);
    glVertex2f(53.0f, 38.0f);

    glEnd();

    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown

    glBegin(GL_QUADS);
    glVertex2f(47.0f, 22.0f);
    glVertex2f(48.0f, 22.0f);
    glVertex2f(48.0f, 38.0f);
    glVertex2f(47.0f, 38.0f);

    glEnd();
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown

    glBegin(GL_QUADS);
    glVertex2f(64.0f, 22.0f);
    glVertex2f(65.0f, 22.0f);
    glVertex2f(65.0f, 38.0f);
    glVertex2f(64.0f, 38.0f);
    glEnd();

}

void meatrope() {
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown

    glBegin(GL_QUADS);
    glVertex2f(48.0f, 36.75f);
    glVertex2f(53.0f, 36.75f);
    glVertex2f(53.0f, 37.0f);
    glVertex2f(48.0f, 37.0f);

    glEnd();

    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown

    glBegin(GL_QUADS);
    glVertex2f(61.0f, 36.75f);
    glVertex2f(64.0f, 36.75f);
    glVertex2f(64.0f, 37.0f);
    glVertex2f(61.0f, 37.0f);

    glEnd();

}

void boat() {

    glPushMatrix(); // Save current transformation state
    glTranslatef(boatX_A, 0.0f, 0.0f); // Move the boat along X-axis
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown

    glBegin(GL_QUADS);
    glVertex2f(53.0f, 49.0f);
    glVertex2f(57.0f, 49.0f);
    glVertex2f(57.0f, 50.0f);
    glVertex2f(53.0f, 50.0f);

    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_TRIANGLES);
    glVertex2f(53.0f, 50.0f);
    glVertex2f(57.0f, 50.0f);
    glVertex2f(55.0f, 54.0f);

    glEnd();
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown

    glBegin(GL_TRIANGLES);
    glVertex2f(53.0f, 49.0f);
    glVertex2f(53.0f, 50.0f);
    glVertex2f(51.0f, 51.0f);

    glEnd();
    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown

    glBegin(GL_TRIANGLES);
    glVertex2f(57.0f, 49.0f);
    glVertex2f(59.0f, 51.0f);
    glVertex2f(57.0f, 50.0f);

    glEnd();
    glPopMatrix(); // Restore previous state

}

float boatspeed_A = 0.02f;

void update(int value) {
    if (boatMoving) {
        if (movingRight_A) {
            boatX_A += boatspeed_A;
            if (boatX_A >= 8.0f) {
                movingRight_A = false;
            }
        }
        else {
            boatX_A -= boatspeed_A;
            if (boatX_A <= -4.0f) {
                movingRight_A = true;
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void flowercut() {
    glColor3f(0.20f, 0.41f, 0.64f);
    glBegin(GL_TRIANGLES);
    glVertex2f(47.0f, 3.0f);
    glVertex2f(49.0f, 5.0f);
    glVertex2f(47.0f, 6.0f);

    glEnd();
    glColor3f(0.20f, 0.41f, 0.64f);
    glBegin(GL_TRIANGLES);
    glVertex2f(55.0f, 2.0f); // Center point
    glVertex2f(57.0f, 3.0f);
    glVertex2f(55.0f, 4.0f);

    glEnd();
}

void flower1(float x, float y, float radius) {
    // Full moon base (bright)
    glColor3f(0.55f, 0.69f, 0.38f);


    drawCircle(x, y, radius, 100);
}

void flower2(float x, float y, float radius) {
    // Full moon base (bright)
    glColor3f(0.55f, 0.69f, 0.38f);


    drawCircle(x, y, radius, 100);
}

void drawCrescentMoon_A(float x, float y, float radius) {
    // Full moon base (bright)
    glColor3f(1.0f, 0.92f, 0.50f);

    drawCircle(x, y, radius, 100);
}


void drawCrescentMoon_A1(float x, float y, float radius) {
    // Full moon base (bright)
    glColor3f(1.0f, 1.0f, 1.0f);


    drawCircle(x, y, radius, 100);
}

void fire_A1(float x, float y, float radius) {
    // Full moon base (bright)
    glColor3f(0.95f, 0.50f, 0.39f);

    drawCircle(x, y, radius, 100);
}

void fire_A2(float x, float y, float radius) {
    // Animate wobble using sine wave
    float time = glutGet(GLUT_ELAPSED_TIME) / 1000.0f; // Time in seconds
    float offsetX = sin(time * 2.5f) * 0.3f; // Slower speed, small distance

    // Set color for fire_A glow
    glColor3f(0.97f, 0.73f, 0.43f);

    // Draw the moving circle
    drawCircle(x + offsetX, y, radius, 100);
}

void meat1(float x, float y, float radius) {
    // Full moon base (bright)
    glColor3f(0.64f, 0.27f, 0.0f);

    drawCircle(x, y, radius, 100);
}

void meat2(float x, float y, float radius) {
    // Full moon base (bright)
    glColor3f(0.42f, 0.13f, 0.01f);


    drawCircle(x, y, radius, 100);
}

void fire_Aflies() {
    glColor3f(0.98f, 0.87f, 0.27f);
    srand(10); // Fixed seed for consistent star positions

    for (int i = 0; i < 100; i++) {
        float x = rand() % 21;
        float y = 0 + rand() % 21;
        drawCircle(x, y, 0.1, 100);
    }
}

void drawScene_A() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    UpperSky(0.53f, 0.81f, 0.92f);

    DownGround();
    drawCrescentMoon_A(40.0f, 70.0f, 4.0f);
    drawCloud(cloudX1, 66.0f, 1.0f, 1.0f, 1.0f, 1.0f);

    drawCloud(cloudX2, 70.0f, 1.2f, 0.95f, 0.95f, 0.95f);
    drawCloud(cloudX3, 68.0f, 0.8f, 0.9f, 0.9f, 0.9f);
    drawPlane2(65.0f);
    Mountain();
    RTree3();
    RTree2();
    RTree1();
    LTree3();
    LTree2();
    LTree1();
    Bush_A();
    Tent1_A(0.20f, 0.15f, 0.31f);
    Tent2_A(0.37f, 0.22f, 0.23f);
    Tent3_A(0.37f, 0.22f, 0.23f);
    Tent4_A(0.37f, 0.22f, 0.23f);

    drawRiver_A();
    river();
    boat();
    fire_Astick_A();
    fire_A1(56.0f, 29.0f, 3.0f);
    fire_A();
    fire_A2(56.0f, 28.0f, 2.0f);
    Stone_A();
    flower1(49.0f, 5.0f, 2.0f);
    flower2(57.0f, 3.0f, 2.0f);
    flowercut();
    meat();
    meat1(53.0f, 37.0f, 1.0f);
    meat2(60.0f, 37.0f, 1.0f);
    meatrope();
    // fire_Aflies();

    glutSwapBuffers();
}

void drawScene1_A() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    UpperSky(0.15f, 0.20f, 0.34f);
    drawStars();
    DownGround();
    drawCrescentMoon_A(40.0f, 70.0f, 4.0f);
    drawCrescentMoon_A1(40.0f, 70.0f, 3.5f);
    drawCloud(cloudX1, 66.0f, 1.0f, 0.3f, 0.3f, 0.4f);
    drawPlane2(65.0f);
    drawCloud(cloudX2, 70.0f, 1.2f, 0.35f, 0.35f, 0.45f);
    drawCloud(cloudX3, 75.0f, 0.9f, 0.25f, 0.25f, 0.35f);

    Mountain();
    RTree3();
    RTree2();
    RTree1();
    LTree3();
    LTree2();
    LTree1();
    Bush_A();
    Tent1_A(1.0f, 0.843f, 0.0f);
    Tent2_A(1.0f, 0.843f, 0.0f);
    Tent3_A(1.0f, 0.843f, 0.0f);
    Tent4_A(1.0f, 0.843f, 0.0f);

    drawRiver_A();
    river();
    boat();
    fire_Astick_A();
    fire_A1(56.0f, 29.0f, 3.0f);
    fire_A();
    fire_A2(56.0f, 28.0f, 2.0f);
    Stone_A();
    flower1(49.0f, 5.0f, 2.0f);
    flower2(57.0f, 3.0f, 2.0f);
    flowercut();
    meat();
    meat1(53.0f, 37.0f, 1.0f);
    meat2(60.0f, 37.0f, 1.0f);
    meatrope();
    fire_Aflies();
    glutSwapBuffers();

    drawRain();
    drawSplashes();

}

void drawDayRainScene_A() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    UpperSky(0.5f, 0.6f, 0.7f);

    //drawStars();
    DownGround();

    drawCloud(cloudX1, 66.0f, 1.0f, 0.3f, 0.3f, 0.4f);
    drawCloud(cloudX2, 70.0f, 1.2f, 0.35f, 0.35f, 0.45f);
    drawCloud(cloudX3, 75.0f, 0.9f, 0.25f, 0.25f, 0.35f);
    Mountain();
    RTree3();
    RTree2();
    RTree1();
    LTree3();
    LTree2();
    LTree1();
    Bush_A();
    Tent1_A(0.20f, 0.15f, 0.31f);
    Tent2_A(0.37f, 0.22f, 0.23f);
    Tent3_A(0.37f, 0.22f, 0.23f);
    Tent4_A(0.37f, 0.22f, 0.23f);

    drawRiver_A();
    river();
    boat();
    fire_Astick_A();
    Stone_A();
    flower1(49.0f, 5.0f, 2.0f);
    flower2(57.0f, 3.0f, 2.0f);
    flowercut();
    drawRain();
    drawSplashes();

    glutSwapBuffers();
}

void drawNightRainScene_A() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    UpperSky(0.1f, 0.12f, 0.18f);

    DownGround();
    drawCloud(cloudX1, 66.0f, 1.0f, 0.3f, 0.3f, 0.4f);
    drawCloud(cloudX2, 70.0f, 1.2f, 0.35f, 0.35f, 0.45f);
    drawCloud(cloudX3, 75.0f, 0.9f, 0.25f, 0.25f, 0.35f);
    Mountain();
    RTree3();
    RTree2();
    RTree1();
    LTree3();
    LTree2();
    LTree1();
    Bush_A();
    Tent1_A(1.0f, 0.843f, 0.0f);
    Tent2_A(1.0f, 0.843f, 0.0f);
    Tent3_A(1.0f, 0.843f, 0.0f);
    Tent4_A(1.0f, 0.843f, 0.0f);
    drawRiver_A();
    river();
    boat();
    fire_Astick_A();

    Stone_A();
    flower1(49.0f, 5.0f, 2.0f);
    flower2(57.0f, 3.0f, 2.0f);
    flowercut();
    drawRain();
    drawSplashes();

    glutSwapBuffers();
}
void sound_m()
{
    // Junayet.wav must sit next to the executable
    PlaySound("Junayet.wav", NULL, SND_ASYNC | SND_FILENAME | SND_LOOP);
}

// ================= End Junayet =================

void display() {
    glClearColor(0.5, 0.5, 0.5, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    if (isNight && !isRaining) {
        drawScene1_A();
    }
    else if (isNight && isRaining) {
        drawNightRainScene_A();
    }
    else if (!isNight && isRaining) {
        drawDayRainScene_A();
    }
    else {
        drawScene_A();
    }
}

void handleResize(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 100.0, 0.0, 80.0);
    glMatrixMode(GL_MODELVIEW);
}

void handleKeypress(unsigned char key, int x, int y) {
    switch (key) {
    case 'n':
    case 'N':
        isNight = true;
        sound_m();
        glutPostRedisplay();
        break;

    case 'd':
    case 'D':
        isNight = false;
        glutPostRedisplay();
        break;

    case 's':
    case 'S':
        boatMoving = !boatMoving;
        treeSpeed1_A = 0.0f;
        break;

    case 'r':
    case 'R':
        isRaining = !isRaining;
        glutPostRedisplay();
        break;

    case '+':
        rainSpeed += 0.1f;
        if (rainSpeed > 5.0f) rainSpeed = 5.0f;
        break;

    case '-':
        rainSpeed -= 0.1f;
        if (rainSpeed < 0.1f) rainSpeed = 0.1f;
        break;

    case '0':
        rainSpeed = 0.6f;
        break;

    case 27:
        PlaySound(NULL, NULL, 0);
        exit(0);
    }
}

void handleMouse(int button, int state, int x, int y) {
    if (state == GLUT_DOWN) {
        if (button == GLUT_RIGHT_BUTTON) {
            cloudSpeed *= 2.0f;
            planeSpeed *= 2.0f;
            planeSpeed2 *= 2.0f;
            std::cout << "Speed Doubled (Right Click)" << std::endl;
        }
        else if (button == GLUT_LEFT_BUTTON) {
            cloudSpeed *= 0.5f;
            planeSpeed *= 0.5f;
            planeSpeed2 *= 0.5f;
            std::cout << "Speed Halved (Left Click)" << std::endl;
        }
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1280, 720);
    glutCreateWindow("Four Shades of Living - Wilderness (Junayet)");

    initRain();

    glutDisplayFunc(display);
    glutKeyboardFunc(handleKeypress);
    glutMouseFunc(handleMouse);
    glutReshapeFunc(handleResize);

    glutTimerFunc(0, updateClouds, 0);
    glutTimerFunc(0, updatePlane, 0);
    glutTimerFunc(0, updateRain, 0);
    glutTimerFunc(0, update, 0);
    glutTimerFunc(0, updatetree_A, 0);

    glutMainLoop();
    return 0;
}

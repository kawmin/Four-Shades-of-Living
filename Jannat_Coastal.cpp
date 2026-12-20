// Four Shades of Living - scene contribution file
// Member: Jannat
// Assigned scene: Coastal / Beach
// Extracted from the original source without changing the scene code.
// NOTE: This is a contribution module, not a standalone executable.
// Shared globals/functions and the common display/input/main logic must be
// centralized and connected during integration to avoid duplicate definitions.

#include <iostream>
#include <cstdlib>
#include <cmath>
#include <fstream>
#include <windows.h>
#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>

// ================= Start Azim =================

bool isRaining_J = false;
bool isNight_J = false;

//for plane
float planeX_J = -20.0f;
float planeSpeed_J = 0.2f * 2;

//for cloud
float cloudX1_J = 0.0f;
float cloudX2_J = 30.0f;
float cloudX3_J = 60.0f;
float cloudSpeed_J = 0.05f;
float minCloudSpeed_J = 0.05f;
float maxCloudSpeed_J = 0.5f;
float normalCloudSpeed_J = 0.1f;

void drawCircle_J(float cx, float cy, float r, int segments) {
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * PI * i / segments;
        float x = r * cosf(angle);
        float y = r * sinf(angle);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

void drawOcean_J(float R, float G, float B) {
    glColor3f(R, G, B);
    glBegin(GL_POLYGON);
    glVertex2f(0, 25);
    glVertex2f(4, 24);
    glVertex2f(5, 25);
    glVertex2f(35, 21);
    glVertex2f(40, 22);
    glVertex2f(60, 22);
    glVertex2f(69, 23);
    glVertex2f(65, 25);
    glVertex2f(93, 28);
    glVertex2f(94, 31);
    glVertex2f(97, 33);
    glVertex2f(94, 38);
    glVertex2f(80, 45);
    glVertex2f(0, 45);
    glEnd();
}
//Draw Rock

void drawRocks() {
    glColor3f(0.58f, 0.56f, 0.50f); // Light gray-brown rock
    drawCircle_J(84.0f, 5.8f, 7.0f, 100);

    glColor3f(0.45f, 0.43f, 0.40f);
    drawCircle_J(97.7f, 3.5f, 4.5f, 100);

    glColor3f(0.45f, 0.43f, 0.40f); // Darker gray rock
    drawCircle_J(78.0f, 1.0f, 2.5f, 100);

    glColor3f(0.45f, 0.43f, 0.40f);
    drawCircle_J(91.0f, 2.0f, 5.0f, 100);
}

void drawSand() {

    glColor3f(0.698f, 0.631f, 0.710f);
    glBegin(GL_POLYGON);
    glVertex2f(0, 25);
    glVertex2f(4, 24);
    glVertex2f(5, 25);
    glVertex2f(35, 21);
    glVertex2f(40, 22);
    glVertex2f(60, 22);
    glVertex2f(69, 23);
    glVertex2f(65, 25);
    glVertex2f(93, 28);
    glVertex2f(94, 31);
    glVertex2f(97, 33);
    glVertex2f(94, 38);
    glVertex2f(80, 45);
    glVertex2f(100, 45);
    glVertex2f(100, 0);
    glVertex2f(0, 0);
    glEnd();

}

void drawMountain1_J(float R, float G, float B) {

    glBegin(GL_POLYGON);
    glColor3f(0.663f, 0.302f, 0.275f);
    glVertex2f(55, 45);
    glVertex2f(58, 49);
    glVertex2f(59, 48);
    glVertex2f(63, 54);
    glVertex2f(64, 54);
    glColor3f(0.490f, 0.263f, 0.294f);
    glColor3f(0.329f, 0.255f, 0.353f);
    glVertex2f(72, 48);
    glVertex2f(70, 45);
    glEnd();


    glColor3f(0.506f, 0.322f, 0.235f); // Black border
    glBegin(GL_LINE_LOOP);
    glVertex2f(55, 45);
    glVertex2f(58, 49);
    glVertex2f(59, 48);
    glVertex2f(63, 54);
    glVertex2f(64, 54);
    glVertex2f(72, 48);
    glVertex2f(70, 45);
    glEnd();

    glLineWidth(1.5f);
}

void drawSideMountain1_J(float R, float G, float B) {
    glColor3f(R, G, B);
    glBegin(GL_POLYGON);
    glVertex2f(64, 54);
    glVertex2f(62, 45);
    glVertex2f(70, 45);
    glVertex2f(72, 48);


    glEnd();
}

void drawMountain2_J(float R, float G, float B) {
    //glColor3f(R, G, B);
    glBegin(GL_POLYGON);
    glColor3f(0.663f, 0.302f, 0.275f);
    glVertex2f(70, 45);
    glVertex2f(72, 48);
    glVertex2f(74, 48);
    glColor3f(0.490f, 0.263f, 0.294f);
    glVertex2f(76, 50);
    glVertex2f(77, 50);

    glColor3f(0.329f, 0.255f, 0.353f);
    glVertex2f(82, 45);
    glEnd();
}


void drawMountain3_J(float R, float G, float B) {
    //glColor3f(R, G, B);
    glBegin(GL_POLYGON);
    glColor3f(0.663f, 0.302f, 0.275f);
    glVertex2f(62, 45);
    glVertex2f(73, 57);
    glVertex2f(74, 57);
    glColor3f(0.490f, 0.263f, 0.294f);
    glVertex2f(76, 60);
    glVertex2f(77, 60);
    glVertex2f(81, 57);
    glColor3f(0.329f, 0.255f, 0.353f);
    glVertex2f(83, 55);
    glVertex2f(84, 55);
    glVertex2f(85, 54);
    glVertex2f(93, 45);

    glEnd();
}

void drawSideMountain3_J(float R, float G, float B) {
    glColor3f(R, G, B);
    glBegin(GL_POLYGON);
    glVertex2f(77, 60);
    glVertex2f(81, 57);
    glVertex2f(83, 55);
    glVertex2f(84, 55);
    glVertex2f(85, 54);
    glVertex2f(85, 45);
    glVertex2f(82, 45);
    glVertex2f(77, 50);
    glVertex2f(76, 50);
    glVertex2f(75, 49);


    glEnd();
}
// all about sky
void drawSky_J() {
    glBegin(GL_QUADS);
    glColor3f(1.0f, 0.6f, 0.2f); // sunset orange
    glVertex2f(100, 80);
    glVertex2f(0, 80);
    glColor3f(1.0f, 0.8f, 0.4f); // near horizon
    glVertex2f(0, 45);
    glVertex2f(100, 45);
    glEnd();
}

void drawSky2_J() {

    glBegin(GL_QUADS);
    // Top sky - dark muted orange
    glColor3f(0.4f, 0.2f, 0.1f);
    glVertex2f(100, 80);
    glVertex2f(0, 80);

    // Horizon - slightly lighter muted orange
    glColor3f(0.6f, 0.35f, 0.15f);
    glVertex2f(0, 45);
    glVertex2f(100, 45);

    glEnd();

}

void drawNightSky_J(float R, float G, float B) {

    glColor3f(R, G, B);
    glBegin(GL_QUADS);
    glVertex2f(100, 80);
    glVertex2f(0, 80);
    glVertex2f(0, 45);
    glVertex2f(100, 45);
    glEnd();
}

void drawStars_J() {
    glColor3f(1.0f, 1.0f, 1.0f); // White stars
    srand(42); // Fixed seed for consistent star positions

    for (int i = 0; i < 100; i++) {
        float x = rand() % 100;
        float y = 45 + rand() % 40;
        drawCircle_J(x, y, 0.2, 100);
    }
}

void drawCrescentMoon_J(float x, float y, float radius) {
    // Full moon base (bright)
    glColor3f(1.0f, 1.0f, 0.8f);  // pale yellow
    drawCircle_J(x, y, radius, 100);

    // Overlapping circle to form crescent
    glColor3f(0.05f, 0.05f, 0.2f); // night sky color (to "cut" moon)
    drawCircle_J(x + radius * 0.2f, y + radius * 0.1f, radius * 0.85f, 100);
}

void drawCloud_J(float x, float y, float scale, float r, float g, float b) {
    glColor3f(r, g, b); // Set cloud color

    drawCircle_J(x, y, 4.0f * scale, 100);
    drawCircle_J(x + 3.0f * scale, y + 1.0f * scale, 4.5f * scale, 100);
    drawCircle_J(x + 6.0f * scale, y, 4.0f * scale, 100);
    drawCircle_J(x + 3.0f * scale, y - 1.5f * scale, 4.0f * scale, 100);
}

void updateClouds_J(int value) {
    cloudX1_J += cloudSpeed_J;
    cloudX2_J -= cloudSpeed_J;
    cloudX3_J += cloudSpeed_J;

    // Reset positions further left so clouds enter smoothly
    if (cloudX1_J > 110.0f) cloudX1_J = -30.0f;
    if (cloudX2_J < -20.0f) cloudX2_J = +120.0f;
    if (cloudX3_J > 110.0f) cloudX3_J = -35.0f;

    glutPostRedisplay();
    glutTimerFunc(30, updateClouds_J, 0);
}

void drawBuilding_J(float x1, float y1, float x2, float y2, float R, float G, float B) {

    glColor3f(R, G, B); // Building color
    glBegin(GL_POLYGON);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();

    // Draw Building border
    glColor3f(0.506f, 0.322f, 0.235f); // Black border
    glBegin(GL_LINE_LOOP);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1);
    glVertex2i(x2, y2);
    glVertex2i(x1, y2);
    glEnd();

}

void drawWindow_J(float j, float x1, float y1, float x2, float y2, float R, float G, float B) {

    glColor3f(R, G, B); // window color
    for (float i = 0; i < j + 1; i += j) {
        glBegin(GL_POLYGON);
        glVertex2f(x1 + i, y1);
        glVertex2f(x2 + i, y1);
        glVertex2f(x2 + i, y2);
        glVertex2f(x1 + i, y2);
        glEnd();
    }

    // Draw window border
    glColor3f(0.506f, 0.322f, 0.235f); // Black border
    for (float i = 0; i < j + 1; i += j) {
        glBegin(GL_LINE_LOOP);
        glVertex2i(x1 + i, y1);
        glVertex2i(x2 + i, y1);
        glVertex2i(x2 + i, y2);
        glVertex2i(x1 + i, y2);
        glEnd();
    }

}

void drawDoor_J(float x1, float y1, float x2, float y2, float R, float G, float B) {

    glColor3f(R, G, B); // door color
    glBegin(GL_POLYGON);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();

    // Draw door border
    glColor3f(0.65f, 0.6f, 0.55f); // Ash with warm brown undertone
    glBegin(GL_LINE_LOOP);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1);
    glVertex2i(x2, y2);
    glVertex2i(x1, y2);
    glEnd();

    glColor3f(0.65f, 0.6f, 0.55f); // Ash with warm brown undertone
    glBegin(GL_LINE_LOOP);
    glVertex2i((x1 + x2) / 2, y1);
    glVertex2i((x1 + x2) / 2, y2);
    glEnd();

}

void drawBalcony_J(float x1, float y1, float x2, float y2, float R, float G, float B) {

    glColor3f(R, G, B); // Building color
    glBegin(GL_POLYGON);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void drawCastle() {

    glPushMatrix();
    glScalef(0.6, 0.6, 1);
    glTranslatef(60, 10, 0);

    glColor3f(0.965f, 0.663f, 0.235f);
    glBegin(GL_POLYGON);
    glVertex2f(84.0f, 20.0f);
    glVertex2f(84.0f, 26.0f);
    glVertex2f(87.0f, 26.0f);
    glVertex2f(87.0f, 20.0f);
    glEnd();

    glColor3f(0.965f, 0.663f, 0.235f);
    glBegin(GL_POLYGON);
    glVertex2f(94.0f, 20.0f);
    glVertex2f(94.0f, 26.0f);
    glVertex2f(97.0f, 26.0f);
    glVertex2f(97.0f, 20.0f);
    glEnd();

    glColor3f(0.965f, 0.663f, 0.235f);
    glBegin(GL_POLYGON);
    glVertex2f(83.0f, 26.0f);
    glVertex2f(85.5f, 29.0f);
    glVertex2f(88.0f, 26.0f);
    glEnd();

    glColor3f(0.965f, 0.663f, 0.235f);
    glBegin(GL_POLYGON);
    glVertex2f(93.0f, 26.0f);
    glVertex2f(95.5f, 29.0f);
    glVertex2f(98.0f, 26.0f);
    glEnd();

    glColor3f(0.965f, 0.663f, 0.235f);
    glBegin(GL_POLYGON);
    glVertex2f(89.0f, 23.0f);
    glVertex2f(89.0f, 27.0f);
    glVertex2f(92.0f, 27.0f);
    glVertex2f(92.0f, 23.0f);
    glEnd();

    glColor3f(0.965f, 0.663f, 0.235f);
    glBegin(GL_POLYGON);
    glVertex2f(88.0f, 27.0f);
    glVertex2f(90.5f, 30.0f);
    glVertex2f(93.0f, 27.0f);
    glEnd();

    glColor3f(0.965f, 0.663f, 0.235f);
    glBegin(GL_POLYGON);
    glVertex2f(87.0f, 20.0f);
    glVertex2f(87.0f, 23.0f);
    glVertex2f(94.0f, 23.0f);
    glVertex2f(94.0f, 20.0f);
    glEnd();

    glColor3f(0.965f, 0.663f, 0.235f);
    for (float i = 0; i < 5; i += 2) {
        glBegin(GL_POLYGON);
        glVertex2f(88 + i, 23);
        glVertex2f(88 + i, 24);
        glVertex2f(89 + i, 24);
        glVertex2f(89 + i, 23);
        glEnd();
    }

    glColor3f(0.506f, 0.322f, 0.235f);
    for (float i = 0; i < 11; i += 10) {
        glBegin(GL_POLYGON);
        glVertex2f(85 + i, 22);
        glVertex2f(85 + i, 24);
        glVertex2f(86 + i, 24);
        glVertex2f(86 + i, 22);
        glEnd();
    }

    glColor3f(0.506f, 0.322f, 0.235f);
    glBegin(GL_POLYGON);
    glVertex2f(90.0f, 25.0f);
    glVertex2f(90.0f, 26.0f);
    glVertex2f(91.0f, 26.0f);
    glVertex2f(91.0f, 25.0f);
    glEnd();

    glColor3f(0.506f, 0.322f, 0.235f);
    glBegin(GL_POLYGON);
    glVertex2f(89.0f, 20.0f);
    glVertex2f(89.0f, 22.0f);
    glVertex2f(92.0f, 22.0f);
    glVertex2f(92.0f, 20.0f);
    glEnd();

    glColor3f(0.506f, 0.322f, 0.235f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(84.0f, 20.0f);
    glVertex2f(84.0f, 26.0f);
    glVertex2f(87.0f, 26.0f);
    glVertex2f(87.0f, 20.0f);
    glEnd();

    glColor3f(0.506f, 0.322f, 0.235f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(94.0f, 20.0f);
    glVertex2f(94.0f, 26.0f);
    glVertex2f(97.0f, 26.0f);
    glVertex2f(97.0f, 20.0f);
    glEnd();

    glColor3f(0.506f, 0.322f, 0.235f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(83.0f, 26.0f);
    glVertex2f(85.5f, 29.0f);
    glVertex2f(88.0f, 26.0f);
    glEnd();

    glColor3f(0.506f, 0.322f, 0.235f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(93.0f, 26.0f);
    glVertex2f(95.5f, 29.0f);
    glVertex2f(98.0f, 26.0f);
    glEnd();

    glColor3f(0.506f, 0.322f, 0.235f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(89.0f, 23.0f);
    glVertex2f(89.0f, 27.0f);
    glVertex2f(92.0f, 27.0f);
    glVertex2f(92.0f, 23.0f);
    glEnd();

    glColor3f(0.506f, 0.322f, 0.235f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(88.0f, 27.0f);
    glVertex2f(90.5f, 30.0f);
    glVertex2f(93.0f, 27.0f);
    glEnd();

    glColor3f(0.506f, 0.322f, 0.235f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(87.0f, 20.0f);
    glVertex2f(87.0f, 23.0f);
    glVertex2f(94.0f, 23.0f);
    glVertex2f(94.0f, 20.0f);
    glEnd();

    glColor3f(0.506f, 0.322f, 0.235f);
    for (float i = 0; i < 5; i += 2) {
        glBegin(GL_LINE_LOOP);
        glVertex2f(88 + i, 23);
        glVertex2f(88 + i, 24);
        glVertex2f(89 + i, 24);
        glVertex2f(89 + i, 23);
        glEnd();
    }

    glColor3f(0.506f, 0.322f, 0.235f);
    for (float i = 0; i < 11; i += 10) {
        glBegin(GL_LINE_LOOP);
        glVertex2f(85 + i, 22);
        glVertex2f(85 + i, 24);
        glVertex2f(86 + i, 24);
        glVertex2f(86 + i, 22);
        glEnd();
    }

    glColor3f(0.506f, 0.322f, 0.235f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(90.0f, 25.0f);
    glVertex2f(90.0f, 26.0f);
    glVertex2f(91.0f, 26.0f);
    glVertex2f(91.0f, 25.0f);
    glEnd();

    glColor3f(0.506f, 0.322f, 0.235f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(89.0f, 20.0f);
    glVertex2f(89.0f, 22.0f);
    glVertex2f(92.0f, 22.0f);
    glVertex2f(92.0f, 20.0f);
    glEnd();

    glPopMatrix();

}
void drawSun_J(float x, float y, float radius) {
    // Full moon base (bright)
    glColor3f(1.0f, 0.92f, 0.50f);

    drawCircle_J(x, y, radius, 100);
}

float treeX_J = 0;
float treeSpeed_J = 0.05;
bool moveTreeRight_J = true;

void drawTree_J() {

    glColor3f(0.2706f, 0.1765f, 0.1882f); // dBrown
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(2.0f, 0.0f);
    glVertex2f(2.0f, 25.0f);
    glVertex2f(0.0f, 25.0f);
    glEnd();

    glPushMatrix();
    glTranslatef(treeX_J, 0, 0);   // Position on screen

    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(-10.0f, 40.0f);
    glVertex2f(8.0f, 25.0f);
    glVertex2f(-10.0f, 25.0f);
    glEnd();

    glColor3f(0.07f, 0.32f, 0.27f);
    glBegin(GL_POLYGON);
    glVertex2f(-10.0f, 25.0f);
    glVertex2f(4.0f, 25.0f);
    glVertex2f(10.0f, 18.0f);
    glVertex2f(-10.0f, 18.0f);
    glEnd();

    glColor3f(0.07f, 0.32f, 0.27f);//
    glBegin(GL_POLYGON);
    glVertex2f(-10.0f, 45.0f);
    glVertex2f(5.0f, 30.0f);
    glVertex2f(-10.0f, 30.0f);
    glEnd();

    glPopMatrix();
}


void updatetree_J(int value) {
    if (!isRaining_J) {
        return; // Stop updating if not raining
    }

    // Update tree position based on direction
    if (moveTreeRight_J) {
        treeX_J += treeSpeed_J;
        if (treeX_J >= 1.0f) {
            treeX_J = 1.0f; // Clamp to boundary
            moveTreeRight_J = false; // Change direction to left
        }
    }
    else {
        treeX_J -= treeSpeed_J;
        if (treeX_J <= -1.0f) {
            treeX_J = -1.0f; // Clamp to boundary
            moveTreeRight_J = true; // Change direction to right
        }
    }

    glutPostRedisplay();
    glutTimerFunc(30, updatetree_J, 0); // Continue updating
}

void drawBush_J() {
    glColor3f(0.07f, 0.32f, 0.27f); // ldGreen
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(7.0f, 0.0f);
    glVertex2f(11.0f, 5.0f);
    glVertex2f(9.0f, 3.0f);
    glVertex2f(10.0f, 7.0f);
    glVertex2f(6.0f, 5.0f);
    glVertex2f(8.0f, 9.0f);
    glVertex2f(5.0f, 7.0f);
    glVertex2f(4.0f, 12.0f);
    glVertex2f(1.0f, 7.0f);
    glVertex2f(0.0f, 9.0f);
    glVertex2f(0.0f, 0.0f);
    glEnd();

    glColor3f(0.07f, 0.24f, 0.22f); // dGreen
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(7.0f, 0.0f);
    glVertex2f(10.0f, 3.0f);
    glVertex2f(7.0f, 2.0f);
    glVertex2f(7.0f, 5.0f);
    glVertex2f(5.0f, 3.0f);
    glVertex2f(4.0f, 11.0f);
    glVertex2f(1.0f, 3.0f);
    glVertex2f(1.0f, 7.0f);
    glVertex2f(0.0f, 5.0f);
    glVertex2f(0.0f, 0.0f);
    glEnd();

}

//Azim ship

float ShipX_J = -30.0f;
float ShipSpeed_J = 0.5f;
bool moveShipRight_J = true;

void drawShip_J() {

 glPushMatrix();
    glTranslatef(ShipX_J, 0.0f, 0.0f); // Move ship

    glColor3f(0.0f, 0.0f, 0.28f); // dark blue body

    glBegin(GL_QUADS);
        glVertex2f(0.0f, 42.6f);
        glVertex2f(3.1f, 36.3f);
        glVertex2f(9.0f, 36.3f);
        glVertex2f(9.0f, 42.6f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(9.0f, 42.6f);
        glVertex2f(9.0f, 36.3f);
        glVertex2f(11.0f, 36.3f);
        glVertex2f(11.0f, 41.5f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(31.0f, 36.3f);
        glVertex2f(31.0f, 41.5f);
        glVertex2f(33.0f, 42.6f);
        glVertex2f(33.0f, 36.3f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(11.0f, 41.5f);
        glVertex2f(11.0f, 36.3f);
        glVertex2f(31.0f, 36.3f);
        glVertex2f(31.0f, 41.5f);
    glEnd();

    glBegin(GL_TRIANGLES);
        glVertex2f(36.4f, 42.6f);
        glVertex2f(33.0f, 42.6f);
        glVertex2f(33.0f, 36.3f);
    glEnd();

    // ==================== Boxes on Ship ====================
    // box-1 (red)
    glColor3f(0.8f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(3.9f, 50.0f);
        glVertex2f(8.4f, 50.0f);
        glVertex2f(8.4f, 47.1f);
        glVertex2f(3.9f, 47.1f);
    glEnd();

    // box-2 (blue)
    glColor3f(0.0f, 0.0f, 0.55f);
    glBegin(GL_QUADS);
        glVertex2f(1.6f, 47.1f);
        glVertex2f(6.1f, 47.1f);
        glVertex2f(6.1f, 44.3f);
        glVertex2f(1.6f, 44.3f);
    glEnd();

    // box-3 (yello)
    glColor3f(0.949f, 0.612f, 0.243f);
    glBegin(GL_QUADS);
        glVertex2f(1.6f, 44.3f);
        glVertex2f(1.6f, 42.6f);
        glVertex2f(6.1f, 42.6f);
        glVertex2f(6.1f, 44.3f);
    glEnd();

    // box-4 (yellow)
    glColor3f(0.949f, 0.612f, 0.243f);
    glBegin(GL_QUADS);
        glVertex2f(6.1f, 47.1f);
        glVertex2f(6.1f, 44.3f);
        glVertex2f(10.7f, 44.3f);
        glVertex2f(10.7f, 47.1f);
    glEnd();

    // box-5 (red)
    glColor3f(0.8f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(6.1f, 44.3f);
        glVertex2f(6.1f, 42.6f);
        glVertex2f(10.7f, 42.6f);
        glVertex2f(10.7f, 44.3f);
    glEnd();

    // small triangle (red)
    glColor3f(0.8f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(10.7f, 42.6f);
        glVertex2f(9.0f, 42.6f);
        glVertex2f(10.7f, 41.7f);
    glEnd();

    // box-6 (green)
    glColor3f(0.6f, 0.55f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(10.7f, 50.0f);
        glVertex2f(10.7f, 47.1f);
        glVertex2f(15.2f, 47.1f);
        glVertex2f(15.2f, 50.0f);
    glEnd();

    // box-7 (blue)
    glColor3f(0.0f, 0.0f, 0.55f);
    glBegin(GL_QUADS);
        glVertex2f(10.7f, 47.1f);
        glVertex2f(10.7f, 44.3f);
        glVertex2f(19.8f, 44.3f);
        glVertex2f(19.8f, 47.1f);
    glEnd();

    // box-8 (gray)
    glColor3f(0.812f, 0.812f, 0.812f);
    glBegin(GL_QUADS);
        glVertex2f(10.7f, 44.3f);
        glVertex2f(19.8f, 44.3f);
        glVertex2f(19.8f, 41.5f);
        glVertex2f(10.7f, 41.5f);
    glEnd();

    // box-9 (red)
    glColor3f(0.8f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(19.8f, 44.3f);
        glVertex2f(24.4f, 44.3f);
        glVertex2f(24.4f, 41.5f);
        glVertex2f(19.8f, 41.5f);
    glEnd();

  // box-10 (yello)
    glColor3f(0.6f, 0.55f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(22.5f, 47.3f);
        glVertex2f(26.8f, 47.3f);
        glVertex2f(26.8f, 44.6f);
        glVertex2f(22.5f, 44.6f);
    glEnd();

    // Vertical lines on ship
    glColor3f(1.0f, 1.0f, 0.0f);
    glLineWidth(5.0f);
    glBegin(GL_LINES);
        glVertex2f(27.0f, 52.4f);
        glVertex2f(27.0f, 41.5f);

        glVertex2f(27.6f, 52.4f);
        glVertex2f(27.6f, 41.5f);

        glVertex2f(18.3f, 52.0f);
        glVertex2f(18.3f, 51.4f);

        glVertex2f(18.3f, 51.4f);
        glVertex2f(32.6f, 51.4f);

        glVertex2f(32.6f, 51.4f);
        glVertex2f(32.6f, 52.0f);

        glVertex2f(32.6f, 52.0f);
        glVertex2f(18.3f, 52.0f);

        glVertex2f(27.0f, 52.4f);
        glVertex2f(27.4f, 53.8f);

        glVertex2f(27.4f, 53.8f);
        glVertex2f(27.6f, 52.4f);
        glEnd();

   glColor3f(1.0f, 1.0f, 0.0f);
    glLineWidth(1.8f);
    glBegin(GL_LINES);
        glVertex2f(24.75f, 50.4f);
        glVertex2f(24.75f, 47.4f);
        glEnd();

    // Unfilled triangle
 glColor3f(1.0f, 1.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(24.75f, 47.4f);
        glVertex2f(22.4f, 44.4f);
        glVertex2f(26.9f, 44.4f);
    glEnd();

    // Small yellow quad
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(24.5f, 51.4f);
        glVertex2f(25.0f, 51.4f);
        glVertex2f(25.0f, 50.4f);
        glVertex2f(24.5f, 50.4f);
    glEnd();
glPopMatrix();
    glFlush();
}

void updateShip_J(int value) {
    // Update tree position based on direction
    if (moveShipRight_J) {
        ShipX_J += ShipSpeed_J;
        if (ShipX_J >= 40.0f) {
            ShipX_J = 40.0f; // Clamp to boundary
            moveShipRight_J = false; // Change direction to left
        }
    }
    else {
        ShipX_J -= ShipSpeed_J;
        if (ShipX_J <= -65.0f) {
            ShipX_J = -65.0f; // Clamp to boundary
            moveShipRight_J = true; // Change direction to right
        }
    }

    glutPostRedisplay();
    glutTimerFunc(30, updateShip_J, 0);
}
//Draw mat
void drawmat() {
   glColor3f(0.65f, 0.0f, 0.0f);

    glBegin(GL_POLYGON);
        glVertex2f(50.64f, 14.4f);
        glVertex2f(53.75f, 8.16f);
        glVertex2f(60.22f, 8.65f);
        glVertex2f(56.98f, 13.25f);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(56.98f, 13.25f);
        glVertex2f(61.96f, 13.13f);
        glVertex2f(66.69f, 13.87f);
        glVertex2f(67.68f, 8.65f);
        glVertex2f(60.22f, 8.65f);
    glEnd();

     glBegin(GL_POLYGON);
        glVertex2f(66.69f, 13.87f);
        glVertex2f(69.67f, 14.0f);
        glVertex2f(74.28f, 8.77f);
        glVertex2f(67.68f, 8.65f);
    glEnd();
}

//draw Ball
void drawball() {

    glColor3f(0.529f, 0.808f, 0.922f); // 20% darker turquoise
    drawCircle_J(74.06f, 18.0f, 2.0f, 200); // filled circle

    glColor3f(0.0f, 0.0f, 0.0f); // black cross lines
    glLineWidth(2.0f);
    glBegin(GL_LINES);

    glVertex2f(72.06f, 18.0f); // left edge
    glVertex2f(76.06f, 18.0f); // right edge

    glVertex2f(74.06f, 16.0f); // bottom edge
    glVertex2f(74.06f, 20.0f); // top edge

 glEnd();
}

//all about sky element
void drawPlane_J() {
    glPushMatrix();
    glTranslatef(planeX_J, 73.0f, 0.0f); // Bottom Y = 73
    glScalef(0.4, 0.4, 1);

    // Body
    glColor3f(0.94f, 0.94f, 0.86f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(10.0f, 0.0f);
    glVertex2f(10.0f, 2.0f);
    glVertex2f(0.0f, 2.0f);
    glEnd();

    // Tail
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 2.0f);
    glVertex2f(2.0f, 2.0f);
    glVertex2f(1.0f, 4.0f);
    glVertex2f(0.0f, 4.0f);
    glEnd();

    // Nose
    glBegin(GL_TRIANGLES);
    glVertex2f(10.0f, 0.0f);
    glVertex2f(12.0f, 1.0f);
    glVertex2f(10.0f, 2.0f);
    glEnd();

    // Bottom Wing
    glBegin(GL_QUADS);
    glVertex2f(5.0f, 0.0f);
    glVertex2f(4.0f, -3.0f);
    glVertex2f(5.0f, -3.0f);
    glVertex2f(7.0f, 0.0f);
    glEnd();

    // Top Wing
    glBegin(GL_QUADS);
    glVertex2f(5.0f, 2.0f);
    glVertex2f(3.0f, 4.0f);
    glVertex2f(4.0f, 4.0f);
    glVertex2f(6.0f, 2.0f);
    glEnd();

    // Windows (3 rectangular windows)
    glColor3f(0.3f, 0.6f, 0.9f); // Blue windows

    // Window 1
    glBegin(GL_POLYGON);
    glVertex2f(2.0f, 0.5f);
    glVertex2f(3.0f, 0.5f);
    glVertex2f(3.0f, 1.5f);
    glVertex2f(2.0f, 1.5f);
    glEnd();

    // Window 2
    glBegin(GL_POLYGON);
    glVertex2f(4.5f, 0.5f);
    glVertex2f(5.5f, 0.5f);
    glVertex2f(5.5f, 1.5f);
    glVertex2f(4.5f, 1.5f);
    glEnd();

    // Window 3
    glBegin(GL_POLYGON);
    glVertex2f(7.0f, 0.5f);
    glVertex2f(8.0f, 0.5f);
    glVertex2f(8.0f, 1.5f);
    glVertex2f(7.0f, 1.5f);
    glEnd();

    glPopMatrix();
}

void updatePlane_J(int value) {
    planeX_J += planeSpeed_J;
    if (planeX_J > 120.0f) planeX_J = -30.0f; // Reset if it goes off right side
    glutPostRedisplay();
    glutTimerFunc(30, updatePlane_J, 0);
}

void drawSeat1_J() {

    glColor3f(0.129f, 0.102f, 0.094f);
    glBegin(GL_POLYGON);
    glVertex2f(24.0f, 10.0f);
    glVertex2f(20.0f, 14.0f);
    glVertex2f(16.0f, 14.0f);
    glVertex2f(20.0f, 10.0f);
    glEnd();

    glColor3f(0.741f, 0.243f, 0.031f);
    glBegin(GL_POLYGON);
    glVertex2f(17.0f, 15.5f);
    glVertex2f(21.0f, 15.0f);
    glVertex2f(20.0f, 14.0f);
    glVertex2f(16.0f, 14.0f);
    glEnd();

    glColor3f(0.741f, 0.243f, 0.031f);
    glBegin(GL_POLYGON);
    glVertex2f(25.0f, 10.0f);
    glVertex2f(24.0f, 10.0f);
    glVertex2f(20.0f, 14.0f);
    glVertex2f(21.0f, 15.0f);
    glEnd();

    glColor3f(0.765f, 0.204f, 0.039f);
    glBegin(GL_POLYGON);
    glVertex2f(25.0f, 10.0f);
    glVertex2f(31.0f, 14.0f);
    glVertex2f(25.0f, 14.0f);
    glVertex2f(23.0f, 12.0f);

    glEnd();

    glColor3f(0.278f, 0.149f, 0.074f);
    glBegin(GL_POLYGON);
    glVertex2f(25.0f, 10.0f);
    glVertex2f(31.0f, 14.0f);
    glVertex2f(31.0f, 13.0f);
    glVertex2f(25.0f, 9.0f);
    glEnd();

    glColor3f(0.278f, 0.149f, 0.074f);
    glBegin(GL_POLYGON);
    glVertex2f(25.0f, 10.0f);
    glVertex2f(20.0f, 10.0f);
    glVertex2f(20.0f, 9.0f);
    glVertex2f(25.0f, 9.0f);
    glEnd();

    glColor3f(0.278f, 0.149f, 0.074f);
    glBegin(GL_POLYGON);
    glVertex2f(24.0f, 10.0f);
    glVertex2f(23.0f, 11.0f);
    glVertex2f(22.0f, 6.0f);
    glVertex2f(23.0f, 6.0f);

    glEnd();

    glColor3f(0.278f, 0.149f, 0.074f);
    glBegin(GL_POLYGON);
    glVertex2f(20.0f, 10.0f);
    glVertex2f(19.0f, 11.0f);
    glVertex2f(18.0f, 6.0f);
    glVertex2f(19.0f, 6.0f);
    glEnd();

    glColor3f(0.278f, 0.149f, 0.074f);
    glBegin(GL_POLYGON);
    glVertex2f(30.0f, 13.0f);
    glVertex2f(33.0f, 9.0f);
    glVertex2f(32.0f, 9.0f);
    glVertex2f(29.0f, 12.0f);
    glEnd();

    glColor3f(0.278f, 0.149f, 0.074f);
    glBegin(GL_POLYGON);
    glVertex2f(28.0f, 11.0f);
    glVertex2f(29.0f, 9.0f);
    glVertex2f(28.0f, 9.0f);
    glVertex2f(27.0f, 11.0f);
    glEnd();

    glColor3f(0.129f, 0.102f, 0.094f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(17.0f, 15.5f);
    glVertex2f(21.0f, 15.0f);
    glVertex2f(20.0f, 14.0f);
    glVertex2f(16.0f, 14.0f);
    glEnd();

    glColor3f(0.129f, 0.102f, 0.094f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(25.0f, 10.0f);
    glVertex2f(24.0f, 10.0f);
    glVertex2f(20.0f, 14.0f);
    glVertex2f(21.0f, 15.0f);
    glEnd();

    glColor3f(0.129f, 0.102f, 0.094f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(24.0f, 13.0f);
    glVertex2f(29.5f, 13.0f);

    glEnd();

    glColor3f(0.129f, 0.102f, 0.094f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(23.5f, 12.0f);
    glVertex2f(27.5f, 12.0f);

    glEnd();

}

void drawSeat2_J() {

    glColor3f(0.129f, 0.102f, 0.094f);
    glBegin(GL_POLYGON);
    glVertex2f(39.0f, 10.0f);
    glVertex2f(35.0f, 14.0f);
    glVertex2f(31.0f, 14.0f);
    glVertex2f(35.0f, 10.0f);
    glEnd();

    glColor3f(0.741f, 0.243f, 0.031f);
    glBegin(GL_POLYGON);
    glVertex2f(32.0f, 15.5f);
    glVertex2f(36.0f, 15.0f);
    glVertex2f(35.0f, 14.0f);
    glVertex2f(31.0f, 14.0f);
    glEnd();

    glColor3f(0.741f, 0.243f, 0.031f);
    glBegin(GL_POLYGON);
    glVertex2f(40.0f, 10.0f);
    glVertex2f(39.0f, 10.0f);
    glVertex2f(35.0f, 14.0f);
    glVertex2f(36.0f, 15.0f);
    glEnd();

    glColor4ub(195, 52, 10, 255);
    glBegin(GL_POLYGON);
    glVertex2f(40.0f, 10.0f);
    glVertex2f(46.0f, 14.0f);
    glVertex2f(40.0f, 14.0f);
    glVertex2f(38.0f, 12.0f);
    glEnd();

    glColor3f(0.278f, 0.149f, 0.074f);
    glBegin(GL_POLYGON);
    glVertex2f(40.0f, 10.0f);
    glVertex2f(46.0f, 14.0f);
    glVertex2f(46.0f, 13.0f);
    glVertex2f(40.0f, 9.0f);
    glEnd();

    glColor3f(0.278f, 0.149f, 0.074f);
    glBegin(GL_POLYGON);
    glVertex2f(40.0f, 10.0f);
    glVertex2f(35.0f, 10.0f);
    glVertex2f(35.0f, 9.0f);
    glVertex2f(40.0f, 9.0f);
    glEnd();

    glColor3f(0.278f, 0.149f, 0.074f);
    glBegin(GL_POLYGON);
    glVertex2f(39.0f, 10.0f);
    glVertex2f(38.0f, 11.0f);
    glVertex2f(37.0f, 6.0f);
    glVertex2f(38.0f, 6.0f);
    glEnd();

    glColor3f(0.278f, 0.149f, 0.074f);
    glBegin(GL_POLYGON);
    glVertex2f(35.0f, 10.0f);
    glVertex2f(34.0f, 11.0f);
    glVertex2f(33.0f, 6.0f);
    glVertex2f(34.0f, 6.0f);
    glEnd();

    glColor3f(0.278f, 0.149f, 0.074f);
    glBegin(GL_POLYGON);
    glVertex2f(45.0f, 13.0f);
    glVertex2f(48.0f, 9.0f);
    glVertex2f(47.0f, 9.0f);
    glVertex2f(44.0f, 12.0f);
    glEnd();

    glColor3f(0.278f, 0.149f, 0.074f);
    glBegin(GL_POLYGON);
    glVertex2f(43.0f, 11.0f);
    glVertex2f(44.0f, 9.0f);
    glVertex2f(43.0f, 9.0f);
    glVertex2f(42.0f, 11.0f);
    glEnd();

    glColor3f(0.129f, 0.102f, 0.094f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(32.0f, 15.5f);
    glVertex2f(36.0f, 15.0f);
    glVertex2f(35.0f, 14.0f);
    glVertex2f(31.0f, 14.0f);
    glEnd();

    glColor3f(0.129f, 0.102f, 0.094f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(40.0f, 10.0f);
    glVertex2f(39.0f, 10.0f);
    glVertex2f(35.0f, 14.0f);
    glVertex2f(36.0f, 15.0f);
    glEnd();

    glColor3f(0.129f, 0.102f, 0.094f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(39.0f, 13.0f);
    glVertex2f(44.5f, 13.0f);

    glEnd();

    glColor3f(0.129f, 0.102f, 0.094f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(38.5f, 12.0f);
    glVertex2f(42.5f, 12.0f);

    glEnd();
}

void drawshadow_J() {

    glColor3f(0.2941f, 0.2353f, 0.2431f);
    glBegin(GL_POLYGON);
    glVertex2f(28.0f, 9.0f);
    glVertex2f(33.0f, 9.0f);
    glVertex2f(20.0f, 1.0f);
    glVertex2f(10.0f, 1.0f);
    glVertex2f(18.0f, 6.0f);
    glEnd();

    glColor3f(0.2941f, 0.2353f, 0.2431f);
    glBegin(GL_POLYGON);
    glVertex2f(43.0f, 9.0f);
    glVertex2f(48.0f, 9.0f);
    glVertex2f(35.0f, 1.0f);
    glVertex2f(25.0f, 1.0f);
    glVertex2f(33.0f, 6.0f);
    glEnd();

}

void drawUmbrella_J() {
    glColor3f(0.133f, 0.122f, 0.086f);
    glBegin(GL_POLYGON);
    glVertex2f(27.0f, 7.0f);
    glVertex2f(28.0f, 7.0f);
    glVertex2f(28.0f, 21.0f);
    glVertex2f(27.0f, 21.0f);

    glEnd();

    glColor3f(0.396f, 0.102f, 0.063f);
    glBegin(GL_POLYGON);

    glVertex2f(28.0f, 27.0f);
    glVertex2f(20.0f, 20.0f);
    glVertex2f(23.0f, 21.0f);
    glVertex2f(25.0f, 20.0f);
    glEnd();

    glColor3f(0.624f, 0.141f, 0.043f);
    glBegin(GL_POLYGON);

    glVertex2f(28.0f, 27.0f);
    glVertex2f(30.0f, 20.0f);
    glVertex2f(28.0f, 21.0f);
    glVertex2f(25.0f, 20.0f);
    glEnd();

    glColor3f(0.902f, 0.196f, 0.008f);
    glBegin(GL_POLYGON);

    glVertex2f(28.0f, 27.0f);
    glVertex2f(36.0f, 20.0f);
    glVertex2f(33.0f, 21.0f);
    glVertex2f(30.0f, 20.0f);
    glEnd();

}

void drawUmbrella1_J() {

    glColor3f(0.133f, 0.122f, 0.086f);
    glBegin(GL_POLYGON);
    glVertex2f(27.0f, 7.0f);
    glVertex2f(28.0f, 7.0f);
    glVertex2f(28.0f, 21.0f);
    glVertex2f(27.0f, 21.0f);

    glEnd();

    glColor3f(0.624f, 0.141f, 0.043f);
    glBegin(GL_POLYGON);

    glVertex2f(28.0f, 27.0f);
    glVertex2f(32.0f, 15.0f);
    glVertex2f(30.0f, 17.0f);
    glVertex2f(28.0f, 15.0f);
    glVertex2f(26.0f, 17.0f);

    glVertex2f(23.0f, 15.0f);
    glEnd();

}

void drawDayScene_J() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    drawOcean_J(0.0f, 0.4f, 0.8f);  // A shade of blue
    drawSky_J();
    drawCloud_J(cloudX1_J, 68.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    drawCloud_J(cloudX2_J, 74.0f, 1.2f, 0.95f, 0.95f, 0.95f);
    drawCloud_J(cloudX3_J, 65.0f, 0.8f, 0.9f, 0.9f, 0.9f);
    drawMountain3_J(1.0f, 0.87f, 0.432f);
    drawMountain1_J(0.490f, 0.263f, 0.294f);
    drawMountain2_J(1.0f, 0.0f, 0.432f);
    drawBuilding_J(85.0f, 45.0f, 90.0f, 55.0f, 0.839f, 0.600f, 0.388f);
    drawWindow_J(2.0f, 86.0f, 52.0f, 87.0f, 53.0f, 0.506f, 0.322f, 0.235f);
    drawWindow_J(2.0f, 86.0f, 50.0f, 87.0f, 51.0f, 0.506f, 0.322f, 0.235f);
    drawWindow_J(2.0f, 86.0f, 48.0f, 87.0f, 49.0f, 0.506f, 0.322f, 0.235f);
    drawDoor_J(86.0f, 45.0f, 88.0f, 47.0f, 0.506f, 0.322f, 0.235f);
    drawBuilding_J(92.0f, 45.0f, 100.0f, 65.0f, 0.839f, 0.600f, 0.388f);
    drawWindow_J(4.0f, 93.0f, 60.0f, 95.0f, 62.0f, 0.506f, 0.322f, 0.235f);
    drawWindow_J(4.0f, 93.0f, 56.0f, 95.0f, 58.0f, 0.506f, 0.322f, 0.235f);
    drawWindow_J(4.0f, 93.0f, 52.0f, 95.0f, 54.0f, 0.506f, 0.322f, 0.235f);
    drawDoor_J(94.0f, 45.0f, 98.0f, 50.0f, 0.506f, 0.322f, 0.235f);
    drawBuilding_J(91.0f, 45.0f, 95.0f, 60.0f, 0.839f, 0.600f, 0.388f);
    drawBuilding_J(92.5f, 55.0f, 93.8f, 58.0f, 0.506f, 0.322f, 0.235f);
    drawBuilding_J(92.5f, 51.0f, 93.8f, 54.0f, 0.506f, 0.322f, 0.235f);
    drawDoor_J(92.0f, 45.0f, 94.0f, 49.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 57.0f, 91.0f, 58.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 55.0f, 91.0f, 56.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 53.0f, 91.0f, 54.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 51.0f, 91.0f, 52.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 49.0f, 91.0f, 50.0f, 0.506f, 0.322f, 0.235f);
    drawSun_J(45.0f, 50.0f, 5.0f);
    drawTree_J();
    drawBush_J();
    drawShip_J();
    drawRocks();

    drawshadow_J();
    drawSeat1_J();
    drawSeat2_J();
    drawUmbrella_J();
    drawmat();
    drawCastle();
    drawPlane2(65);
    drawball();
    glutSwapBuffers();
}

void drawNightScene_J() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    drawSand();
    drawOcean_J(0.0f, 0.4f, 0.8f);  // A shade of blue

    drawNightSky_J(0.05f, 0.05f, 0.2f);
    drawStars_J();
    drawCrescentMoon_J(80.0f, 75.0f, 3.0f);

    drawCloud_J(cloudX1_J, 68.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    drawCloud_J(cloudX2_J, 74.0f, 1.2f, 0.95f, 0.95f, 0.95f);
    drawCloud_J(cloudX3_J, 65.0f, 0.8f, 0.9f, 0.9f, 0.9f);
    drawMountain3_J(1.0f, 0.87f, 0.432f);
    drawMountain1_J(0.490f, 0.263f, 0.294f);

    drawMountain2_J(1.0f, 0.0f, 0.432f);

    drawBuilding_J(85.0f, 45.0f, 90.0f, 55.0f, 0.839f, 0.600f, 0.388f);
    drawWindow_J(2.0f, 86.0f, 52.0f, 87.0f, 53.0f, 1.0f, 0.843f, 0.0f);
    drawWindow_J(2.0f, 86.0f, 50.0f, 87.0f, 51.0f, 1.0f, 0.843f, 0.0f);
    drawWindow_J(2.0f, 86.0f, 48.0f, 87.0f, 49.0f, 1.0f, 0.843f, 0.0f);
    drawDoor_J(86.0f, 45.0f, 88.0f, 47.0f, 0.506f, 0.322f, 0.235f);
    drawBuilding_J(92.0f, 45.0f, 100.0f, 65.0f, 0.839f, 0.600f, 0.388f);
    drawWindow_J(4.0f, 93.0f, 60.0f, 95.0f, 62.0f, 1.0f, 0.843f, 0.0f);
    drawWindow_J(4.0f, 93.0f, 56.0f, 95.0f, 58.0f, 1.0f, 0.843f, 0.0f);
    drawWindow_J(4.0f, 93.0f, 52.0f, 95.0f, 54.0f, 1.0f, 0.843f, 0.0f);
    drawDoor_J(94.0f, 45.0f, 98.0f, 50.0f, 0.506f, 0.322f, 0.235f);
    drawBuilding_J(91.0f, 45.0f, 95.0f, 60.0f, 0.839f, 0.600f, 0.388f);
    drawBuilding_J(92.5f, 55.0f, 93.8f, 58.0f, 1.0f, 0.843f, 0.0f);
    drawBuilding_J(92.5f, 51.0f, 93.8f, 54.0f, 1.0f, 0.843f, 0.0f);
    drawDoor_J(92.0f, 45.0f, 94.0f, 49.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 57.0f, 91.0f, 58.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 55.0f, 91.0f, 56.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 53.0f, 91.0f, 54.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 51.0f, 91.0f, 52.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 49.0f, 91.0f, 50.0f, 0.506f, 0.322f, 0.235f);

    drawTree_J();
    drawBush_J();
    drawShip_J();
    drawRocks();

    drawshadow_J();
    drawSeat1_J();
    drawSeat2_J();
    drawUmbrella1_J();
    drawmat();
    drawPlane2(65);
    glutSwapBuffers();
}

void drawRainDayScene_J() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    drawOcean_J(0.0f, 0.4f, 0.8f);  // A shade of blue
    drawSky2_J();
    drawCloud_J(cloudX1_J, 68.0f, 1.0f, 0.4f, 0.4f, 0.4f);
    drawCloud_J(cloudX2_J, 74.0f, 1.2f, 0.65f, 0.65f, 0.65);
    drawCloud_J(cloudX3_J, 65.0f, 0.8f, 0.2f, 0.2f, 0.2f);
    drawCloud_J(10, 66.0f, 0.9f, 0.25f, 0.25f, 0.35f);
    drawCloud_J(70, 70.0f, 0.9f, 0.25f, 0.25f, 0.35f);
    drawMountain3_J(1.0f, 0.87f, 0.432f);
    drawMountain1_J(0.490f, 0.263f, 0.294f);
    drawMountain2_J(1.0f, 0.0f, 0.432f);

    drawBuilding_J(85.0f, 45.0f, 90.0f, 55.0f, 0.839f, 0.600f, 0.388f);
    drawWindow_J(2.0f, 86.0f, 52.0f, 87.0f, 53.0f, 0.506f, 0.322f, 0.235f);
    drawWindow_J(2.0f, 86.0f, 50.0f, 87.0f, 51.0f, 0.506f, 0.322f, 0.235f);
    drawWindow_J(2.0f, 86.0f, 48.0f, 87.0f, 49.0f, 0.506f, 0.322f, 0.235f);
    drawDoor_J(86.0f, 45.0f, 88.0f, 47.0f, 0.506f, 0.322f, 0.235f);
    drawBuilding_J(92.0f, 45.0f, 100.0f, 65.0f, 0.839f, 0.600f, 0.388f);
    drawWindow_J(4.0f, 93.0f, 60.0f, 95.0f, 62.0f, 0.506f, 0.322f, 0.235f);
    drawWindow_J(4.0f, 93.0f, 56.0f, 95.0f, 58.0f, 0.506f, 0.322f, 0.235f);
    drawWindow_J(4.0f, 93.0f, 52.0f, 95.0f, 54.0f, 0.506f, 0.322f, 0.235f);
    drawDoor_J(94.0f, 45.0f, 98.0f, 50.0f, 0.506f, 0.322f, 0.235f);
    drawBuilding_J(91.0f, 45.0f, 95.0f, 60.0f, 0.839f, 0.600f, 0.388f);
    drawBuilding_J(92.5f, 55.0f, 93.8f, 58.0f, 0.506f, 0.322f, 0.235f);
    drawBuilding_J(92.5f, 51.0f, 93.8f, 54.0f, 0.506f, 0.322f, 0.235f);
    drawDoor_J(92.0f, 45.0f, 94.0f, 49.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 57.0f, 91.0f, 58.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 55.0f, 91.0f, 56.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 53.0f, 91.0f, 54.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 51.0f, 91.0f, 52.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 49.0f, 91.0f, 50.0f, 0.506f, 0.322f, 0.235f);

    drawTree_J();
    drawBush_J();
    drawShip_J();
    drawRocks();

    drawSeat1_J();
    drawSeat2_J();
    drawUmbrella_J();

    drawPlane2(65);
    drawRain();
    drawSplashes();

    glutSwapBuffers();
}

void drawRainNightScene_J() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    drawSand();
    drawOcean_J(0.0f, 0.4f, 0.8f);  // A shade of blue

    drawNightSky_J(0.05f, 0.05f, 0.2f);
    drawCloud_J(cloudX1_J, 68.0f, 1.0f, 0.4f, 0.4f, 0.4f);
    drawCloud_J(cloudX2_J, 74.0f, 1.2f, 0.65f, 0.65f, 0.65);
    drawCloud_J(cloudX3_J, 65.0f, 0.8f, 0.2f, 0.2f, 0.2f);
    drawCloud_J(10, 66.0f, 0.9f, 0.25f, 0.25f, 0.35f);
    drawCloud_J(70, 70.0f, 0.9f, 0.25f, 0.25f, 0.35f);
    drawMountain3_J(1.0f, 0.87f, 0.432f);
    drawMountain1_J(0.490f, 0.263f, 0.294f);
    drawMountain2_J(1.0f, 0.0f, 0.432f);

    drawBuilding_J(85.0f, 45.0f, 90.0f, 55.0f, 0.839f, 0.600f, 0.388f);
    drawWindow_J(2.0f, 86.0f, 52.0f, 87.0f, 53.0f, 1.0f, 0.843f, 0.0f);
    drawWindow_J(2.0f, 86.0f, 50.0f, 87.0f, 51.0f, 1.0f, 0.843f, 0.0f);
    drawWindow_J(2.0f, 86.0f, 48.0f, 87.0f, 49.0f, 1.0f, 0.843f, 0.0f);
    drawDoor_J(86.0f, 45.0f, 88.0f, 47.0f, 0.506f, 0.322f, 0.235f);
    drawBuilding_J(92.0f, 45.0f, 100.0f, 65.0f, 0.839f, 0.600f, 0.388f);
    drawWindow_J(4.0f, 93.0f, 60.0f, 95.0f, 62.0f, 1.0f, 0.843f, 0.0f);
    drawWindow_J(4.0f, 93.0f, 56.0f, 95.0f, 58.0f, 1.0f, 0.843f, 0.0f);
    drawWindow_J(4.0f, 93.0f, 52.0f, 95.0f, 54.0f, 1.0f, 0.843f, 0.0f);
    drawDoor_J(94.0f, 45.0f, 98.0f, 50.0f, 0.506f, 0.322f, 0.235f);
    drawBuilding_J(91.0f, 45.0f, 95.0f, 60.0f, 0.839f, 0.600f, 0.388f);
    drawBuilding_J(92.5f, 55.0f, 93.8f, 58.0f, 1.0f, 0.843f, 0.0f);
    drawBuilding_J(92.5f, 51.0f, 93.8f, 54.0f, 1.0f, 0.843f, 0.0f);
    drawDoor_J(92.0f, 45.0f, 94.0f, 49.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 57.0f, 91.0f, 58.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 55.0f, 91.0f, 56.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 53.0f, 91.0f, 54.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 51.0f, 91.0f, 52.0f, 0.506f, 0.322f, 0.235f);
    drawBalcony_J(90.5f, 49.0f, 91.0f, 50.0f, 0.506f, 0.322f, 0.235f);

    drawTree_J();
    drawBush_J();
    drawShip_J();
    drawRocks();

    drawSeat1_J();
    drawSeat2_J();
    drawUmbrella1_J();
    drawPlane2(65);
    drawRain();
    drawSplashes();

    glutSwapBuffers();
}


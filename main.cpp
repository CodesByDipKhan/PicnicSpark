#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <cstdio>
# define PI           3.14159265358979323846
#include <iostream>
#include <GL/gl.h>
#include <stdlib.h>
#include <mmsystem.h>

int currentFrame = 1;// 1 = first page, 2 = second page

bool paused = true;
int trafficLightState = 0;


float airplaneX = -400.0f;
float cloudX = 0.0f;

float car1X = 150;
float car2X = 350;
float car3X = 550;
float car4X = 850;


float car5X = 300;
float car6X = 600;
float car7X = 900;

bool passenger1Visible = true;
bool passenger2Visible = true;

float passenger1X = 530;
float passenger2X = 600;

GLfloat train = -1200.0f;
GLfloat person1 = -50.0f;
GLfloat person2 = -300.0f;
GLfloat person4 = 90.0f;
GLfloat person5 = -250.0f;
GLfloat hourAngle = 0.0f;
GLfloat minuteAngle = 0.0f;
int trainState = 0;
bool trainPaused = false;
bool trainLeft = false;
bool person1Visible = true;
bool person2Visible = true;
bool person4Visible = false;
bool person5Visible = true;
int pauseCounter = 0;
bool doorOpen = false;
float cloudX2[3] = { 300, 600, 1060 };
float cloudY2[3] = { 550, 560, 580 };

float trainX = -200.0f;   // train start position
float cloud1X = 200.0f;
float cloud2X = 500.0f;
float cloud3X = 800.0f;
float cloud4X = 1000.0f;

// Boats
float boat1X = -150.0f;    // boat 1 moves L→R on foreground river
float boat2X = 1300.0f;    // boat 2 moves R→L on foreground river

// Day/Night
bool  isNightMode = false;
float sunX = 200.0f;
float moonX = 1000.0f;

// Cloud positions and speed
float cloud1XX = 235.0f, cloud2XX = 500.0f, cloud3XX = 850.0f;
float cloudSpeed = 1.5f;
const float windowWidth = 1200.0f;

// Car Position and Speed
GLfloat carPos = 1200.0f;
GLfloat carSpeed = 2.0f;

float cloudXa = 0.0f;
float birdX = 0.0f;

static inline void setColor3f(float r, float g, float b)
{
    glColor3f(r, g, b);
}


// Air flow particles
struct Particle {
    float x, y, speed;
};
Particle particles[100];

void init() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1200.0, 0.0, 800.0);
    glMatrixMode(GL_MODELVIEW);  // by laden from here
    // Initialize air flow particles
    for (int i = 0; i < 100; ++i) {
        particles[i] = { (float)(rand() % 1200), (float)(rand() % 800), (float)(rand() % 5 + 1) };
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);   //to here
}
void stopSound() {
    PlaySound(NULL, 0, 0); // stop any playing sound
}


void sound()
{
    PlaySound("citysound.wav", NULL, SND_ASYNC | SND_FILENAME | SND_LOOP);
}

void sound2()
{
    PlaySound("train.wav", NULL, SND_ASYNC | SND_FILENAME | SND_LOOP);
}

void renderBitmapString(float x, float y, void* font, const char* string) {
    glRasterPos2f(x, y);
    while (*string) {
        glutBitmapCharacter(font, *string++);
    }
}

void renderBitmapString(float x, float y, float z, void* font, const char* string)
{
    glRasterPos3f(x, y, z);
    while (*string) {
        glutBitmapCharacter(font, *string++);
    }
}

void drawCircle2(float x, float y, float radius, int segments) {
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i < segments; i++) {
        float angle = 2.0f * PI * i / segments;
        glVertex2f(x + radius * cosf(angle), y + radius * sinf(angle));
    }
    glEnd();
}

void drawCircle3(float cx, float cy, float r, int num_segments) {
    glBegin(GL_POLYGON);
    for (int ii = 0; ii < num_segments; ii++) {
        float theta = 2.0f * 3.1415926f * float(ii) / float(num_segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

void drawBird(float x, float y) {
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(x, y);
    glVertex2f(x + 10, y + 10);
    glVertex2f(x + 20, y);
    glEnd();
    glBegin(GL_LINE_STRIP);
    glVertex2f(x + 20, y);
    glVertex2f(x + 30, y + 10);
    glVertex2f(x + 40, y);
    glEnd();
}



void drawRadialDisc(float x, float y, float r, int seg, float innerR, float innerG, float innerB,
    float outerR, float outerG, float outerB, float alpha = 1.0f) {
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(innerR, innerG, innerB, alpha);
    glVertex2f(x, y);
    glColor4f(outerR, outerG, outerB, alpha);
    for (int i = 0;i <= seg;i++) {
        float t = 2.0f * PI * (float)i / (float)seg;
        glVertex2f(x + r * cosf(t), y + r * sinf(t));
    }
    glEnd();
}

void drawShadowEllipse(float x, float y, float rx, float ry, int seg, float alpha = 0.18f) {
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(0.0f, 0.0f, 0.0f, alpha);
    glVertex2f(x, y);
    glColor4f(0.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0;i <= seg;i++) {
        float t = 2.0f * PI * (float)i / (float)seg;
        glVertex2f(x + rx * cosf(t), y + ry * sinf(t));
    }
    glEnd();
}

void drawSun(float x, float y, float size) {
    setColor3f(1.0f, 1.0f, 0.0f);
    drawCircle2(x, y, size, 30);

    setColor3f(1.0f, 1.0f, 0.3f);
    for (int i = 0; i < 8; i++) {
        float angle = i * PI / 4;
        float x1 = x + (size + 15) * cosf(angle);
        float y1 = y + (size + 15) * sinf(angle);
        float x2 = x + (size + 25) * cosf(angle);
        float y2 = y + (size + 25) * sinf(angle);
        glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glEnd();
    }
}

void drawMoon(float x, float y, float size) {
    setColor3f(0.9f, 0.9f, 0.9f);
    drawCircle2(x, y, size, 30);

    setColor3f(0.7f, 0.7f, 0.7f);
    drawCircle2(x - size * 0.3f, y + size * 0.2f, size * 0.15f, 15);
    drawCircle2(x + size * 0.2f, y - size * 0.1f, size * 0.1f, 15);
    drawCircle2(x - size * 0.1f, y - size * 0.3f, size * 0.08f, 15);
}

void drawCloud2(float x, float y, float size) {
    setColor3f(1.0f, 1.0f, 1.0f);
    drawCircle2(x, y, size, 20);
    drawCircle2(x + size * 0.7f, y, size * 0.8f, 20);
    drawCircle2(x - size * 0.7f, y, size * 0.8f, 20);
    drawCircle2(x + size * 0.3f, y + size * 0.3f, size * 0.6f, 20);
    drawCircle2(x - size * 0.3f, y + size * 0.3f, size * 0.6f, 20);
}

void drawTree(float x, float y, float height, bool isPine) {
    if (isPine) {
        setColor3f(0.0f, 0.4f, 0.0f);
        glBegin(GL_TRIANGLES);
        glVertex2f(x, y + height * 0.4f);
        glVertex2f(x - height * 0.4f, y + height * 0.1f);
        glVertex2f(x + height * 0.4f, y + height * 0.1f);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2f(x, y + height * 0.7f);
        glVertex2f(x - height * 0.3f, y + height * 0.3f);
        glVertex2f(x + height * 0.3f, y + height * 0.3f);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2f(x, y + height);
        glVertex2f(x - height * 0.2f, y + height * 0.6f);
        glVertex2f(x + height * 0.2f, y + height * 0.6f);
        glEnd();

        setColor3f(0.4f, 0.2f, 0.0f);
        glBegin(GL_QUADS);
        glVertex2f(x - height * 0.05f, y);
        glVertex2f(x + height * 0.05f, y);
        glVertex2f(x + height * 0.05f, y + height * 0.15f);
        glVertex2f(x - height * 0.05f, y + height * 0.15f);
        glEnd();
    }
    else {
        setColor3f(0.0f, 0.6f, 0.0f);
        drawCircle2(x, y + height * 0.5f, height * 0.4f, 20);

        setColor3f(0.0f, 0.7f, 0.0f);
        drawCircle2(x - height * 0.1f, y + height * 0.4f, height * 0.3f, 20);
        drawCircle2(x + height * 0.1f, y + height * 0.4f, height * 0.3f, 20);
        drawCircle2(x, y + height * 0.6f, height * 0.25f, 20);

        setColor3f(0.4f, 0.2f, 0.0f);
        glBegin(GL_QUADS);
        glVertex2f(x - height * 0.05f, y);
        glVertex2f(x + height * 0.05f, y);
        glVertex2f(x + height * 0.05f, y + height * 0.2f);
        glVertex2f(x - height * 0.05f, y + height * 0.2f);
        glEnd();
    }
}

void drawRiversideTreeRealistic(float x, float y, float scale) {
    // Ground shadow
    drawShadowEllipse(x + 5 * scale, y - 3 * scale, 28 * scale, 10 * scale, 28, 0.22f);

    // Trunk
    glColor3f(0.36f, 0.22f, 0.09f);
    glBegin(GL_QUADS);
    glVertex2f(x - 5 * scale, y);
    glVertex2f(x + 5 * scale, y);
    glVertex2f(x + 3 * scale, y + 42 * scale);
    glVertex2f(x - 3 * scale, y + 42 * scale);
    glEnd();

    // Side branches
    glBegin(GL_TRIANGLES);
    // left branch
    glVertex2f(x - 2 * scale, y + 28 * scale);
    glVertex2f(x - 28 * scale, y + 40 * scale);
    glVertex2f(x - 22 * scale, y + 44 * scale);
    // right branch
    glVertex2f(x + 2 * scale, y + 34 * scale);
    glVertex2f(x + 30 * scale, y + 48 * scale);
    glVertex2f(x + 22 * scale, y + 52 * scale);
    glEnd();


    // back layer (bigger, darker)
    drawRadialDisc(x - 8 * scale, y + 70 * scale, 36 * scale, 28,
        0.10f, 0.45f, 0.16f,
        0.18f, 0.70f, 0.26f, 0.95f);
    drawRadialDisc(x + 12 * scale, y + 66 * scale, 32 * scale, 28,
        0.10f, 0.45f, 0.16f,
        0.20f, 0.72f, 0.28f, 0.95f);

    // middle layer
    drawRadialDisc(x - 2 * scale, y + 78 * scale, 30 * scale, 28,
        0.12f, 0.50f, 0.18f,
        0.22f, 0.76f, 0.32f, 0.95f);
    drawRadialDisc(x + 18 * scale, y + 78 * scale, 25 * scale, 28,
        0.12f, 0.50f, 0.20f,
        0.24f, 0.78f, 0.34f, 0.95f);

    // top crown highlight
    drawRadialDisc(x + 6 * scale, y + 92 * scale, 22 * scale, 28,
        0.16f, 0.56f, 0.22f,
        0.28f, 0.85f, 0.40f, 0.90f);

    // Rim highlight line to give crisp edge on lit side
    glColor4f(0.90f, 0.98f, 0.90f, 0.7f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0;i < 28;i++) {
        float t = 2.0f * PI * (float)i / 28.0f;
        float rx = 22 * scale, ry = 22 * scale;
        glVertex2f(x + 6 * scale + rx * cosf(t), y + 92 * scale + ry * sinf(t));
    }
    glEnd();
}


void drawBuilding(float x, float y, float width, float height) {
    setColor3f(0.5f, 0.5f, 0.6f);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();

    setColor3f(1.0f, 1.0f, 1.0f);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            float windowX = x + width * 0.1f + j * width * 0.2f;
            float windowY = y + height * 0.1f + i * height * 0.25f;
            glBegin(GL_QUADS);
            glVertex2f(windowX, windowY);
            glVertex2f(windowX + width * 0.1f, windowY);
            glVertex2f(windowX + width * 0.1f, windowY + height * 0.15f);
            glVertex2f(windowX, windowY + height * 0.15f);
            glEnd();
        }
    }
}


void drawTrainCar(float x, float y, float width, float height) {
    setColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();

    setColor3f(0.8f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(x, y + height * 0.7f);
    glVertex2f(x + width, y + height * 0.7f);
    glVertex2f(x + width, y + height * 0.8f);
    glVertex2f(x, y + height * 0.8f);
    glEnd();

    setColor3f(0.0f, 0.0f, 0.4f);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height * 0.3f);
    glVertex2f(x, y + height * 0.3f);
    glEnd();

    setColor3f(0.2f, 0.2f, 0.2f);
    for (int i = 0; i < 3; i++) {
        glBegin(GL_QUADS);
        glVertex2f(x + width * 0.1f + i * width * 0.3f, y + height * 0.4f);
        glVertex2f(x + width * 0.2f + i * width * 0.3f, y + height * 0.4f);
        glVertex2f(x + width * 0.2f + i * width * 0.3f, y + height * 0.65f);
        glVertex2f(x + width * 0.1f + i * width * 0.3f, y + height * 0.65f);
        glEnd();
    }
}

void drawBridgePillar(float x, float y, float width, float height) {
    setColor3f(0.4f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}

void drawBridgeArch(float x, float y, float width, float height) {
    setColor3f(0.5f, 0.3f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}


// simple thin wavy stroke used by both rivers
static void drawWaveLine(float x1, float x2, float y, float amp, float freq, float thickness) {
    glLineWidth(thickness);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= 100; ++i) {
        float t = (float)i / 100.0f;
        float x = x1 + t * (x2 - x1);
        float wy = y + amp * sinf(freq * t * 2.0f * PI);
        glVertex2f(x, wy);
    }
    glEnd();
    glLineWidth(1.0f);
}

// Behind-bridge band: flat blue with a few light strokes
void drawRiverBehindBridge() {
    setColor3f(0.20f, 0.55f, 0.90f);
    glBegin(GL_QUADS);
    glVertex2f(0, 100);
    glVertex2f(1200, 100);
    glVertex2f(1200, 320);
    glVertex2f(0, 320);
    glEnd();

    setColor3f(0.15f, 0.45f, 0.80f);
    glBegin(GL_QUADS);
    glVertex2f(0, 320); glVertex2f(1200, 320); glVertex2f(1200, 323); glVertex2f(0, 323);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(0, 97); glVertex2f(1200, 97); glVertex2f(1200, 100); glVertex2f(0, 100);
    glEnd();

    glColor3f(0.75f, 0.90f, 1.0f);
    drawWaveLine(80, 520, 160, 4.0f, 1.5f, 2.0f);
    drawWaveLine(640, 1150, 180, 3.5f, 1.2f, 2.0f);
    drawWaveLine(120, 1080, 210, 3.0f, 1.6f, 2.0f);
}

// small midground streak (kept but simplified)
void drawRiver(float startX, float endX, float y, float width) {
    setColor3f(0.25f, 0.60f, 0.95f);
    glBegin(GL_QUADS);
    glVertex2f(startX, y);
    glVertex2f(endX, y);
    glVertex2f(endX, y + width);
    glVertex2f(startX, y + width);
    glEnd();

    glColor3f(0.80f, 0.93f, 1.0f);
    drawWaveLine(startX + 10, endX - 10, y + width * 0.55f, 2.0f, 1.2f, 2.0f);
}

// Foreground river: flat blue with a few long thin waves
void drawMainForegroundRiver() {
    setColor3f(0.20f, 0.55f, 0.90f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(1200, 0);
    glVertex2f(1200, 200);
    glVertex2f(0, 200);
    glEnd();

    glColor3f(0.85f, 0.96f, 1.0f);
    drawWaveLine(120, 520, 120, 6.0f, 0.9f, 3.0f);
    drawWaveLine(600, 1080, 130, 5.0f, 0.8f, 3.0f);
    drawWaveLine(260, 940, 90, 4.5f, 1.0f, 3.0f);
}


void drawBoat(float x, float y, float scale) {
    // Hull
    glColor3f(0.6f, 0.2f, 0.1f);
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + 80 * scale, y);
    glVertex2f(x + 70 * scale, y - 20 * scale);
    glVertex2f(x + 10 * scale, y - 20 * scale);

    glEnd();

    // Deck (white)
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(x + 15 * scale, y);
    glVertex2f(x + 65 * scale, y);
    glVertex2f(x + 65 * scale, y + 20 * scale);
    glVertex2f(x + 15 * scale, y + 20 * scale);

    glEnd();

    // Windows
    glColor3f(0.2f, 0.2f, 0.4f);
    for (int i = 0;i < 3;i++) {
        float wx = x + 20 * scale + i * 15 * scale;
        glBegin(GL_QUADS);
        glVertex2f(wx, y + 5 * scale);
        glVertex2f(wx + 8 * scale, y + 5 * scale);
        glVertex2f(wx + 8 * scale, y + 12 * scale);
        glVertex2f(wx, y + 12 * scale);

        glEnd();
    }

    // Mast
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_LINES);
    glVertex2f(x + 40 * scale, y + 20 * scale);
    glVertex2f(x + 40 * scale, y + 50 * scale);

    glEnd();

    // Sail
    glColor3f(1.0f, 0.9f, 0.6f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 40 * scale, y + 20 * scale);
    glVertex2f(x + 40 * scale, y + 50 * scale);
    glVertex2f(x + 65 * scale, y + 20 * scale);

    glEnd();
}

// draw a soft layered hill (darker base, lighter top)
void drawHill(float x, float y, float w, float h) {
    // base (dark)
    glColor3f(0.10f, 0.50f, 0.15f);
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w * 0.85f, y + h * 0.45f);
    glVertex2f(x + w * 0.55f, y + h * 0.75f);
    glVertex2f(x + w * 0.25f, y + h * 0.55f);
    glVertex2f(x + w * 0.05f, y + h * 0.25f);

    glEnd();

    // mid layer
    glColor3f(0.14f, 0.62f, 0.21f);
    glBegin(GL_POLYGON);
    glVertex2f(x + w * 0.05f, y + h * 0.05f);
    glVertex2f(x + w * 0.95f, y + h * 0.05f);
    glVertex2f(x + w * 0.80f, y + h * 0.42f);
    glVertex2f(x + w * 0.55f, y + h * 0.65f);
    glVertex2f(x + w * 0.30f, y + h * 0.48f);
    glVertex2f(x + w * 0.12f, y + h * 0.22f);

    glEnd();

    // highlight ridge
    glColor3f(0.20f, 0.75f, 0.30f);
    glBegin(GL_POLYGON);
    glVertex2f(x + w * 0.18f, y + h * 0.28f);
    glVertex2f(x + w * 0.78f, y + h * 0.28f);
    glVertex2f(x + w * 0.60f, y + h * 0.48f);
    glVertex2f(x + w * 0.42f, y + h * 0.52f);
    glVertex2f(x + w * 0.30f, y + h * 0.42f);

    glEnd();
}

// scatter small grass strokes along a bank
void drawBankGrass(float startX, float endX, float baseY) {
    glColor3f(0.08f, 0.50f, 0.12f);
    for (int i = 0;i < 80;i++) {
        float t = (float)i / 79.0f;
        float x = startX + t * (endX - startX);
        float offset = ((i % 7) - 3) * 1.5f;
        glBegin(GL_LINES);
        glVertex2f(x, baseY + offset);
        glVertex2f(x + 4, baseY + offset + 10 + (i % 3));

        glEnd();
    }
}

// one call that draws both left & right hills and adds riverside trees
void drawRiversideHillsAndTrees() {
    // Left hill hugging the river
    drawHill(-40, 0, 320, 190);
    drawBankGrass(0, 260, 150);

    // Right hill
    drawHill(900, 0, 340, 185);
    drawBankGrass(940, 1180, 145);

    // Plant more realistic trees on slopes (vary scales)
    drawRiversideTreeRealistic(70, 90, 1.1f);
    drawRiversideTreeRealistic(135, 92, 1.2f);
    drawRiversideTreeRealistic(205, 88, 1.0f);

    drawRiversideTreeRealistic(980, 92, 1.15f);
    drawRiversideTreeRealistic(1045, 86, 1.05f);
    drawRiversideTreeRealistic(1115, 98, 1.25f);
}



void drawSmallTree(float x, float y, float height) {
    setColor3f(0.0f, 0.8f, 0.0f);
    drawCircle2(x, y + height * 0.6f, height * 0.7f, 20);

    setColor3f(0.0f, 0.9f, 0.0f);
    drawCircle2(x - height * 0.15f, y + height * 0.5f, height * 0.5f, 20);
    drawCircle2(x + height * 0.15f, y + height * 0.5f, height * 0.5f, 20);
    drawCircle2(x, y + height * 0.7f, height * 0.4f, 20);

    setColor3f(0.4f, 0.2f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(x - height * 0.12f, y);
    glVertex2f(x + height * 0.12f, y);
    glVertex2f(x + height * 0.12f, y + height * 0.4f);
    glVertex2f(x - height * 0.12f, y + height * 0.4f);

    glEnd();
}


void drawClockHands() {
    glPushMatrix();
    glTranslatef(600, 510, 0);
    glRotatef(-minuteAngle, 0, 0, 1);
    glColor3ub(0, 0, 0);
    glBegin(GL_LINES);
    glVertex2f(0, 0);
    glVertex2f(0, 20);
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(600, 510, 0);
    glRotatef(-hourAngle, 0, 0, 1);
    glColor3ub(0, 0, 0);
    glBegin(GL_LINES);
    glVertex2f(0, 0);
    glVertex2f(12, 0);
    glEnd();
    glPopMatrix();
}


void drawMainForegroundRiver(); // forward decl

// no-op (we now draw hills & trees instead of flat fields)
void drawGreenFieldsLikeReference() {}


void animate(int value) {
    // Train
    trainX += 5.0f;
    if (trainX > 1400.0f) trainX = -200.0f;

    // Clouds
    cloud1X -= 0.5f; if (cloud1X < -100.0f) cloud1X = 1300.0f;
    cloud2X -= 0.3f; if (cloud2X < -100.0f) cloud2X = 1300.0f;
    cloud3X -= 1.4f; if (cloud3X < -100.0f) cloud3X = 1300.0f;
    cloud4X -= 0.6f; if (cloud4X < -100.0f) cloud4X = 1300.0f;

    // Boats
    boat1X += 3.0f;    if (boat1X > 1300.0f) boat1X = -150.0f; // L→R
    boat2X -= 4.8f;    if (boat2X < -150.0f) boat2X = 1300.0f; // R→L

    glutPostRedisplay();
    glutTimerFunc(50, animate, 0);
}

void update1(int value) {
    // airplane
    airplaneX += 2.0f;
    if (airplaneX > 1300) airplaneX = -800;

    //CAR MOVEMENT
    float speedUpper = 2.0f;
    float speedLower = 2.5f;

    // If RED light → stop cars before stop line (x < 400)
    if (trafficLightState == 0) {
        if (car1X >= 300) car1X += speedUpper;
        if (car2X >= 300) car2X += speedUpper;
        if (car3X >= 300) car3X += speedUpper;
        if (car4X >= 300) car4X += speedUpper;

        if (car5X >= 300) car5X += speedLower;
        if (car6X >= 300) car6X += speedLower;
        if (car7X >= 300) car7X += speedLower;
    }
    else {

        car1X += speedUpper;
        car2X += speedUpper;
        car3X += speedUpper;
        car4X += speedUpper;

        car5X += speedLower;
        car6X += speedLower;
        car7X += speedLower;
    }

    // Reset cars when off screen
    if (car1X > 2000) car1X = -200;
    if (car2X > 2000) car2X = -200;
    if (car3X > 2000) car3X = -200;
    if (car4X > 2000) car4X = -200;
    if (car5X > 2000) car5X = -200;
    if (car6X > 2000) car6X = -200;
    if (car7X > 2000) car7X = -200;

    // passenger pickup logic
    if (passenger1Visible && car5X + 60 >= passenger1X && car5X <= passenger1X + 20)
        passenger1Visible = false;
    if (passenger2Visible && car5X + 60 >= passenger2X && car5X <= passenger2X + 20)
        passenger2Visible = false;

    // cloud
    cloudX += 0.5f;
    if (cloudX > 1300) cloudX = -400;
}

// Timer function that respects pause
void updateWithPause(int value) {
    if (!paused) {
        update1(value);
    }
    glutPostRedisplay();
    glutTimerFunc(16, updateWithPause, 0);
}


void updateTrafficLight(int value) {

    trafficLightState = (trafficLightState + 1) % 3;

    glutPostRedisplay();

    // Change after delay depending on state
    if (trafficLightState == 0) {        // Red → Green
        glutTimerFunc(3000, updateTrafficLight, 0);  // Red stays 3 sec
    }
    else if (trafficLightState == 2) { // Green → Yellow
        glutTimerFunc(15000, updateTrafficLight, 0);  // Green stays 3 sec
    }
    else if (trafficLightState == 1) { // Yellow → Red
        glutTimerFunc(1000, updateTrafficLight, 0);  // Yellow short (1 sec)
    }
}

void update2(int value) {
    for (int i = 0; i < 3; i++) {
        cloudX2[i] -= 0.5f;
        if (cloudX2[i] < -100) {
            cloudX2[i] = 1300;
        }
    }
    minuteAngle += 1.0f;
    if (minuteAngle >= 360)
    {
        minuteAngle -= 360;
    }
    hourAngle += 0.1f;
    if (hourAngle >= 360)
    {
        hourAngle -= 360;
    }
    if (trainState == 1) {
        if (!trainPaused) {
            train += 2.0f;
            if (train >= -620.0f && pauseCounter == 0) {
                trainPaused = true;
                doorOpen = true;
                pauseCounter = 0;
            }
        }
        else {
            if (person1Visible) {
                person1 += 2.0f;
                if (person1 >= 90.0f) {
                    person1Visible = false;
                }
            }
            if (person2Visible) {
                person2 += 2.0f;
                if (person2 >= 90.0f) {
                    person2Visible = false;
                }
            }
            if (person1Visible == false && person2Visible == false) {
                if (pauseCounter >= (8000 / 16))
                {
                    person4Visible = true;
                    person4 -= 3.0f;
                }
            }
            pauseCounter++;
            if (pauseCounter >= (10000 / 16)) {
                doorOpen = false;
                //trainPaused = false;
                train += 3.0f;
                person5 += 2.0f;
                if (pauseCounter >= (12000 / 16))
                {
                    person5 = 10.0f;
                }
            }
        }
        if (train >= 1200) {
            trainLeft = true;
            trainState = 0;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, update2, 0);
}

void drawCloud(float x, float y) {
    GLfloat radius7 = 40.0f;
    int triangleAmount7 = 100;
    GLfloat twicePi7 = 2 * PI;
    glPushMatrix();
    glTranslatef(x, y, 0);

    // circle 1
    glPushMatrix();
    glTranslatef(0, 0, 0);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount7; i++) {
        glVertex2f(radius7 * cos(i * twicePi7 / triangleAmount7),
            radius7 * sin(i * twicePi7 / triangleAmount7));
    }
    glEnd();
    glPopMatrix();

    // circle 2
    glPushMatrix();
    glTranslatef(40, 0, 0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount7; i++) {
        glVertex2f(radius7 * cos(i * twicePi7 / triangleAmount7),
            radius7 * sin(i * twicePi7 / triangleAmount7));
    }
    glEnd();
    glPopMatrix();

    // circle 3
    glPushMatrix();
    glTranslatef(20, 20, 0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount7; i++) {
        glVertex2f(radius7 * cos(i * twicePi7 / triangleAmount7),
            radius7 * sin(i * twicePi7 / triangleAmount7));
    }
    glEnd();
    glPopMatrix();

    glPopMatrix();
}


// airplane 1
void drawAirplane() {

    glPushMatrix();
    glTranslatef(airplaneX, 0, 0);

    glColor3f(0.2, 0.2, 0.8);
    glBegin(GL_POLYGON);
    glVertex2i(270, 750);
    glVertex2i(310, 750);
    glVertex2i(310, 745);
    glVertex2i(270, 745);
    glEnd();

    // left wing
    glColor3f(0.8, 0.1, 0.1);
    glBegin(GL_POLYGON);
    glVertex2i(280, 745);
    glVertex2i(300, 745);
    glVertex2i(290, 730);
    glVertex2i(270, 730);
    glEnd();

    // tail wing
    glColor3f(0.2, 0.8, 0.2);
    glBegin(GL_POLYGON);
    glVertex2i(270, 750);
    glVertex2i(265, 760);
    glVertex2i(265, 750);
    glEnd();

    // vertical stabilizer
    glColor3f(0.8, 0.5, 0.2);
    glBegin(GL_POLYGON);
    glVertex2i(310, 750);
    glVertex2i(315, 755);
    glVertex2i(310, 755);
    glEnd();

    glPopMatrix();

    // airplane 2 (same but shifted horizontally more)
    glPushMatrix();
    glTranslatef(airplaneX, 0, 0);

    glColor3ub(235, 245, 93);
    glBegin(GL_POLYGON);
    glVertex2i(770, 750);
    glVertex2i(810, 750);
    glVertex2i(810, 745);
    glVertex2i(770, 745);
    glEnd();

    glColor3ub(245, 93, 166);
    glBegin(GL_POLYGON);
    glVertex2i(780, 745);
    glVertex2i(800, 745);
    glVertex2i(790, 730);
    glVertex2i(770, 730);
    glEnd();

    glColor3ub(224, 22, 22);
    glBegin(GL_POLYGON);
    glVertex2i(770, 750);
    glVertex2i(765, 760);
    glVertex2i(765, 750);
    glEnd();

    glColor3f(0.8, 0.5, 0.2);
    glBegin(GL_POLYGON);
    glVertex2i(810, 750);
    glVertex2i(815, 755);
    glVertex2i(810, 755);
    glEnd();

    glPopMatrix();
}

void drawCircle(float x, float y, float r) {
    int i;
    int triangleAmount = 50;
    GLfloat twicePi = 2.0f * 3.1416f;

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            x + (r * cos(i * twicePi / triangleAmount)),
            y + (r * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();
}

void cloud() {
    glPushMatrix();
    glTranslatef(cloudX, 0, 0);  // move clouds horizontally

    glColor3f(0.9, 0.9, 0.9);
    drawCircle(150, 760, 25);
    drawCircle(180, 770, 35);
    drawCircle(210, 760, 30);
    drawCircle(180, 750, 25);

    drawCircle(430, 760, 25);
    drawCircle(460, 770, 35);
    drawCircle(490, 760, 30);
    drawCircle(460, 750, 25);

    drawCircle(1000, 760, 25);
    drawCircle(1030, 770, 35);
    drawCircle(1060, 760, 30);
    drawCircle(1030, 750, 25);

    glPopMatrix();
}

void drawCar(float x, float y, float scale, float r, float g, float b) {
    // Car Body
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    glVertex2i(x, y);
    glVertex2i(x + 160 * scale, y);
    glVertex2i(x + 150 * scale, y + 50 * scale);
    glVertex2i(x + 10 * scale, y + 50 * scale);
    glEnd();

    // Car Top
    glBegin(GL_POLYGON);
    glVertex2i(x + 30 * scale, y + 50 * scale);
    glVertex2i(x + 130 * scale, y + 50 * scale);
    glVertex2i(x + 110 * scale, y + 90 * scale);
    glVertex2i(x + 50 * scale, y + 90 * scale);
    glEnd();

    // Windows
    glColor3f(0.6, 0.9, 1.0);
    glBegin(GL_POLYGON); // Left window
    glVertex2i(x + 45 * scale, y + 55 * scale);
    glVertex2i(x + 70 * scale, y + 55 * scale);
    glVertex2i(x + 65 * scale, y + 85 * scale);
    glVertex2i(x + 50 * scale, y + 85 * scale);
    glEnd();

    glBegin(GL_POLYGON); // Right window
    glVertex2i(x + 80 * scale, y + 55 * scale);
    glVertex2i(x + 115 * scale, y + 55 * scale);
    glVertex2i(x + 105 * scale, y + 85 * scale);
    glVertex2i(x + 85 * scale, y + 85 * scale);
    glEnd();

    // Wheels
    glColor3f(0.0, 0.0, 0.0);
    drawCircle(x + 45 * scale, y - 10 * scale, 20 * scale);
    drawCircle(x + 115 * scale, y - 10 * scale, 20 * scale);

    // Inner rims
    glColor3f(0.5, 0.5, 0.5);
    drawCircle(x + 45 * scale, y - 10 * scale, 10 * scale);
    drawCircle(x + 115 * scale, y - 10 * scale, 10 * scale);

    // Headlight
    glColor3f(1.0, 1.0, 0.5);
    glBegin(GL_POLYGON);
    glVertex2f(x + 150 * scale, y + 15 * scale);
    glVertex2f(x + 160 * scale, y + 15 * scale);
    glVertex2f(x + 160 * scale, y + 35 * scale);
    glVertex2f(x + 150 * scale, y + 35 * scale);
    glEnd();

    // Tail light
    glColor3f(1.0, 0.3, 0.0);
    glBegin(GL_POLYGON);
    glVertex2f(x, y + 15 * scale);
    glVertex2f(x + 10 * scale, y + 15 * scale);
    glVertex2f(x + 10 * scale, y + 35 * scale);
    glVertex2f(x, y + 35 * scale);
    glEnd();
}


//Passenger
void drawPassenger(int x, int y, float r, float g, float b) {
    // Head
    glColor3f(1.0, 0.8, 0.6);
    drawCircle(x, y + 35, 10);

    // Body
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    glVertex2i(x - 8, y + 20);
    glVertex2i(x + 8, y + 20);
    glVertex2i(x + 8, y + 30);
    glVertex2i(x - 8, y + 30);
    glEnd();

    // Legs
    glColor3f(0.2, 0.2, 0.2);
    glBegin(GL_LINES);
    glVertex2i(x - 4, y + 20);
    glVertex2i(x - 4, y);
    glVertex2i(x + 4, y + 20);
    glVertex2i(x + 4, y);
    glEnd();

    // Arms
    glColor3f(0.2, 0.2, 0.2);
    glBegin(GL_LINES);
    glVertex2i(x - 8, y + 25);
    glVertex2i(x - 18, y + 15);
    glVertex2i(x + 8, y + 25);
    glVertex2i(x + 18, y + 15);
    glEnd();
}

//Luggage
void drawLuggage(int x, int y, float r, float g, float b) {
    // Suitcase
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    glVertex2i(x, y);
    glVertex2i(x + 15, y);
    glVertex2i(x + 15, y + 20);
    glVertex2i(x, y + 20);
    glEnd();

    // Handle
    glColor3f(0.0, 0.0, 0.0);
    glBegin(GL_LINES);
    glVertex2i(x + 3, y + 20);
    glVertex2i(x + 12, y + 20);
    glVertex2i(x + 3, y + 20);
    glVertex2i(x + 3, y + 25);
    glVertex2i(x + 12, y + 20);
    glVertex2i(x + 12, y + 25);
    glEnd();
}



void drawStreetLamp(int x, int y) {
    // Base
    glColor3ub(40, 40, 40);
    glBegin(GL_POLYGON);
    glVertex2i(x - 20, y);
    glVertex2i(x + 20, y);
    glVertex2i(x + 15, y + 20);
    glVertex2i(x - 15, y + 20);
    glEnd();

    // Vertical pole
    glColor3ub(60, 60, 60);
    glBegin(GL_POLYGON);
    glVertex2i(x - 5, y + 20);
    glVertex2i(x + 5, y + 20);
    glVertex2i(x + 5, y + 150);
    glVertex2i(x - 5, y + 150);
    glEnd();

    // Horizontal arm
    glColor3ub(60, 60, 60);
    glBegin(GL_POLYGON);
    glVertex2i(x, y + 150);
    glVertex2i(x + 80, y + 150);
    glVertex2i(x + 80, y + 160);
    glVertex2i(x, y + 160);
    glEnd();

    // Lamp head (small box at end of arm)
    glColor3ub(50, 50, 50);
    glBegin(GL_POLYGON);
    glVertex2i(x + 70, y + 140);
    glVertex2i(x + 100, y + 140);
    glVertex2i(x + 100, y + 160);
    glVertex2i(x + 70, y + 160);
    glEnd();

    // Bulb (inside lamp head)
    glColor3f(1.0, 1.0, 0.6);
    drawCircle(x + 85, y + 145, 10);

    // Glow effect
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1.0, 1.0, 0.2, 0.2);
    drawCircle(x + 85, y + 130, 25);
    glDisable(GL_BLEND);
}
//TRAFFIC LIGHT
void drawTrafficLight(int x, int y, int state) {
    // state = 0 (red), 1 (yellow), 2 (green)

    // Pole
    glColor3ub(80, 80, 80);
    glBegin(GL_POLYGON);
    glVertex2i(x - 5, y);
    glVertex2i(x + 5, y);
    glVertex2i(x + 5, y + 120);
    glVertex2i(x - 5, y + 120);
    glEnd();


    // Light box
    glColor3ub(40, 40, 40);
    glBegin(GL_POLYGON);
    glVertex2i(x - 20, y + 120);
    glVertex2i(x + 20, y + 120);
    glVertex2i(x + 20, y + 200);
    glVertex2i(x - 20, y + 200);
    glEnd();


    // Red light
    if (state == 0) glColor3f(1.0, 0.0, 0.0);
    else glColor3f(0.3, 0.0, 0.0);
    drawCircle(x, y + 185, 12);


    // Yellow light
    if (state == 1) glColor3f(1.0, 1.0, 0.0);
    else glColor3f(0.3, 0.3, 0.0);
    drawCircle(x, y + 160, 12);


    // Green light
    if (state == 2) glColor3f(0.0, 1.0, 0.0);
    else glColor3f(0.0, 0.3, 0.0);
    drawCircle(x, y + 135, 12);
}


void drawBench(int x, int y) {
    // Bench legs (left & right)
    glColor3f(0.3, 0.3, 0.3);
    glBegin(GL_POLYGON); // left leg
    glVertex2i(x, y);
    glVertex2i(x + 8, y);
    glVertex2i(x + 8, y + 40);
    glVertex2i(x, y + 40);
    glEnd();
    glBegin(GL_POLYGON); // right leg
    glVertex2i(x + 92, y);
    glVertex2i(x + 100, y);
    glVertex2i(x + 100, y + 40);
    glVertex2i(x + 92, y + 40);
    glEnd();


    // Seat
    glColor3f(0.6, 0.3, 0.0); // brown wood
    glBegin(GL_POLYGON);
    glVertex2i(x, y + 35);
    glVertex2i(x + 100, y + 35);
    glVertex2i(x + 100, y + 55);
    glVertex2i(x, y + 55);
    glEnd();

    // Backrest
    glColor3f(0.55, 0.27, 0.07); // darker brown
    glBegin(GL_POLYGON);
    glVertex2i(x, y + 55);
    glVertex2i(x + 100, y + 55);
    glVertex2i(x + 100, y + 85);
    glVertex2i(x, y + 85);
    glEnd();
}

// Half-circle Function For Clouds
void funcCloudHalfCircle(float radius, float circleX, float circleY) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(circleX, circleY);
    for (int i = 0; i <= 100; i++) {
        float angle = 3.1416f * i / 100;   // from 0 to PI (half circle)
        float x = radius * cosf(angle);
        float y = radius * sinf(angle);
        glVertex2f(circleX + x, circleY + y);
    }
    glEnd();
}

// Sky Cloud (big)
void skyCloudBig(float baseX, float baseY) {
    glColor3f(0.95f, 0.95f, 1.0f); // White cloud color
    funcCloudHalfCircle(120, baseX, baseY);          // bottom base
    funcCloudHalfCircle(80, baseX - 123, baseY);     // left bump
    funcCloudHalfCircle(100, baseX - 8, baseY);      // middle bump
    funcCloudHalfCircle(80, baseX + 90, baseY);      // right bump
}

// Sky Cloud (small)
void skyCloudSmall(float baseX, float baseY) {
    glColor3f(0.95f, 0.95f, 1.0f);
    funcCloudHalfCircle(80, baseX, baseY);          // bottom base
    funcCloudHalfCircle(50, baseX - 70, baseY);     // left bump
    funcCloudHalfCircle(70, baseX, baseY);          // middle bump
    funcCloudHalfCircle(50, baseX + 70, baseY);     // right bump
}

void skyClouds() {
    skyCloudBig(cloud1XX, 640);      // Cloud 1 (big)
    skyCloudSmall(cloud2XX, 570);    // Cloud 2 (small)
    skyCloudBig(cloud3XX, 600);      // Cloud 3 (big)
}


// Tree Function
void funcTree(int treeX, int treeY) {
    // Tree trunk
    glBegin(GL_QUADS);
    glColor3f(0.36f, 0.25f, 0.20f); // Brown trunk
    glVertex2i(76 + treeX, 277 + treeY);
    glVertex2i(86 + treeX, 277 + treeY);
    glVertex2i(86 + treeX, 327 + treeY);
    glVertex2i(76 + treeX, 327 + treeY);
    glEnd();

    // Tree body 1 (lower)
    glBegin(GL_TRIANGLES);
    glColor3f(0.0f, 0.39f, 0.0f); // Green
    glVertex2i(37 + treeX, 327 + treeY);
    glVertex2i(130 + treeX, 327 + treeY);
    glVertex2i(84 + treeX, 384 + treeY);
    glEnd();

    // Tree body 2 (middle)
    glBegin(GL_TRIANGLES);
    glColor3f(0.0f, 0.39f, 0.0f);
    glVertex2i(46 + treeX, 383 + treeY);
    glVertex2i(120 + treeX, 383 + treeY);
    glVertex2i(82 + treeX, 437 + treeY);
    glEnd();

    // Tree body 3 (top )
    glBegin(GL_TRIANGLES);
    glColor3f(0.0f, 0.39f, 0.0f);
    glVertex2i(52 + treeX, 436 + treeY);
    glVertex2i(113 + treeX, 436 + treeY);
    glVertex2i(83 + treeX, 484 + treeY);
    glEnd();
}

// Fence Function
void funcFence(int x) {
    glBegin(GL_QUADS);
    glColor3f(0.36f, 0.20f, 0.09f); // Brown
    glVertex2i(x - 3, 225);
    glVertex2i(x + 3, 225);
    glVertex2i(x + 3, 253);
    glVertex2i(x - 3, 253);
    glEnd();
}


// Car Drawing
void drawCar2() {
    glPushMatrix();
    glTranslatef(carPos, 150, 0.0f);

    // Car Body
    glBegin(GL_POLYGON);
    glColor3f(0.16f, 0.21f, 0.58f); // Blue
    glVertex2i(72, -18);
    glVertex2i(-72, -18);
    glVertex2i(-63, 18);
    glVertex2i(72, 18);
    glEnd();

    //car Roof
    glBegin(GL_POLYGON);
    glColor3f(0.16f, 0.21f, 0.58f);
    glVertex2i(45, 18);
    glVertex2i(-36, 18);
    glVertex2i(-18, 45);
    glVertex2i(36, 45);
    glEnd();

    // Window 1
    glBegin(GL_POLYGON);
    glColor3f(0.36f, 0.68f, 0.89f);
    glVertex2i(36, 18);
    glVertex2i(9, 18);
    glVertex2i(9, 36);
    glVertex2i(32, 36);
    glEnd();

    // Window 2
    glBegin(GL_POLYGON);
    glColor3f(0.36f, 0.68f, 0.89f);
    glVertex2i(0, 18);
    glVertex2i(-32, 18);
    glVertex2i(-18, 36);
    glVertex2i(0, 36);
    glEnd();

    // Wheels
    int r = 14;
    for (int cx = -45; cx <= 45; cx += 90) {
        glBegin(GL_POLYGON);
        glColor3f(0.2f, 0.2f, 0.2f); // Dark Gray
        for (int i = 0; i < 100; i++) {
            float theta = 2.0f * 3.1416f * i / 100;
            int x = r * cosf(theta) - cx;
            int y = r * sinf(theta) - 18;
            glVertex2i(x, y);
        }
        glEnd();
    }
    glPopMatrix();
}

// Combined Update for Clouds and Car
void update3(int value) {
    // Update cloud positions
    cloud1XX += cloudSpeed;
    cloud2XX += cloudSpeed;
    cloud3XX += cloudSpeed;
    if (cloud1XX > windowWidth + 200) cloud1XX = -200;
    if (cloud2XX > windowWidth + 200) cloud2XX = -200;
    if (cloud3XX > windowWidth + 200) cloud3XX = -200;

    // Update car position
    carPos -= carSpeed;
    if (carPos < -144) carPos = 1344;

    glutPostRedisplay();
    glutTimerFunc(16, update3, 0);
}

void update4(int value) {
    // Update cloud position
    cloudXa += 0.1f;
    if (cloudXa > 1450) {
        cloudXa = -1450;
    }

    // Update bird position
    birdX += 0.5f;
    if (birdX > 1200) {
        birdX = -200;
    }

    // Update air flow particles
    for (int i = 0; i < 100; ++i) {
        particles[i].x += particles[i].speed;
        if (particles[i].x > 1200) {
            particles[i].x = 0;
            particles[i].y = rand() % 800;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update4, 0);
}



void display1() {
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(275 - 50, 400 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "NAME");
    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(180 - 50, 360 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "ARNAB HASAN KABBO");
    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(130 - 50, 330 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "MD.WAHIDUZZAMAN KHAN DIP");
    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(200 - 50, 300 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "TANVIR MAHTAB");
    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(130 - 50, 270 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "ABU BOKOR SIDDIK LADEN");
    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(170 - 50, 240 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "ABED RAHMAN BHUIYAN");




    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(700 - 70, 400 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "ID");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(650 - 70, 360 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "23-50280-1");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(650 - 70, 330 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "22-48505-3");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(650 - 70, 300 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "23-50106-1");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(650 - 70, 270 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "23-51363-1");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(650 - 70, 240 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "23-50144-1");


    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(900 - 120, 400 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "SERIAL");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(930 - 120, 360 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "23");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(930 - 120, 330 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "14");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(930 - 120, 300 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "17");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(930 - 120, 270 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "34");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(930 - 120, 240 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "18");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(900 + 100, 400 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "CONTRIBUTION");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(930 + 120, 360 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "26%");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(930 + 120, 330 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "26%");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(930 + 120, 300 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "16%");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(930 + 120, 270 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "16%");

    glColor3ub(237, 52, 17); // Red text
    renderBitmapString(930 + 120, 240 - 230, GLUT_BITMAP_TIMES_ROMAN_24, "16%");


    glColor3ub(0, 0, 0);
    renderBitmapString(260, 540, GLUT_BITMAP_TIMES_ROMAN_24, "AMERICAN INTERNATIONAL UNIVERSITY-BANGLADESH");

    glColor3ub(0, 0, 0);
    renderBitmapString(460, 500, GLUT_BITMAP_TIMES_ROMAN_24, "COMPUTER GRAPHICS");

    glColor3ub(95, 109, 222);
    renderBitmapString(480, 460, GLUT_BITMAP_TIMES_ROMAN_24, "SUMMER: 2024-2025");

    glColor3ub(95, 109, 222);
    renderBitmapString(530, 420, GLUT_BITMAP_TIMES_ROMAN_24, "SECTION: E");

    glColor3ub(20, 97, 35);
    renderBitmapString(500, 380, GLUT_BITMAP_TIMES_ROMAN_24, "FINAL PROJECT");

    glColor3ub(87, 38, 21);
    renderBitmapString(500, 340, GLUT_BITMAP_TIMES_ROMAN_24, "SUPERVISED BY");

    glColor3ub(0, 0, 0);
    renderBitmapString(465, 300, GLUT_BITMAP_TIMES_ROMAN_24, "MAHFUJUR RAHMAN");

    glColor3ub(0, 0, 0);
    renderBitmapString(340, 260, GLUT_BITMAP_TIMES_ROMAN_24, "ASSISTANT PROFESSOR, COMPUTER SCIENCE");

    glColor3ub(0, 10, 99);
    renderBitmapString(500, 220, GLUT_BITMAP_TIMES_ROMAN_24, "SUBMITTED BY");

    glFlush();
}

void display2() {
    glClearColor(0.67f, 0.89f, 0.90f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0, 0.0, 0.0);
    renderBitmapString(450, 750, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Picnic Spark -> Navigation Panel");
    renderBitmapString(410, 720, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "=============================");
    glColor3f(0.0, 0.0, 0.0);
    renderBitmapString(100, 680, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "1. Cover Page -press 1");
    renderBitmapString(100, 640, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Designed By Arnab Hasan Kabbo ; ID : 23-50280-1 ; Serial: 23");
    renderBitmapString(100, 600, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "2. Navigation panel -press 2");
    renderBitmapString(100, 560, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Designed By MD.Wahiduzzaman Khan Dip ; ID : 22-48505-3 ; Serial: 14");
    renderBitmapString(100, 520, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "3. Scenario 1 (City Life) -press 3 (press 'spacebar to start animation') ");
    renderBitmapString(100, 480, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Designed By Arnab Hasan Kabbo ; ID : 23-50280-1 ; Serial: 23");
    renderBitmapString(100, 440, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "4. Scenario 2 (Railstation) -press 4 (PRESS 't/T' FOR TRAIN)");
    renderBitmapString(100, 400, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Designed By MD.Wahiduzzaman Khan Dip ; ID : 22-48505-3 ; Serial: 14");
    renderBitmapString(100, 360, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "5. Scenario 3 (Train going on a bridge) -press 5 (PRESS 'N' FOR NIGHT, 'D' FOR DAY)");
    renderBitmapString(100, 320, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Designed By Abed Rahman Bhuiyan ; ID : 23-50141-1 ; Serial: 18");
    renderBitmapString(100, 280, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "6. Scenario 4 (Village Road) -press 6");
    renderBitmapString(100, 240, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Designed By Tanvir Mahtab ; ID : 23-50106-1 ; Serial: 17");
    renderBitmapString(100, 200, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "7. Scenario 5 (Picnic Spot) -press 7");
    renderBitmapString(100, 160, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Designed By Abu Bokor Siddik Laden ; ID : 23-51363-1 ; Serial: 34");

    glFlush();
}


void display3() {
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);   // Set background color to white and opaque
    glClear(GL_COLOR_BUFFER_BIT);  // Clear the color buffer (background)



    // bellow green grass
    glColor3ub(37, 128, 6); // green color
    glBegin(GL_QUADS);
    glVertex2i(0, 0);
    glVertex2i(0, 90);
    glVertex2i(1200, 90);
    glVertex2i(1200, 0);

    glEnd();

    // footpath
    glColor3ub(168, 162, 162); // ash  color
    glBegin(GL_QUADS);
    glVertex2i(0, 90);
    glVertex2i(0, 180);
    glVertex2i(1200, 180);
    glVertex2i(1200, 90);
    glEnd();

    // road side grass
    glColor3ub(55, 115, 76); // green color
    glBegin(GL_QUADS);
    glVertex2i(0, 180);
    glVertex2i(0, 210);
    glVertex2i(1200, 210);
    glVertex2i(1200, 180);

    glEnd();

    //road
    glColor3ub(46, 45, 45); // black color
    glBegin(GL_QUADS);
    glVertex2i(0, 210);
    glVertex2i(0, 410);
    glVertex2i(1200, 410);
    glVertex2i(1200, 210);

    glEnd();

    // road divider

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(0, 280 + 30);
    glVertex2i(0, 290 + 30);
    glVertex2i(100, 290 + 30);
    glVertex2i(100, 280 + 30);

    glEnd();

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(150, 280 + 30);
    glVertex2i(150, 290 + 30);
    glVertex2i(250, 290 + 30);
    glVertex2i(250, 280 + 30);

    glEnd();

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(300, 280 + 30);
    glVertex2i(300, 290 + 30);
    glVertex2i(430, 290 + 30);
    glVertex2i(430, 280 + 30);

    glEnd();

    //zebra crossing

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(460, 420);
    glVertex2i(460, 430);
    glVertex2i(580, 430);
    glVertex2i(580, 420);

    glEnd();

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(460, 390 - 20);
    glVertex2i(460, 400 - 20);
    glVertex2i(580, 400 - 20);
    glVertex2i(580, 390 - 20);

    glEnd();

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(460, 390 - 40);
    glVertex2i(460, 400 - 40);
    glVertex2i(580, 400 - 40);
    glVertex2i(580, 390 - 40);

    glEnd();

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(460, 390 - 60);
    glVertex2i(460, 400 - 60);
    glVertex2i(580, 400 - 60);
    glVertex2i(580, 390 - 60);

    glEnd();

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(460, 390 - 80);
    glVertex2i(460, 400 - 80);
    glVertex2i(580, 400 - 80);
    glVertex2i(580, 390 - 80);

    glEnd();

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(460, 390 - 100);
    glVertex2i(460, 400 - 100);
    glVertex2i(580, 400 - 100);
    glVertex2i(580, 390 - 100);

    glEnd();

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(460, 390 - 120);
    glVertex2i(460, 400 - 120);
    glVertex2i(580, 400 - 120);
    glVertex2i(580, 390 - 120);

    glEnd();

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(460, 390 - 140);
    glVertex2i(460, 400 - 140);
    glVertex2i(580, 400 - 140);
    glVertex2i(580, 390 - 140);

    glEnd();

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(460, 390 - 160);
    glVertex2i(460, 400 - 160);
    glVertex2i(580, 400 - 160);
    glVertex2i(580, 390 - 160);

    glEnd();



    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(610, 280 + 30);
    glVertex2i(610, 290 + 30);
    glVertex2i(750, 290 + 30);
    glVertex2i(750, 280 + 30);

    glEnd();

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(800, 280 + 30);
    glVertex2i(800, 290 + 30);
    glVertex2i(900, 290 + 30);
    glVertex2i(900, 280 + 30);

    glEnd();


    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(950, 280 + 30);
    glVertex2i(950, 290 + 30);
    glVertex2i(1050, 290 + 30);
    glVertex2i(1050, 280 + 30);

    glEnd();

    glColor3ub(253, 255, 245); // white color
    glBegin(GL_QUADS);
    glVertex2i(1100, 280 + 30);
    glVertex2i(1100, 290 + 30);
    glVertex2i(1200, 290 + 30);
    glVertex2i(1200, 280 + 30);

    glEnd();

    //footpath upper
    glColor3ub(194, 159, 159); // light brown color
    glBegin(GL_QUADS);
    glVertex2i(0, 410);
    glVertex2i(0, 480);
    glVertex2i(1200, 480);
    glVertex2i(1200, 410);

    glEnd();

    // grass bellow building
    glColor3ub(37, 128, 6); // green color
    glBegin(GL_QUADS);
    glVertex2i(0, 480);
    glVertex2i(0, 510);
    glVertex2i(1200, 510);
    glVertex2i(1200, 480);

    glEnd();


    //sky area
    glColor3ub(156, 239, 255); // blue color
    glBegin(GL_QUADS);
    glVertex2i(0, 510);
    glVertex2i(0, 800);
    glVertex2i(1200, 800);
    glVertex2i(1200, 510);

    glEnd();


    // background building shadow (shadow blue color)
    glColor3ub(90, 188, 209);

    glBegin(GL_POLYGON);

    glVertex2i(0, 510);
    glVertex2i(0, 670);
    glVertex2i(50, 670);
    glVertex2i(50, 630);
    glVertex2i(100, 630);
    glVertex2i(100, 660);
    glVertex2i(150, 660);
    glVertex2i(150, 610);
    glVertex2i(200, 610);
    glVertex2i(200, 660);
    glVertex2i(250, 660);
    glVertex2i(250, 640);
    glVertex2i(300, 640);
    glVertex2i(300, 670);
    glVertex2i(350, 670);
    glVertex2i(350, 630);
    glVertex2i(400, 630);
    glVertex2i(400, 660);
    glVertex2i(450, 660);
    glVertex2i(450, 620);
    glVertex2i(500, 620);
    glVertex2i(500, 660);
    glVertex2i(550, 660);
    glVertex2i(550, 630);
    glVertex2i(600, 630);
    glVertex2i(600, 660);
    glVertex2i(680, 660);
    glVertex2i(680, 620);
    glVertex2i(760, 620);
    glVertex2i(760, 670);
    glVertex2i(840, 670);
    glVertex2i(840, 630);
    glVertex2i(920, 630);
    glVertex2i(920, 660);
    glVertex2i(1000, 660);
    glVertex2i(1000, 620);
    glVertex2i(1080, 620);
    glVertex2i(1080, 670);
    glVertex2i(1160, 670);
    glVertex2i(1160, 630);
    glVertex2i(1200, 630);
    glVertex2i(1200, 510);


    glEnd();


    glColor3ub(255, 251, 66); // Yellow sun
    drawCircle(670, 790, 50); // Sun position and size


    drawAirplane();


    cloud();


    if (passenger1Visible) {
        drawPassenger(passenger1X, 180, 0.0, 0.0, 0.8);   // blue shirt
        drawLuggage(passenger1X + 20, 180, 0.8, 0.2, 0.2); // red suitcase
    }

    if (passenger2Visible) {
        drawPassenger(passenger2X, 180, 0.0, 0.6, 0.0);   // green shirt
        drawLuggage(passenger2X + 20, 180, 0.9, 0.6, 0.1); // yellow suitcase
    }


    //building blocks

//building 1

    glColor3ub(122, 64, 51);
    glBegin(GL_POLYGON);
    glVertex2i(135, 670);
    glVertex2i(170, 650);
    glVertex2i(170, 630);
    glVertex2i(330, 630);
    glVertex2i(300, 670);
    // glVertex2i(270, 745);
    glEnd();

    glColor3ub(232, 85, 56);
    glBegin(GL_QUADS);
    glVertex2i(70, 495);
    glVertex2i(70, 650);
    glVertex2i(170, 650);
    glVertex2i(170, 495);

    glEnd();

    glColor3ub(232, 85, 56);
    glBegin(GL_TRIANGLES);
    glVertex2i(70, 650);
    glVertex2i(120, 680);
    glVertex2i(170, 650);
    glEnd();

    glColor3ub(255, 145, 125);
    glBegin(GL_QUADS);
    glVertex2i(170, 495);
    glVertex2i(170, 630);
    glVertex2i(330, 630);
    glVertex2i(330, 495);

    glEnd();


    glColor3ub(73, 252, 188);
    glBegin(GL_QUADS);
    glVertex2i(100, 595);
    glVertex2i(100, 610);
    glVertex2i(130, 610);
    glVertex2i(130, 595);

    glEnd();

    glColor3ub(73, 252, 188);
    glBegin(GL_QUADS);
    glVertex2i(100, 565);
    glVertex2i(100, 580);
    glVertex2i(130, 580);
    glVertex2i(130, 565);

    glEnd();

    glColor3ub(73, 252, 188);
    glBegin(GL_QUADS);
    glVertex2i(100, 535);
    glVertex2i(100, 550);
    glVertex2i(130, 550);
    glVertex2i(130, 535);

    glEnd();

    glColor3ub(73, 252, 188);
    glBegin(GL_QUADS);
    glVertex2i(180, 530);
    glVertex2i(180, 550);
    glVertex2i(200, 550);
    glVertex2i(200, 530);

    glEnd();
    glColor3ub(73, 252, 188); // gray color
    glBegin(GL_QUADS);
    glVertex2i(180, 560);
    glVertex2i(180, 580);
    glVertex2i(200, 580);
    glVertex2i(200, 560);

    glEnd();
    glColor3ub(73, 252, 188); // gray color
    glBegin(GL_QUADS);
    glVertex2i(180, 590);
    glVertex2i(180, 610);
    glVertex2i(200, 610);
    glVertex2i(200, 590);

    glEnd();


    glColor3ub(73, 252, 188); // gray color
    glBegin(GL_QUADS);
    glVertex2i(180 + 80, 530);
    glVertex2i(180 + 80, 550);
    glVertex2i(200 + 80, 550);
    glVertex2i(200 + 80, 530);

    glEnd();
    glColor3ub(73, 252, 188); // gray color
    glBegin(GL_QUADS);
    glVertex2i(180 + 80, 560);
    glVertex2i(180 + 80, 580);
    glVertex2i(200 + 80, 580);
    glVertex2i(200 + 80, 560);

    glEnd();
    glColor3ub(73, 252, 188); // gray color
    glBegin(GL_QUADS);
    glVertex2i(180 + 80, 590);
    glVertex2i(180 + 80, 610);
    glVertex2i(200 + 80, 610);
    glVertex2i(200 + 80, 590);

    glEnd();


    glColor3ub(240, 232, 175); // gray color
    glBegin(GL_QUADS);
    glVertex2i(210, 560);
    glVertex2i(210, 600);
    glVertex2i(250, 600);
    glVertex2i(250, 560);
    glEnd();

    glColor3ub(240, 232, 175); // gray color
    glBegin(GL_QUADS);
    glVertex2i(210, 500);
    glVertex2i(210, 540);
    glVertex2i(250, 540);
    glVertex2i(250, 500);
    glEnd();

    // building 2

    glColor3ub(230, 212, 188);
    glBegin(GL_POLYGON);
    glVertex2i(700, 495);
    glVertex2i(700, 660);
    glVertex2i(730, 680);
    glVertex2i(800, 680);
    glVertex2i(800, 630);
    glVertex2i(830, 600);
    glVertex2i(830, 495);
    glEnd();

    glColor3ub(219, 127, 24);
    glBegin(GL_POLYGON);
    glVertex2i(730, 630);
    glVertex2i(800, 630);
    glVertex2i(830, 600);
    glVertex2i(760, 600);

    glEnd();

    glColor3ub(245, 230, 211); // gray color
    glBegin(GL_QUADS);
    glVertex2i(830, 600);
    glVertex2i(830, 495);
    glVertex2i(760, 495);
    glVertex2i(760, 600);

    glEnd();


    glColor3ub(73, 252, 188); // gray color
    glBegin(GL_QUADS);
    glVertex2i(710, 590);
    glVertex2i(710, 610);
    glVertex2i(730, 610);
    glVertex2i(730, 590);

    glEnd();
    glColor3ub(73, 252, 188); // gray color
    glBegin(GL_QUADS);
    glVertex2i(710, 590 - 30);
    glVertex2i(710, 610 - 30);
    glVertex2i(730, 610 - 30);
    glVertex2i(730, 590 - 30);

    glEnd();
    glColor3ub(73, 252, 188); // gray color
    glBegin(GL_QUADS);
    glVertex2i(710, 590 - 60);
    glVertex2i(710, 610 - 60);
    glVertex2i(730, 610 - 60);
    glVertex2i(730, 590 - 60);
    glEnd();

    glColor3ub(73, 252, 188); // gray color
    glBegin(GL_QUADS);
    glVertex2i(710, 590 + 30);
    glVertex2i(710, 610 + 30);
    glVertex2i(730, 610 + 30);
    glVertex2i(730, 590 + 30);

    glEnd();



    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(750, 510);
    glVertex2i(750, 520);
    glVertex2i(820, 520);
    glVertex2i(820, 510);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(750, 510 + 20);
    glVertex2i(750, 520 + 20);
    glVertex2i(820, 520 + 20);
    glVertex2i(820, 510 + 20);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(750, 510 + 40);
    glVertex2i(750, 520 + 40);
    glVertex2i(820, 520 + 40);
    glVertex2i(820, 510 + 40);

    glEnd();


    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(750, 510 + 60);
    glVertex2i(750, 520 + 60);
    glVertex2i(820, 520 + 60);
    glVertex2i(820, 510 + 60);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(750 - 10, 510 + 130);
    glVertex2i(750 - 10, 520 + 130);
    glVertex2i(800 - 10, 520 + 130);
    glVertex2i(800 - 10, 510 + 130);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(750 - 10, 510 + 150);
    glVertex2i(750 - 10, 520 + 150);
    glVertex2i(800 - 10, 520 + 150);
    glVertex2i(800 - 10, 510 + 150);

    glEnd();

    // building 3



    glColor3ub(245, 230, 211); // gray color
    glBegin(GL_QUADS);
    glVertex2i(900, 495);
    glVertex2i(900, 680);
    glVertex2i(1100, 680);
    glVertex2i(1100, 495);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910, 660);
    glVertex2i(910, 670);
    glVertex2i(960, 670);
    glVertex2i(960, 660);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910, 660 - 20);
    glVertex2i(910, 670 - 20);
    glVertex2i(960, 670 - 20);
    glVertex2i(960, 660 - 20);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910, 660 - 40);
    glVertex2i(910, 670 - 40);
    glVertex2i(960, 670 - 40);
    glVertex2i(960, 660 - 40);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910, 660 - 60);
    glVertex2i(910, 670 - 60);
    glVertex2i(960, 670 - 60);
    glVertex2i(960, 660 - 60);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910, 660 - 80);
    glVertex2i(910, 670 - 80);
    glVertex2i(960, 670 - 80);
    glVertex2i(960, 660 - 80);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910, 660 - 100);
    glVertex2i(910, 670 - 100);
    glVertex2i(960, 670 - 100);
    glVertex2i(960, 660 - 100);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910, 660 - 120);
    glVertex2i(910, 670 - 120);
    glVertex2i(960, 670 - 120);
    glVertex2i(960, 660 - 120);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910, 660 - 140);
    glVertex2i(910, 670 - 140);
    glVertex2i(960, 670 - 140);
    glVertex2i(960, 660 - 140);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910, 660 - 160);
    glVertex2i(910, 670 - 160);
    glVertex2i(960, 670 - 160);
    glVertex2i(960, 660 - 160);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910 + 130, 660);
    glVertex2i(910 + 130, 670);
    glVertex2i(960 + 130, 670);
    glVertex2i(960 + 130, 660);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910 + 130, 660 - 160);
    glVertex2i(910 + 130, 670 - 160);
    glVertex2i(960 + 130, 670 - 160);
    glVertex2i(960 + 130, 660 - 160);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910 + 130, 660 - 20);
    glVertex2i(910 + 130, 670 - 20);
    glVertex2i(960 + 130, 670 - 20);
    glVertex2i(960 + 130, 660 - 20);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910 + 130, 660 - 40);
    glVertex2i(910 + 130, 670 - 40);
    glVertex2i(960 + 130, 670 - 40);
    glVertex2i(960 + 130, 660 - 40);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910 + 130, 660 - 60);
    glVertex2i(910 + 130, 670 - 60);
    glVertex2i(960 + 130, 670 - 60);
    glVertex2i(960 + 130, 660 - 60);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910 + 130, 660 - 80);
    glVertex2i(910 + 130, 670 - 80);
    glVertex2i(960 + 130, 670 - 80);
    glVertex2i(960 + 130, 660 - 80);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910 + 130, 660 - 100);
    glVertex2i(910 + 130, 670 - 100);
    glVertex2i(960 + 130, 670 - 100);
    glVertex2i(960 + 130, 660 - 100);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910 + 130, 660 - 120);
    glVertex2i(910 + 130, 670 - 120);
    glVertex2i(960 + 130, 670 - 120);
    glVertex2i(960 + 130, 660 - 120);

    glEnd();
    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910 + 130, 660 - 140);
    glVertex2i(910 + 130, 670 - 140);
    glVertex2i(960 + 130, 670 - 140);
    glVertex2i(960 + 130, 660 - 140);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(910 + 130, 660 - 160);
    glVertex2i(910 + 130, 670 - 160);
    glVertex2i(960 + 130, 670 - 160);
    glVertex2i(960 + 130, 660 - 160);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970, 660);
    glVertex2i(970, 670);
    glVertex2i(990, 670);
    glVertex2i(990, 660);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970, 660 - 20);
    glVertex2i(970, 670 - 20);
    glVertex2i(990, 670 - 20);
    glVertex2i(990, 660 - 20);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970, 660 - 40);
    glVertex2i(970, 670 - 40);
    glVertex2i(990, 670 - 40);
    glVertex2i(990, 660 - 40);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970, 660 - 60);
    glVertex2i(970, 670 - 60);
    glVertex2i(990, 670 - 60);
    glVertex2i(990, 660 - 60);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970, 660 - 80);
    glVertex2i(970, 670 - 80);
    glVertex2i(990, 670 - 80);
    glVertex2i(990, 660 - 80);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970, 660 - 100);
    glVertex2i(970, 670 - 100);
    glVertex2i(990, 670 - 100);
    glVertex2i(990, 660 - 100);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970, 660 - 120);
    glVertex2i(970, 670 - 120);
    glVertex2i(990, 670 - 120);
    glVertex2i(990, 660 - 120);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970, 660 - 140);
    glVertex2i(970, 670 - 140);
    glVertex2i(990, 670 - 140);
    glVertex2i(990, 660 - 140);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970, 660 - 160);
    glVertex2i(970, 670 - 160);
    glVertex2i(990, 670 - 160);
    glVertex2i(990, 660 - 160);

    glEnd();


    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970 + 40, 660);
    glVertex2i(970 + 40, 670);
    glVertex2i(990 + 40, 670);
    glVertex2i(990 + 40, 660);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970 + 40, 660 - 20);
    glVertex2i(970 + 40, 670 - 20);
    glVertex2i(990 + 40, 670 - 20);
    glVertex2i(990 + 40, 660 - 20);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970 + 40, 660 - 40);
    glVertex2i(970 + 40, 670 - 40);
    glVertex2i(990 + 40, 670 - 40);
    glVertex2i(990 + 40, 660 - 40);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970 + 40, 660 - 60);
    glVertex2i(970 + 40, 670 - 60);
    glVertex2i(990 + 40, 670 - 60);
    glVertex2i(990 + 40, 660 - 60);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970 + 40, 660 - 80);
    glVertex2i(970 + 40, 670 - 80);
    glVertex2i(990 + 40, 670 - 80);
    glVertex2i(990 + 40, 660 - 80);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970 + 40, 660 - 100);
    glVertex2i(970 + 40, 670 - 100);
    glVertex2i(990 + 40, 670 - 100);
    glVertex2i(990 + 40, 660 - 100);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970 + 40, 660 - 120);
    glVertex2i(970 + 40, 670 - 120);
    glVertex2i(990 + 40, 670 - 120);
    glVertex2i(990 + 40, 660 - 120);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970 + 40, 660 - 140);
    glVertex2i(970 + 40, 670 - 140);
    glVertex2i(990 + 40, 670 - 140);
    glVertex2i(990 + 40, 660 - 140);

    glEnd();

    glColor3ub(82, 186, 131); // gray color
    glBegin(GL_QUADS);
    glVertex2i(970 + 40, 660 - 160);
    glVertex2i(970 + 40, 670 - 160);
    glVertex2i(990 + 40, 670 - 160);
    glVertex2i(990 + 40, 660 - 160);

    glEnd();

    // kureghor

    glColor3ub(232, 203, 130); // gray color
    glBegin(GL_QUADS);
    glVertex2i(470, 495);
    glVertex2i(470, 600);
    glVertex2i(620, 600);
    glVertex2i(620, 495);

    glEnd();

    glColor3ub(255, 150, 219);
    glBegin(GL_POLYGON);
    glVertex2i(450, 580);
    glVertex2i(460, 630);
    glVertex2i(630, 630);
    glVertex2i(640, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 10, 580);
    glVertex2i(465 + 10, 630);
    glVertex2i(469 + 10, 630);
    glVertex2i(459 + 10, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 20, 580);
    glVertex2i(465 + 20, 630);
    glVertex2i(469 + 20, 630);
    glVertex2i(459 + 20, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 30, 580);
    glVertex2i(465 + 30, 630);
    glVertex2i(469 + 30, 630);
    glVertex2i(459 + 30, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 40, 580);
    glVertex2i(465 + 40, 630);
    glVertex2i(469 + 40, 630);
    glVertex2i(459 + 40, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 50, 580);
    glVertex2i(465 + 50, 630);
    glVertex2i(469 + 50, 630);
    glVertex2i(459 + 50, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 60, 580);
    glVertex2i(465 + 60, 630);
    glVertex2i(469 + 60, 630);
    glVertex2i(459 + 60, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 70, 580);
    glVertex2i(465 + 70, 630);
    glVertex2i(469 + 70, 630);
    glVertex2i(459 + 70, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 80, 580);
    glVertex2i(465 + 80, 630);
    glVertex2i(469 + 80, 630);
    glVertex2i(459 + 80, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 90, 580);
    glVertex2i(465 + 90, 630);
    glVertex2i(469 + 90, 630);
    glVertex2i(459 + 90, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 100, 580);
    glVertex2i(465 + 100, 630);
    glVertex2i(469 + 100, 630);
    glVertex2i(459 + 100, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 110, 580);
    glVertex2i(465 + 110, 630);
    glVertex2i(469 + 110, 630);
    glVertex2i(459 + 110, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 120, 580);
    glVertex2i(465 + 120, 630);
    glVertex2i(469 + 120, 630);
    glVertex2i(459 + 120, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 130, 580);
    glVertex2i(465 + 130, 630);
    glVertex2i(469 + 130, 630);
    glVertex2i(459 + 130, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 140, 580);
    glVertex2i(465 + 140, 630);
    glVertex2i(469 + 140, 630);
    glVertex2i(459 + 140, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 150, 580);
    glVertex2i(465 + 150, 630);
    glVertex2i(469 + 150, 630);
    glVertex2i(459 + 150, 580);

    glEnd();

    glColor3ub(158, 83, 219); // gray color
    glBegin(GL_QUADS);
    glVertex2i(455 + 160, 580);
    glVertex2i(465 + 160, 630);
    glVertex2i(469 + 160, 630);
    glVertex2i(459 + 160, 580);

    glEnd();

    glColor3ub(119, 210, 242); // gray color
    glBegin(GL_QUADS);
    glVertex2i(480, 521);
    glVertex2i(480, 570);
    glVertex2i(515, 570);
    glVertex2i(515, 521);

    glEnd();

    glColor3ub(119, 210, 242); // gray color
    glBegin(GL_QUADS);
    glVertex2i(480 + 90, 521);
    glVertex2i(480 + 90, 570);
    glVertex2i(515 + 90, 570);
    glVertex2i(515 + 90, 521);

    glEnd();

    glColor3ub(119, 210, 242); // gray color
    glBegin(GL_QUADS);
    glVertex2i(480 + 45, 500);
    glVertex2i(480 + 45, 570);
    glVertex2i(515 + 45, 570);
    glVertex2i(515 + 45, 500);

    glEnd();

    glColor3ub(155, 157, 158); // gray color
    glBegin(GL_QUADS);
    glVertex2i(480 + 45, 485);
    glVertex2i(480 + 45, 498);
    glVertex2i(515 + 45, 498);
    glVertex2i(515 + 45, 485);

    glEnd();


    //from here tree

 // Draw trunk (smaller)
    glColor3f(0.55, 0.27, 0.07); // Brown
    glBegin(GL_POLYGON);
    glVertex2i(273 - 180, 50);
    glVertex2i(277 - 180, 50);
    glVertex2i(277 - 180, 90);
    glVertex2i(273 - 180, 90);
    glEnd();

    // Draw tree layers (smaller triangles)
    glColor3f(0.0, 0.6, 0.0); // Dark green
    glBegin(GL_TRIANGLES);
    glVertex2i(257 - 180, 90);
    glVertex2i(293 - 180, 90);
    glVertex2i(275 - 180, 140);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(260 - 180, 120);
    glVertex2i(290 - 180, 120);
    glVertex2i(275 - 180, 165);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(262 - 180, 145);
    glVertex2i(288 - 180, 145);
    glVertex2i(275 - 180, 185);
    glEnd();



    // Draw root/base
    glColor3f(0.36, 0.25, 0.20); // Dark brown root
    glBegin(GL_POLYGON);
    glVertex2i(270 - 180, 50);
    glVertex2i(280 - 180, 50);
    glVertex2i(285 - 180, 45);
    glVertex2i(265 - 180, 45);
    glEnd();

    // Draw trunk (smaller)
    glColor3f(0.55, 0.27, 0.07); // Brown
    glBegin(GL_POLYGON);
    glVertex2i(273, 50);
    glVertex2i(277, 50);
    glVertex2i(277, 90);
    glVertex2i(273, 90);
    glEnd();


    // Draw tree layers (smaller triangles)
    glColor3f(0.0, 0.6, 0.0); // Dark green
    glBegin(GL_TRIANGLES);
    glVertex2i(257, 90);
    glVertex2i(293, 90);
    glVertex2i(275, 140);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(260, 120);
    glVertex2i(290, 120);
    glVertex2i(275, 165);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(262, 145);
    glVertex2i(288, 145);
    glVertex2i(275, 185);
    glEnd();



    // Draw root/base
    glColor3f(0.36, 0.25, 0.20); // Dark brown root
    glBegin(GL_POLYGON);
    glVertex2i(270, 50);
    glVertex2i(280, 50);
    glVertex2i(285, 45);
    glVertex2i(265, 45);
    glEnd();


    // Draw trunk (smaller)
    glColor3f(0.55, 0.27, 0.07); // Brown
    glBegin(GL_POLYGON);
    glVertex2i(273 + 250, 50);
    glVertex2i(277 + 250, 50);
    glVertex2i(277 + 250, 90);
    glVertex2i(273 + 250, 90);
    glEnd();

    // Draw tree layers (smaller triangles)
    glColor3f(0.0, 0.6, 0.0); // Dark green
    glBegin(GL_TRIANGLES);
    glVertex2i(257 + 250, 90);
    glVertex2i(293 + 250, 90);
    glVertex2i(275 + 250, 140);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(260 + 250, 120);
    glVertex2i(290 + 250, 120);
    glVertex2i(275 + 250, 165);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(262 + 250, 145);
    glVertex2i(288 + 250, 145);
    glVertex2i(275 + 250, 185);
    glEnd();



    // Draw root/base
    glColor3f(0.36, 0.25, 0.20); // Dark brown root
    glBegin(GL_POLYGON);
    glVertex2i(270 + 250, 50);
    glVertex2i(280 + 250, 50);
    glVertex2i(285 + 250, 45);
    glVertex2i(265 + 250, 45);
    glEnd();


    // Draw trunk (smaller)
    glColor3f(0.55, 0.27, 0.07); // Brown
    glBegin(GL_POLYGON);
    glVertex2i(273 + 550, 50);
    glVertex2i(277 + 550, 50);
    glVertex2i(277 + 550, 90);
    glVertex2i(273 + 550, 90);
    glEnd();

    // Draw tree layers (smaller triangles)
    glColor3f(0.0, 0.6, 0.0); // Dark green
    glBegin(GL_TRIANGLES);
    glVertex2i(257 + 550, 90);
    glVertex2i(293 + 550, 90);
    glVertex2i(275 + 550, 140);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(260 + 550, 120);
    glVertex2i(290 + 550, 120);
    glVertex2i(275 + 550, 165);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(262 + 550, 145);
    glVertex2i(288 + 550, 145);
    glVertex2i(275 + 550, 185);
    glEnd();

    // Draw root/base
    glColor3f(0.36, 0.25, 0.20); // Dark brown root
    glBegin(GL_POLYGON);
    glVertex2i(270 + 550, 50);
    glVertex2i(280 + 550, 50);
    glVertex2i(285 + 550, 45);
    glVertex2i(265 + 550, 45);
    glEnd();


    // Draw trunk (smaller)
    glColor3f(0.55, 0.27, 0.07); // Brown
    glBegin(GL_POLYGON);
    glVertex2i(273 + 600, 50 + 400);
    glVertex2i(277 + 600, 50 + 400);
    glVertex2i(277 + 600, 90 + 400);
    glVertex2i(273 + 600, 90 + 400);
    glEnd();

    // Draw tree layers (smaller triangles)
    glColor3f(0.0, 0.6, 0.0); // Dark green
    glBegin(GL_TRIANGLES);
    glVertex2i(257 + 600, 90 + 400);
    glVertex2i(293 + 600, 90 + 400);
    glVertex2i(275 + 600, 140 + 400);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(260 + 600, 120 + 400);
    glVertex2i(290 + 600, 120 + 400);
    glVertex2i(275 + 600, 165 + 400);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(262 + 600, 145 + 400);
    glVertex2i(288 + 600, 145 + 400);
    glVertex2i(275 + 600, 185 + 400);
    glEnd();

    // Draw root/base
    glColor3f(0.36, 0.25, 0.20); // Dark brown root
    glBegin(GL_POLYGON);
    glVertex2i(270 + 600, 50 + 400);
    glVertex2i(280 + 600, 50 + 400);
    glVertex2i(285 + 600, 45 + 400);
    glVertex2i(265 + 600, 45 + 400);
    glEnd();

    // Draw trunk (smaller)
    glColor3f(0.55, 0.27, 0.07); // Brown
    glBegin(GL_POLYGON);
    glVertex2i(273 - 200, 50 + 400);
    glVertex2i(277 - 200, 50 + 400);
    glVertex2i(277 - 200, 90 + 400);
    glVertex2i(273 - 200, 90 + 400);
    glEnd();

    // Draw tree layers (smaller triangles)
    glColor3f(0.0, 0.6, 0.0); // Dark green
    glBegin(GL_TRIANGLES);
    glVertex2i(257 - 200, 90 + 400);
    glVertex2i(293 - 200, 90 + 400);
    glVertex2i(275 - 200, 140 + 400);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(260 - 200, 120 + 400);
    glVertex2i(290 - 200, 120 + 400);
    glVertex2i(275 - 200, 165 + 400);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(262 - 200, 145 + 400);
    glVertex2i(288 - 200, 145 + 400);
    glVertex2i(275 - 200, 185 + 400);
    glEnd();

    // Draw root/base
    glColor3f(0.36, 0.25, 0.20); // Dark brown root
    glBegin(GL_POLYGON);
    glVertex2i(270 - 200, 50 + 400);
    glVertex2i(280 - 200, 50 + 400);
    glVertex2i(285 - 200, 45 + 400);
    glVertex2i(265 - 200, 45 + 400);
    glEnd();

    // Draw trunk (smaller)
    glColor3f(0.55, 0.27, 0.07); // Brown
    glBegin(GL_POLYGON);
    glVertex2i(273 + 150, 50 + 450);
    glVertex2i(277 + 150, 50 + 450);
    glVertex2i(277 + 150, 90 + 450);
    glVertex2i(273 + 150, 90 + 450);
    glEnd();

    // Draw tree layers (smaller triangles)
    glColor3f(0.0, 0.6, 0.0); // Dark green
    glBegin(GL_TRIANGLES);
    glVertex2i(257 + 150, 90 + 450);
    glVertex2i(293 + 150, 90 + 450);
    glVertex2i(275 + 150, 140 + 450);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(260 + 150, 120 + 450);
    glVertex2i(290 + 150, 120 + 450);
    glVertex2i(275 + 150, 165 + 450);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(262 + 150, 145 + 450);
    glVertex2i(288 + 150, 145 + 450);
    glVertex2i(275 + 150, 185 + 450);
    glEnd();

    // Draw root/base
    glColor3f(0.36, 0.25, 0.20); // Dark brown root
    glBegin(GL_POLYGON);
    glVertex2i(270 + 150, 50 + 450);
    glVertex2i(280 + 150, 50 + 450);
    glVertex2i(285 + 150, 45 + 450);
    glVertex2i(265 + 150, 45 + 450);
    glEnd();

    // Draw trunk (smaller)
    glColor3f(0.55, 0.27, 0.07); // Brown
    glBegin(GL_POLYGON);
    glVertex2i(273 - 200, 50 + 400);
    glVertex2i(277 - 200, 50 + 400);
    glVertex2i(277 - 200, 90 + 400);
    glVertex2i(273 - 200, 90 + 400);
    glEnd();

    // Draw tree layers (smaller triangles)
    glColor3f(0.0, 0.6, 0.0); // Dark green
    glBegin(GL_TRIANGLES);
    glVertex2i(257 - 200, 90 + 400);
    glVertex2i(293 - 200, 90 + 400);
    glVertex2i(275 - 200, 140 + 400);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(260 - 200, 120 + 400);
    glVertex2i(290 - 200, 120 + 400);
    glVertex2i(275 - 200, 165 + 400);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2i(262 - 200, 145 + 400);
    glVertex2i(288 - 200, 145 + 400);
    glVertex2i(275 - 200, 185 + 400);
    glEnd();

    // Draw root/base
    glColor3f(0.36, 0.25, 0.20); // Dark brown root
    glBegin(GL_POLYGON);
    glVertex2i(270 - 200, 50 + 400);
    glVertex2i(280 - 200, 50 + 400);
    glVertex2i(285 - 200, 45 + 400);
    glVertex2i(265 - 200, 45 + 400);
    glEnd();


    //tree ends here

// upper lean lamp
    drawStreetLamp(180, 430);
    drawStreetLamp(800, 430);




    // drawTrafficLight(1100, 200, 2); // green light ON


    //     //    // Moving cars with transitions
    drawCar(car1X, 400, 1.0, 1.0, 0.5, 0.0); // Orange car
    drawCar(car2X, 390, 1.0, 0.6, 0.0, 0.8); // Purple car

    // drawCar(car3X, 270, 1.0, 0.0, 0.0, 1.0); // Blue car

    drawCar(car4X, 370, 1.0, 1.0, 0.0, 0.0); // Red car

    drawCar(car7X, 350, 1.0, 0.5, 0.5, 0.5); // Gray lower lane

    drawCar(car5X, 240, 1.0, 0.0, 1.0, 0.0); // Green car



    // traffic light



    drawTrafficLight(400, 200, trafficLightState);  // (x=600,y=200) adjust position

    // lower lean lamp
    drawStreetLamp(150, 100);
    drawStreetLamp(870, 90);



    // seating area

    drawBench(350, 100); //this side
    drawBench(900, 100);

    // sound();

    glFlush(); // Render now
}

void display4() {
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);   // Set background color to white and opaque
    glClear(GL_COLOR_BUFFER_BIT);  // Clear the color buffer (background)

    //Sky
    glColor3ub(180, 240, 240);
    glBegin(GL_QUADS);
    glVertex2f(0, 632.008960724396);
    glVertex2f(1200, 632.008960724396);
    glVertex2f(1200, 312.496429909391);
    glVertex2f(0, 312.496429909391);
    glEnd();

    // Cloud in the sky
    for (int i = 0; i < 3; ++i) {
        drawCloud(cloudX2[i], cloudY2[i]);
    }

    //soil
    glColor3ub(234, 182, 79);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(0, 230);
    glVertex2f(1200, 230);
    glVertex2f(1200, 0);
    glEnd();

    //pink building
    glColor3ub(255, 192, 203);
    glBegin(GL_QUADS);
    glVertex2f(0, 325);
    glVertex2f(0, 650);
    glVertex2f(65, 650);
    glVertex2f(65, 325);
    glEnd();
    //windows
    glColor3ub(255, 255, 255);
    glBegin(GL_QUADS);
    glVertex2f(10, 330);
    glVertex2f(10, 360);
    glVertex2f(50, 360);
    glVertex2f(50, 330);
    glVertex2f(10, 390);
    glVertex2f(10, 420);
    glVertex2f(50, 420);
    glVertex2f(50, 390);
    glVertex2f(10, 450);
    glVertex2f(10, 480);
    glVertex2f(50, 480);
    glVertex2f(50, 450);
    glVertex2f(10, 510);
    glVertex2f(10, 540);
    glVertex2f(50, 540);
    glVertex2f(50, 510);
    glVertex2f(10, 570);
    glVertex2f(10, 600);
    glVertex2f(50, 600);
    glVertex2f(50, 570);
    glEnd();

    //yellow building
    glColor3ub(255, 255, 0);
    glBegin(GL_QUADS);
    glVertex2f(65, 325);
    glVertex2f(65, 480);
    glVertex2f(215, 480);
    glVertex2f(215, 325);
    glEnd();
    //window
    glColor3ub(0, 0, 255);
    glBegin(GL_QUADS);
    glVertex2f(80, 420);
    glVertex2f(80, 450);
    glVertex2f(200, 450);
    glVertex2f(200, 420);
    glVertex2f(80, 380);
    glVertex2f(80, 350);
    glVertex2f(200, 350);
    glVertex2f(200, 380);
    glEnd();

    //orange building
    glColor3ub(255, 165, 0);
    glBegin(GL_QUADS);
    glVertex2f(925, 325);
    glVertex2f(925, 550);
    glVertex2f(1050, 550);
    glVertex2f(1050, 325);
    glEnd();

    //unknown color building
    glColor3ub(199, 70, 70);
    glBegin(GL_QUADS);
    glVertex2f(925, 325);
    glVertex2f(925, 550);
    glVertex2f(1050, 550);
    glVertex2f(1050, 325);
    glEnd();
    //windows
    glColor3ub(0, 0, 255);
    glBegin(GL_QUADS);
    glVertex2f(950, 330);
    glVertex2f(950, 360);
    glVertex2f(1030, 360);
    glVertex2f(1030, 330);
    glVertex2f(950, 400);
    glVertex2f(950, 430);
    glVertex2f(1030, 430);
    glVertex2f(1030, 400);
    glVertex2f(950, 470);
    glVertex2f(950, 500);
    glVertex2f(1030, 500);
    glVertex2f(1030, 470);
    glEnd();

    //watch tower
    glColor3ub(245, 211, 132);
    glBegin(GL_QUADS);
    glVertex2f(550, 325);
    glVertex2f(550, 550);
    glVertex2f(650, 550);
    glVertex2f(650, 325);
    glEnd();
    glColor3ub(71, 22, 2);
    glBegin(GL_TRIANGLES);
    glVertex2f(550, 550);
    glVertex2f(600, 630);
    glVertex2f(650, 550);
    glEnd();
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(540, 550);
    glVertex2f(540, 560);
    glVertex2f(660, 560);
    glVertex2f(660, 550);
    glEnd();

    GLfloat x2 = 600;
    GLfloat y2 = 510;
    GLfloat radius2 = 30;
    int triangleAmount2 = 200;
    GLfloat twicePi2 = 2 * PI;

    glColor3ub(0, 0, 0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x2, y2);
    for (int i = 0; i <= triangleAmount2; i++) {
        glVertex2f(
            x2 + (radius2 * cos(i * twicePi2 / triangleAmount2)),
            y2 + (radius2 * sin(i * twicePi2 / triangleAmount2))
        );
    }
    glEnd();
    GLfloat x3 = 600;
    GLfloat y3 = 510;
    GLfloat radius3 = 25;
    int triangleAmount3 = 200;
    GLfloat twicePi3 = 2 * PI;

    glColor3ub(255, 255, 255);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x3, y3);
    for (int i = 0; i <= triangleAmount3; i++) {
        glVertex2f(
            x3 + (radius3 * cos(i * twicePi3 / triangleAmount3)),
            y3 + (radius3 * sin(i * twicePi3 / triangleAmount3))
        );
    }
    glEnd();

    drawClockHands();

    //left building
    glColor3ub(61, 57, 4);
    glBegin(GL_QUADS);
    glVertex2f(330, 325);
    glVertex2f(330, 420);
    glVertex2f(480, 420);
    glVertex2f(480, 325);
    glEnd();
    glColor3ub(36, 34, 10);
    glBegin(GL_POLYGON);
    glVertex2f(330, 420);
    glVertex2f(330, 450);
    glVertex2f(405, 480);
    glVertex2f(480, 450);
    glVertex2f(480, 420);
    glEnd();
    glColor3ub(54, 50, 3);
    glBegin(GL_QUADS);
    glVertex2f(320, 420);
    glVertex2f(320, 430);
    glVertex2f(490, 430);
    glVertex2f(490, 420);
    glEnd();
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(380, 325);
    glVertex2f(380, 390);
    glVertex2f(430, 390);
    glVertex2f(430, 325);
    glEnd();

    //right building
    GLfloat x1 = 850;
    GLfloat y1 = 420;
    GLfloat radius1 = 100;
    int triangleAmount1 = 200;
    GLfloat twicePi1 = 2 * PI;

    glColor3ub(214, 227, 150);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x1, y1);
    for (int i = 0; i <= triangleAmount1; i++) {
        glVertex2f(
            x1 + (radius1 * cos(i * twicePi1 / triangleAmount1)),
            y1 + (radius1 * sin(i * twicePi1 / triangleAmount1))
        );
    }
    glEnd();

    glColor3ub(162, 189, 119);
    glBegin(GL_QUADS);
    glVertex2f(750, 325);
    glVertex2f(750, 420);
    glVertex2f(950, 420);
    glVertex2f(950, 325);
    glEnd();
    glColor3ub(255, 255, 255);
    glBegin(GL_QUADS);
    glVertex2f(740, 420);
    glVertex2f(740, 430);
    glVertex2f(960, 430);
    glVertex2f(960, 420);
    glEnd();

    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(825, 325);
    glVertex2f(825, 390);
    glVertex2f(880, 390);
    glVertex2f(880, 325);
    glEnd();
    glColor3ub(255, 255, 255);
    glBegin(GL_QUADS);
    glVertex2f(830, 320);
    glVertex2f(830, 385);
    glVertex2f(875, 385);
    glVertex2f(875, 320);
    glEnd();
    //station ceiling
    glColor3f(0.50f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(0, 800);
    glVertex2f(1200, 800);
    glVertex2f(1200, 658.589162927607);
    glVertex2f(0, 658.589162927607);
    glEnd();

    glColor3f(0.24f, 0.0f, 0.03f);
    glBegin(GL_QUADS);
    glVertex2f(0, 658.589162927607);
    glVertex2f(1200, 658.589162927607);
    glVertex2f(1200, 632.008960724396);
    glVertex2f(0, 632.008960724396);
    glEnd();

    //tree
    GLfloat x = 90;
    GLfloat y = 310;
    GLfloat radius = 40;
    int triangleAmount = 100;
    GLfloat twicePi = 2 * PI;

    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            x + (radius * cos(i * twicePi / triangleAmount)),
            y + (radius * sin(i * twicePi / triangleAmount))
        );
    }
    glEnd();

    glPushMatrix();
    glTranslatef(145, 310, 0);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius * cos(i * twicePi / triangleAmount),
            radius * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(120, 350, 0);
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius * cos(i * twicePi / triangleAmount),
            radius * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();

    glPopMatrix();

    glPushMatrix();
    glTranslatef(240, 310, 0);
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius * cos(i * twicePi / triangleAmount),
            radius * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(260, 330, 0);
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius * cos(i * twicePi / triangleAmount),
            radius * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(290, 310, 0);
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius * cos(i * twicePi / triangleAmount),
            radius * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(650, 310, 0);
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius * cos(i * twicePi / triangleAmount),
            radius * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(680, 340, 0);
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius * cos(i * twicePi / triangleAmount),
            radius * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(710, 310, 0);
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius * cos(i * twicePi / triangleAmount),
            radius * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1090, 400, 0);
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius * cos(i * twicePi / triangleAmount),
            radius * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1120, 425, 0);
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius * cos(i * twicePi / triangleAmount),
            radius * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1150, 400, 0);
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius * cos(i * twicePi / triangleAmount),
            radius * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();

    glColor3ub(150, 111, 51);
    glBegin(GL_QUADS);
    glVertex2f(1120, 325);
    glVertex2f(1120, 355);
    glVertex2f(1140, 355);
    glVertex2f(1140, 325);
    glEnd();

    //Billboard
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(1075, 355);
    glVertex2f(1075, 415);
    glVertex2f(1185, 415);
    glVertex2f(1185, 355);
    glEnd();
    glColor3ub(255, 255, 255);
    glBegin(GL_QUADS);
    glVertex2f(1080, 360);
    glVertex2f(1080, 410);
    glVertex2f(1180, 410);
    glVertex2f(1180, 360);
    glEnd();
    glColor3ub(112, 107, 107);
    glBegin(GL_QUADS);
    glVertex2f(1100, 325);
    glVertex2f(1100, 355);
    glVertex2f(1110, 355);
    glVertex2f(1110, 325);
    glEnd();
    glColor3ub(112, 107, 107);
    glBegin(GL_QUADS);
    glVertex2f(1150, 325);
    glVertex2f(1150, 355);
    glVertex2f(1160, 355);
    glVertex2f(1160, 325);
    glEnd();
    glColor3f(1.0, 0.0, 0.0);
    if (!trainLeft)
    {
        renderBitmapString(1100, 378, 0.0, GLUT_BITMAP_TIMES_ROMAN_24, "Press t");
    }
    else
    {
        renderBitmapString(1095, 378, 0.0, GLUT_BITMAP_TIMES_ROMAN_24, "Train lefts");
    }

    //wall
    glColor3ub(152, 51, 8);
    glBegin(GL_QUADS);
    glVertex2f(0, 325);
    glVertex2f(1200, 325);
    glVertex2f(1200, 240);
    glVertex2f(0, 240);
    glEnd();
    glColor3ub(0, 0, 0);
    glBegin(GL_LINES);
    glVertex2f(0, 260);
    glVertex2f(1200, 260);
    glVertex2f(0, 280);
    glVertex2f(1200, 280);
    glVertex2f(0, 300);
    glVertex2f(1200, 300);
    glEnd();

    //back pillar left
    glColor3f(0.50f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(248.780719797452, 632.008960724396);
    glVertex2f(279.697321471336, 632.008960724396);
    glVertex2f(279.697321471336, 240);
    glVertex2f(248.780719797452, 240);
    glEnd();

    glColor3ub(130, 128, 126);
    glBegin(GL_QUADS);
    glVertex2f(240, 255);
    glVertex2f(290, 255);
    glVertex2f(290, 240);
    glVertex2f(240, 240);
    glEnd();

    //back pillar right
    glColor3f(0.50f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(875.700698184543, 632.008960724396);
    glVertex2f(910.052477822192, 632.008960724396);
    glVertex2f(910.052477822192, 240);
    glVertex2f(875.700698184543, 240);
    glEnd();

    glColor3ub(130, 128, 126);
    glBegin(GL_QUADS);
    glVertex2f(863, 255);
    glVertex2f(920, 255);
    glVertex2f(920, 240);
    glVertex2f(863, 240);
    glEnd();

    //railtracks
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(0, 230);
    glVertex2f(0, 240);
    glVertex2f(1200, 240);
    glVertex2f(1200, 230);
    glVertex2f(0, 180);
    glVertex2f(0, 190);
    glVertex2f(1200, 190);
    glVertex2f(1200, 180);
    glEnd();
    glColor3ub(97, 96, 94);
    glBegin(GL_QUADS);
    glVertex2f(0, 190);
    glVertex2f(0, 230);
    glVertex2f(1200, 230);
    glVertex2f(1200, 190);
    glEnd();
    glColor3ub(0, 0, 0);
    glLineWidth(10);
    glBegin(GL_LINES);
    glVertex2f(55, 190);
    glVertex2f(50, 230);
    glVertex2f(105, 190);
    glVertex2f(100, 230);
    glVertex2f(155, 190);
    glVertex2f(150, 230);
    glVertex2f(205, 190);
    glVertex2f(200, 230);
    glVertex2f(255, 190);
    glVertex2f(250, 230);
    glVertex2f(305, 190);
    glVertex2f(300, 230);
    glVertex2f(355, 190);
    glVertex2f(350, 230);
    glVertex2f(405, 190);
    glVertex2f(400, 230);
    glVertex2f(455, 190);
    glVertex2f(450, 230);
    glVertex2f(505, 190);
    glVertex2f(500, 230);
    glVertex2f(555, 190);
    glVertex2f(550, 230);
    glVertex2f(605, 190);
    glVertex2f(600, 230);
    glVertex2f(655, 190);
    glVertex2f(650, 230);
    glVertex2f(705, 190);
    glVertex2f(700, 230);
    glVertex2f(755, 190);
    glVertex2f(750, 230);
    glVertex2f(805, 190);
    glVertex2f(800, 230);
    glVertex2f(855, 190);
    glVertex2f(850, 230);
    glVertex2f(905, 190);
    glVertex2f(900, 230);
    glVertex2f(955, 190);
    glVertex2f(950, 230);
    glVertex2f(1005, 190);
    glVertex2f(1000, 230);
    glVertex2f(1055, 190);
    glVertex2f(1050, 230);
    glVertex2f(1105, 190);
    glVertex2f(1100, 230);
    glVertex2f(1155, 190);
    glVertex2f(1150, 230);
    glEnd();
    glLineWidth(1);

    //train
    glPushMatrix();
    glTranslatef(train, 0, 0);
    glColor3ub(255, 255, 255);
    glBegin(GL_QUADS);
    glVertex2f(50, 320);
    glVertex2f(60, 350);
    glVertex2f(1150, 350);
    glVertex2f(1180, 320);
    glEnd();
    glColor3ub(0, 0, 255);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(55, 335);
    glVertex2f(1166, 335);
    glEnd();
    glLineWidth(3);
    glColor3ub(61, 166, 61);
    glBegin(GL_QUADS);
    glVertex2f(50, 250);
    glVertex2f(50, 320);
    glVertex2f(1180, 320);
    glVertex2f(1190, 250);
    glEnd();
    glColor3ub(230, 35, 21);
    glBegin(GL_QUADS);
    glVertex2f(60, 220);
    glVertex2f(50, 250);
    glVertex2f(1190, 250);
    glVertex2f(1200, 220);
    glEnd();
    glColor3ub(41, 40, 40);
    glBegin(GL_QUADS);
    glVertex2f(50, 210);
    glVertex2f(50, 220);
    glVertex2f(1200, 220);
    glVertex2f(1200, 210);
    glEnd();

    //train window
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(1045, 265);
    glVertex2f(1045, 305);
    glVertex2f(1155, 305);
    glVertex2f(1155, 265);
    glVertex2f(95, 265);
    glVertex2f(95, 305);
    glVertex2f(255, 305);
    glVertex2f(255, 265);
    glVertex2f(395, 265);
    glVertex2f(395, 305);
    glVertex2f(555, 305);
    glVertex2f(555, 265);
    glVertex2f(695, 265);
    glVertex2f(695, 305);
    glVertex2f(855, 305);
    glVertex2f(855, 265);
    glEnd();

    glColor3ub(0, 0, 255);
    glBegin(GL_QUADS);
    glVertex2f(1050, 270);
    glVertex2f(1050, 300);
    glVertex2f(1150, 300);
    glVertex2f(1150, 270);
    glEnd();
    glColor3ub(255, 255, 255);
    glBegin(GL_QUADS);
    glVertex2f(100, 270);
    glVertex2f(100, 300);
    glVertex2f(250, 300);
    glVertex2f(250, 270);
    glVertex2f(400, 270);
    glVertex2f(400, 300);
    glVertex2f(550, 300);
    glVertex2f(550, 270);
    glVertex2f(700, 270);
    glVertex2f(700, 300);
    glVertex2f(850, 300);
    glVertex2f(850, 270);
    glEnd();

    //train door
    glPushMatrix();
    if (doorOpen == true)
    {
        glColor3ub(0, 0, 0);
        glBegin(GL_QUADS);
        glVertex2f(925, 220);
        glVertex2f(925, 320);
        glVertex2f(980, 320);
        glVertex2f(980, 220);
        glEnd();
        glBegin(GL_QUADS);
        glVertex2f(930, 225);
        glVertex2f(930, 315);
        glVertex2f(975, 315);
        glVertex2f(975, 225);
        glEnd();
        glBegin(GL_QUADS);
        glVertex2f(945, 280);
        glVertex2f(945, 300);
        glVertex2f(965, 300);
        glVertex2f(965, 280);
        glEnd();
    }
    else
    {
        glColor3ub(0, 0, 0);
        glBegin(GL_QUADS);
        glVertex2f(925, 220);
        glVertex2f(925, 320);
        glVertex2f(980, 320);
        glVertex2f(980, 220);
        glEnd();
        glColor3ub(61, 166, 61);
        glBegin(GL_QUADS);
        glVertex2f(930, 225);
        glVertex2f(930, 315);
        glVertex2f(975, 315);
        glVertex2f(975, 225);
        glEnd();
        glColor3ub(255, 255, 255);
        glBegin(GL_QUADS);
        glVertex2f(945, 280);
        glVertex2f(945, 300);
        glVertex2f(965, 300);
        glVertex2f(965, 280);
        glEnd();
    }
    glPopMatrix();

    //train wheels
    GLfloat x4 = 100;
    GLfloat y4 = 200;
    GLfloat radius4 = 12;
    int triangleAmount4 = 200;
    GLfloat twicePi4 = 2 * PI;

    glColor3ub(0, 0, 0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x4, y4);
    for (int i = 0; i <= triangleAmount4; i++) {
        glVertex2f(
            x4 + (radius4 * cos(i * twicePi4 / triangleAmount4)),
            y4 + (radius4 * sin(i * twicePi4 / triangleAmount4))
        );
    }
    glEnd();

    glPushMatrix();
    glTranslatef(150, 200, 0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius4 * cos(i * twicePi / triangleAmount),
            radius4 * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(200, 200, 0);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius4 * cos(i * twicePi / triangleAmount),
            radius4 * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(400, 200, 0);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius4 * cos(i * twicePi / triangleAmount),
            radius4 * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(450, 200, 0);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius4 * cos(i * twicePi / triangleAmount),
            radius4 * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(500, 200, 0);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius4 * cos(i * twicePi / triangleAmount),
            radius4 * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(700, 200, 0);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius4 * cos(i * twicePi / triangleAmount),
            radius4 * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(750, 200, 0);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius4 * cos(i * twicePi / triangleAmount),
            radius4 * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(800, 200, 0);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius4 * cos(i * twicePi / triangleAmount),
            radius4 * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(1000, 200, 0);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius4 * cos(i * twicePi / triangleAmount),
            radius4 * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(1050, 200, 0);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius4 * cos(i * twicePi / triangleAmount),
            radius4 * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(1100, 200, 0);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(
            radius4 * cos(i * twicePi / triangleAmount),
            radius4 * sin(i * twicePi / triangleAmount)
        );
    }
    glEnd();
    glPopMatrix();

    glColor3ub(0, 0, 0);
    glLineWidth(5);
    glBegin(GL_LINES);
    glVertex2f(100, 200);
    glVertex2f(200, 200);
    glVertex2f(400, 200);
    glVertex2f(500, 200);
    glVertex2f(700, 200);
    glVertex2f(800, 200);
    glVertex2f(1000, 200);
    glVertex2f(1100, 200);
    glEnd();
    glLineWidth(1);
    glPopMatrix();

    //dustbin1
    glColor3ub(255, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(70, 120);
    glVertex2f(80, 160);
    glVertex2f(150, 160);
    glVertex2f(160, 120);
    glVertex2f(80, 60);
    glVertex2f(80, 120);
    glVertex2f(148, 120);
    glVertex2f(148, 60);
    glEnd();
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(78, 125);
    glVertex2f(85, 155);
    glVertex2f(145, 155);
    glVertex2f(155, 125);
    glEnd();
    glColor3f(0.0, 0.0, 0.0);
    renderBitmapString(85, 98, 0.0, GLUT_BITMAP_9_BY_15, "Dustbin");

    //dustbin2
    glColor3ub(255, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(70 + 900, 120);
    glVertex2f(80 + 900, 160);
    glVertex2f(150 + 900, 160);
    glVertex2f(160 + 900, 120);
    glVertex2f(80 + 900, 60);
    glVertex2f(80 + 900, 120);
    glVertex2f(148 + 900, 120);
    glVertex2f(148 + 900, 60);
    glEnd();
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(78 + 900, 125);
    glVertex2f(85 + 900, 155);
    glVertex2f(145 + 900, 155);
    glVertex2f(155 + 900, 125);
    glEnd();
    glColor3f(0.0, 0.0, 0.0);
    renderBitmapString(85 + 900, 98, 0.0, GLUT_BITMAP_9_BY_15, "Dustbin");

    //front pillar left
    glColor3f(0.50f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(154.580831435958, 658.589162927607);
    glVertex2f(194.738779466744, 658.589162927607);
    glVertex2f(194.738779466744, 73.621719945828);
    glVertex2f(154.580831435958, 73.621719945828);
    glEnd();

    glColor3ub(130, 128, 126);
    glBegin(GL_QUADS);
    glVertex2f(146.549241829801, 73.621719945828);
    glVertex2f(205.447565608287, 73.621719945828);
    glVertex2f(205.447565608287, 41.495361521199);
    glVertex2f(146.549241829801, 41.495361521199);
    glEnd();

    //front pillar right
    glColor3f(0.50f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(961.755586854752, 658.589162927607);
    glVertex2f(1001.913534885538, 658.589162927607);
    glVertex2f(1001.913534885538, 73.621719945828);
    glVertex2f(961.755586854752, 73.621719945828);
    glEnd();

    glColor3ub(130, 128, 126);
    glBegin(GL_QUADS);
    glVertex2f(952.385398980902, 73.621719945828);
    glVertex2f(1011.283722759388, 73.621719945828);
    glVertex2f(1011.283722759388, 41.495361521199);
    glVertex2f(952.385398980902, 41.495361521199);
    glEnd();

    //signboard
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(415, 785);
    glVertex2f(785, 785);
    glVertex2f(785, 675);
    glVertex2f(415, 675);
    glEnd();
    glColor3ub(61, 166, 61);
    glBegin(GL_QUADS);
    glVertex2f(425, 775);
    glVertex2f(775, 775);
    glVertex2f(775, 685);
    glVertex2f(425, 685);
    glEnd();
    glColor3f(0.0, 0.0, 0.0);
    renderBitmapString(530, 720, 0.0, GLUT_BITMAP_TIMES_ROMAN_24, "Railway Station");

    //person1
    glPushMatrix();
    glTranslatef(0, person1, 0);
    if (person1Visible == true)
    {
        glColor3ub(0, 255, 255);
        glBegin(GL_QUADS);
        glVertex2f(300, 120);
        glVertex2f(300, 200);
        glVertex2f(350, 200);
        glVertex2f(350, 120);
        glEnd();
        glColor3ub(0, 0, 0);
        glBegin(GL_QUADS);
        glVertex2f(310, 70);
        glVertex2f(310, 120);
        glVertex2f(320, 120);
        glVertex2f(320, 70);
        glVertex2f(330, 70);
        glVertex2f(330, 120);
        glVertex2f(340, 120);
        glVertex2f(340, 70);
        glEnd();

        glPushMatrix();
        glTranslatef(325, 222, 0);
        glColor3ub(0, 0, 0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(0, 0);
        for (int i = 0; i <= triangleAmount4; i++) {
            glVertex2f(
                22 * cos(i * twicePi4 / triangleAmount4),
                22 * sin(i * twicePi4 / triangleAmount4)
            );
        }
        glEnd();
        glPopMatrix();
        glColor3ub(0, 0, 0);
        glLineWidth(10);
        glBegin(GL_LINES);
        glVertex2f(350, 180);
        glVertex2f(380, 160);
        glVertex2f(300, 180);
        glVertex2f(270, 160);
        glEnd();
        glLineWidth(1);
    }
    glPopMatrix();

    //person2
    glPushMatrix();
    glTranslatef(0, person2, 0);
    if (person2Visible == true)
    {
        glColor3ub(0, 255, 0);
        glBegin(GL_QUADS);
        glVertex2f(300, 120);
        glVertex2f(300, 200);
        glVertex2f(350, 200);
        glVertex2f(350, 120);
        glEnd();
        glColor3ub(0, 0, 0);
        glBegin(GL_QUADS);
        glVertex2f(310, 70);
        glVertex2f(310, 120);
        glVertex2f(320, 120);
        glVertex2f(320, 70);
        glVertex2f(330, 70);
        glVertex2f(330, 120);
        glVertex2f(340, 120);
        glVertex2f(340, 70);
        glEnd();

        glPushMatrix();
        glTranslatef(325, 222, 0);
        glColor3ub(0, 0, 0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(0, 0);
        for (int i = 0; i <= triangleAmount4; i++) {
            glVertex2f(
                22 * cos(i * twicePi4 / triangleAmount4),
                22 * sin(i * twicePi4 / triangleAmount4)
            );
        }
        glEnd();
        glPopMatrix();

        glColor3ub(0, 0, 0);
        glLineWidth(10);
        glBegin(GL_LINES);
        glVertex2f(350, 180);
        glVertex2f(380, 160);
        glVertex2f(300, 180);
        glVertex2f(270, 160);
        glEnd();
        glLineWidth(1);
    }
    glPopMatrix();

    //person3
    glColor3ub(255, 155, 255);
    glBegin(GL_QUADS);
    glVertex2f(300 + 500, 120 - 50);
    glVertex2f(300 + 500, 200 - 50);
    glVertex2f(350 + 500, 200 - 50);
    glVertex2f(350 + 500, 120 - 50);
    glEnd();
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(310 + 500, 70 - 50);
    glVertex2f(310 + 500, 120 - 50);
    glVertex2f(320 + 500, 120 - 50);
    glVertex2f(320 + 500, 70 - 50);
    glVertex2f(330 + 500, 70 - 50);
    glVertex2f(330 + 500, 120 - 50);
    glVertex2f(340 + 500, 120 - 50);
    glVertex2f(340 + 500, 70 - 50);
    glEnd();

    glPushMatrix();
    glTranslatef(825, 172, 0);
    glColor3ub(0, 0, 0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= triangleAmount4; i++) {
        glVertex2f(
            22 * cos(i * twicePi4 / triangleAmount4),
            22 * sin(i * twicePi4 / triangleAmount4)
        );
    }
    glEnd();
    glPopMatrix();
    glColor3ub(0, 0, 0);
    glLineWidth(10);
    glBegin(GL_LINES);
    glVertex2f(350 + 500, 180 - 50);
    glVertex2f(380 + 500, 160 - 50);
    glVertex2f(300 + 500, 180 - 50);
    glVertex2f(270 + 500, 160 - 50);
    glEnd();
    glLineWidth(1);

    //person4
    glPushMatrix();
    glTranslatef(0, person4, 0);
    if (person4Visible == true)
    {
        glColor3ub(128, 0, 128);
        glBegin(GL_QUADS);
        glVertex2f(300, 120);
        glVertex2f(300, 200);
        glVertex2f(350, 200);
        glVertex2f(350, 120);
        glEnd();
        glColor3ub(0, 0, 0);
        glBegin(GL_QUADS);
        glVertex2f(310, 70);
        glVertex2f(310, 120);
        glVertex2f(320, 120);
        glVertex2f(320, 70);
        glVertex2f(330, 70);
        glVertex2f(330, 120);
        glVertex2f(340, 120);
        glVertex2f(340, 70);
        glEnd();

        glPushMatrix();
        glTranslatef(325, 222, 0);
        glColor3ub(0, 0, 0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(0, 0);
        for (int i = 0; i <= triangleAmount4; i++) {
            glVertex2f(
                22 * cos(i * twicePi4 / triangleAmount4),
                22 * sin(i * twicePi4 / triangleAmount4)
            );
        }
        glEnd();
        glPopMatrix();

        glColor3ub(0, 0, 0);
        glLineWidth(10);
        glBegin(GL_LINES);
        glVertex2f(350, 180);
        glVertex2f(380, 160);
        glVertex2f(300, 180);
        glVertex2f(270, 160);
        glEnd();
        glLineWidth(1);
    }
    glPopMatrix();

    //person5
    glPushMatrix();
    glTranslatef(0, person5, 0);
    if (person5Visible == true)
    {
        glColor3ub(0, 255, 0);
        glBegin(GL_QUADS);
        glVertex2f(300, 120);
        glVertex2f(300, 200);
        glVertex2f(350, 200);
        glVertex2f(350, 120);
        glEnd();
        glColor3ub(0, 0, 0);
        glBegin(GL_QUADS);
        glVertex2f(310, 70);
        glVertex2f(310, 120);
        glVertex2f(320, 120);
        glVertex2f(320, 70);
        glVertex2f(330, 70);
        glVertex2f(330, 120);
        glVertex2f(340, 120);
        glVertex2f(340, 70);
        glEnd();

        glPushMatrix();
        glTranslatef(325, 222, 0);
        glColor3ub(0, 0, 0);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(0, 0);
        for (int i = 0; i <= triangleAmount4; i++) {
            glVertex2f(
                22 * cos(i * twicePi4 / triangleAmount4),
                22 * sin(i * twicePi4 / triangleAmount4)
            );
        }
        glEnd();
        glPopMatrix();

        glColor3ub(0, 0, 0);
        glLineWidth(10);
        glBegin(GL_LINES);
        glVertex2f(350, 180);
        glVertex2f(380, 160);
        glVertex2f(300, 180);
        glVertex2f(270, 160);
        glEnd();
        glLineWidth(1);
    }
    glPopMatrix();

    //benche center
    glColor3ub(0, 0, 0);
    glLineWidth(5);
    glBegin(GL_LINES);
    glVertex2f(550, 100);
    glVertex2f(550, 130);
    glVertex2f(650, 100);
    glVertex2f(650, 130);
    glVertex2f(560, 50);
    glVertex2f(560, 20);
    glVertex2f(520, 90);
    glVertex2f(520, 60);
    glVertex2f(730, 50);
    glVertex2f(730, 20);
    glEnd();
    glLineWidth(1);

    glColor3ub(91, 39, 11);
    glBegin(GL_QUADS);
    glVertex2f(500, 130);
    glVertex2f(500, 170);
    glVertex2f(700, 170);
    glVertex2f(700, 130);
    glVertex2f(550, 50);
    glVertex2f(500, 100);
    glVertex2f(700, 100);
    glVertex2f(750, 50);
    glEnd();

    //bench right
    glColor3ub(0, 0, 0);
    glLineWidth(5);
    glBegin(GL_LINES);
    glVertex2f(550 + 550, 100);
    glVertex2f(550 + 550, 130);
    glVertex2f(650 + 550, 100);
    glVertex2f(650 + 550, 130);
    glVertex2f(560 + 550, 50);
    glVertex2f(560 + 550, 20);
    glVertex2f(520 + 550, 90);
    glVertex2f(520 + 550, 60);
    glVertex2f(730 + 550, 50);
    glVertex2f(730 + 550, 20);
    glEnd();
    glLineWidth(1);

    glColor3ub(91, 39, 11);
    glBegin(GL_QUADS);
    glVertex2f(500 + 550, 130);
    glVertex2f(500 + 550, 170);
    glVertex2f(700 + 550, 170);
    glVertex2f(700 + 550, 130);
    glVertex2f(550 + 550, 50);
    glVertex2f(500 + 550, 100);
    glVertex2f(700 + 550, 100);
    glVertex2f(750 + 550, 50);
    glEnd();

    glFlush(); // Render now
}


void display5() {
    glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_BLEND); // enable transparency for better foliage
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 1200, 0, 800);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Sky
    if (isNightMode) setColor3f(0.1f, 0.1f, 0.3f);
    else             setColor3f(0.5f, 0.8f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(0, 400); glVertex2f(1200, 400);
    glVertex2f(1200, 800); glVertex2f(0, 800);
    glEnd();

    // Sun/Moon
    if (isNightMode) drawMoon(moonX, 650, 40);
    else             drawSun(sunX, 650, 40);

    // Clouds
    drawCloud2(cloud1X, 650, 40);
    drawCloud2(cloud2X, 700, 50);
    drawCloud2(cloud3X, 680, 45);
    drawCloud2(cloud4X, 720, 35);

    // City
    float cityY = 400;
    drawBuilding(50, cityY, 60, 120);
    drawBuilding(120, cityY, 50, 100);
    drawBuilding(180, cityY, 70, 140);
    drawBuilding(260, cityY, 60, 110);
    drawBuilding(330, cityY, 80, 160);
    drawBuilding(420, cityY, 50, 90);
    drawBuilding(480, cityY, 70, 130);
    drawBuilding(560, cityY, 60, 100);
    drawBuilding(630, cityY, 90, 180);
    drawBuilding(730, cityY, 60, 120);
    drawBuilding(800, cityY, 70, 140);
    drawBuilding(880, cityY, 50, 100);
    drawBuilding(940, cityY, 80, 150);
    drawBuilding(1030, cityY, 60, 110);
    drawBuilding(1100, cityY, 70, 130);

    // Treeline behind river
    for (int i = 0; i < 20; i++) {
        float x = 50 + i * 60;
        drawTree(x, 350, 80, (i % 3 != 0));
    }

    // River behind bridge
    drawRiverBehindBridge();

    // Bridge deck
    glColor3f(0.4f, 0.25f, 0.15f);
    glBegin(GL_QUADS);
    glVertex2f(0, 320); glVertex2f(1200, 320);
    glVertex2f(1200, 340); glVertex2f(0, 340);

    glEnd();

    // Pillars
    for (int i = 0; i < 8; i++) {
        float x = 100 + i * 150;
        drawBridgePillar(x, 200, 20, 120);
        glColor3f(0.5f, 0.3f, 0.2f);
        glBegin(GL_QUADS);
        glVertex2f(x - 5, 300); glVertex2f(x + 25, 300);
        glVertex2f(x + 25, 320); glVertex2f(x - 5, 320);

        glEnd();
    }

    // Rails
    glColor3f(0.3f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
    glVertex2f(0, 340); glVertex2f(1200, 340);
    glVertex2f(1200, 345); glVertex2f(0, 345);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(0, 315); glVertex2f(1200, 315);
    glVertex2f(1200, 320); glVertex2f(0, 320);

    glEnd();

    // Train
    float trainY = 330, trainHeight = 40, carWidth = 120;
    for (int i = 0; i < 6; i++)
        drawTrainCar(trainX + i * carWidth, trainY, carWidth - 10, trainHeight);

    // Track
    glColor3f(0.3f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
    glVertex2f(0, 325); glVertex2f(1200, 325);
    glVertex2f(1200, 335); glVertex2f(0, 335);

    glEnd();

    // Midground water streaks
    drawRiver(50, 400, 150, 30);
    drawRiver(600, 1000, 120, 25);

    // Foreground river
    drawMainForegroundRiver();

    // Boats on the foreground river
    drawBoat(boat1X, 110, 1.0f);  // center-ish
    drawBoat(boat2X, 60, 0.8f);  // lower


    drawRiversideHillsAndTrees();

    glDisable(GL_BLEND);


    glFlush();
}

void display6() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Sky
    glBegin(GL_QUADS);
    glColor3f(0.529f, 0.808f, 0.922f); // Sky blue
    glVertex2i(0, 300);
    glVertex2i(1200, 300);
    glVertex2i(1200, 800);
    glVertex2i(0, 800);
    glEnd();

    // Hills
    glBegin(GL_POLYGON);
    glColor3f(0.36f, 0.72f, 0.36f); // Light green
    glVertex2i(0, 300);
    glVertex2i(0, 477);
    glVertex2i(44, 504);
    glVertex2i(76, 512);
    glVertex2i(100, 500);
    glVertex2i(128, 485);
    glVertex2i(200, 430);
    glVertex2i(242, 416);
    glVertex2i(261, 404);
    glVertex2i(280, 385);
    glVertex2i(288, 382);
    glVertex2i(300, 382);
    glVertex2i(420, 300);
    glVertex2i(0, 300);
    glEnd();


    // Green Land
    glBegin(GL_POLYGON);
    glColor3f(0.40f, 0.70f, 0.40f); // Forest green
    glVertex2i(331, 361);
    glVertex2i(378, 380);
    glVertex2i(411, 379);
    glVertex2i(458, 410);
    glVertex2i(475, 414);
    glVertex2i(489, 409);
    glVertex2i(507, 401);
    glVertex2i(578, 350);
    glVertex2i(650, 300);
    glVertex2i(418, 300);
    glVertex2i(331, 361);
    glEnd();

    // Grass land
    glBegin(GL_POLYGON);
    glColor3f(0.36f, 0.72f, 0.36f);
    glVertex2i(578, 350);
    glVertex2i(600, 366);
    glVertex2i(611, 369);
    glVertex2i(775, 300);
    glVertex2i(650, 300);
    glVertex2i(578, 350);
    glEnd();


    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.80f, 0.0f); // Green
    glVertex2i(0, 220);
    glVertex2i(1200, 220);
    glVertex2i(1200, 300);
    glVertex2i(0, 300);
    glEnd();

    // Road
    glBegin(GL_QUADS);
    glColor3f(0.72f, 0.52f, 0.04f); // Sandy brown
    glVertex2i(0, 80);
    glVertex2i(1200, 80);
    glVertex2i(1200, 220);
    glVertex2i(0, 220);
    glEnd();

    // Grass
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.80f, 0.0f);
    glVertex2i(0, 0);
    glVertex2i(1200, 0);
    glVertex2i(1200, 80);
    glVertex2i(0, 80);
    glEnd();

    // Houses
    // House 1 (Left)
    glBegin(GL_TRIANGLES);
    glColor3f(0.65f, 0.16f, 0.16f); // Brown roof
    glVertex2i(100, 307);
    glVertex2i(175, 358);
    glVertex2i(250, 307);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.82f, 0.41f, 0.12f); // Chocolate body
    glVertex2i(110, 255);
    glVertex2i(110, 307);
    glVertex2i(240, 307);
    glVertex2i(240, 255);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.36f, 0.25f, 0.20f); // Dark brown door
    glVertex2i(165, 255);
    glVertex2i(165, 285);
    glVertex2i(185, 285);
    glVertex2i(185, 255);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.53f, 0.81f, 0.92f); // Sky blue window
    glVertex2i(120, 275);
    glVertex2i(120, 295);
    glVertex2i(140, 295);
    glVertex2i(140, 275);
    glEnd();

    // House 2 (Middle)
    glBegin(GL_TRIANGLES);
    glColor3f(0.65f, 0.16f, 0.16f);
    glVertex2i(300, 307);
    glVertex2i(375, 358);
    glVertex2i(450, 307);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.82f, 0.41f, 0.12f);
    glVertex2i(310, 255);
    glVertex2i(310, 307);
    glVertex2i(440, 307);
    glVertex2i(440, 255);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.36f, 0.25f, 0.20f);
    glVertex2i(365, 255);
    glVertex2i(365, 285);
    glVertex2i(385, 285);
    glVertex2i(385, 255);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.53f, 0.81f, 0.92f);
    glVertex2i(320, 275);
    glVertex2i(320, 295);
    glVertex2i(340, 295);
    glVertex2i(340, 275);
    glEnd();

    // House 3 (Right)
    glBegin(GL_TRIANGLES);
    glColor3f(0.65f, 0.16f, 0.16f);
    glVertex2i(850, 307);
    glVertex2i(913, 358);
    glVertex2i(977, 307);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.82f, 0.41f, 0.12f);
    glVertex2i(861, 255);
    glVertex2i(861, 307);
    glVertex2i(964, 307);
    glVertex2i(964, 255);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.36f, 0.25f, 0.20f);
    glVertex2i(900, 255);
    glVertex2i(900, 285);
    glVertex2i(920, 285);
    glVertex2i(920, 255);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.53f, 0.81f, 0.92f);
    glVertex2i(870, 275);
    glVertex2i(870, 295);
    glVertex2i(890, 295);
    glVertex2i(890, 275);
    glEnd();

    // Trees
    funcTree(0, 0);
    funcTree(200, 0);
    funcTree(450, 0);
    funcTree(550, -20);
    funcTree(650, 10);
    funcTree(950, 0);
    funcTree(1050, -30);

    // Fences
    glBegin(GL_QUADS);
    glColor3f(0.36f, 0.20f, 0.09f);
    glVertex2i(0, 242);
    glVertex2i(1200, 242);
    glVertex2i(1200, 245);
    glVertex2i(0, 245);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.36f, 0.20f, 0.09f);
    glVertex2i(0, 231);
    glVertex2i(1200, 231);
    glVertex2i(1200, 234);
    glVertex2i(0, 234);
    glEnd();
    funcFence(50);
    funcFence(150);
    funcFence(250);
    funcFence(350);
    funcFence(450);
    funcFence(550);
    funcFence(650);
    funcFence(750);
    funcFence(850);
    funcFence(950);
    funcFence(1050);
    funcFence(1150);

    // Car
    drawCar2();

    // Clouds
    skyClouds();

    glutSwapBuffers();
}

void display7() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Sky
    glColor3f(0.53f, 0.81f, 0.92f);
    glBegin(GL_POLYGON);
    glVertex2f(0, 200);
    glVertex2f(1200, 200);
    glVertex2f(1200, 800);
    glVertex2f(0, 800);
    glEnd();

    // Sun
    glColor3f(1.0f, 1.0f, 0.0f);
    drawCircle3(700, 500, 50, 100);

    // Birds
    glPushMatrix();
    glTranslatef(birdX, 0, 0);
    drawBird(100, 500);
    drawBird(150, 550);
    drawBird(200, 520);
    glPopMatrix();

    // Clouds
    glPushMatrix();
    glTranslatef(cloudXa, 0, 0);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle3(50, 520, 25, 100);
    drawCircle3(80, 530, 25, 100);
    drawCircle3(110, 520, 25, 100);
    drawCircle3(80, 510, 25, 100);

    drawCircle3(200, 550, 30, 100);
    drawCircle3(230, 560, 30, 100);
    drawCircle3(260, 550, 30, 100);
    drawCircle3(230, 540, 30, 100);

    drawCircle3(350, 530, 35, 100);
    drawCircle3(390, 550, 35, 100);
    drawCircle3(430, 530, 35, 100);
    drawCircle3(390, 510, 35, 100);

    drawCircle3(500, 500, 40, 100);
    drawCircle3(550, 520, 40, 100);
    drawCircle3(600, 500, 40, 100);
    drawCircle3(550, 480, 40, 100);

    drawCircle3(700, 540, 30, 100);
    drawCircle3(730, 560, 30, 100);
    drawCircle3(760, 540, 30, 100);
    drawCircle3(730, 530, 30, 100);

    drawCircle3(850, 520, 25, 100);
    drawCircle3(880, 530, 25, 100);
    drawCircle3(910, 520, 25, 100);
    drawCircle3(880, 510, 25, 100);

    drawCircle3(1000, 550, 30, 100);
    drawCircle3(1030, 560, 30, 100);
    drawCircle3(1060, 550, 30, 100);
    drawCircle3(1030, 540, 30, 100);

    drawCircle3(1150, 530, 35, 100);
    drawCircle3(1190, 550, 35, 100);
    drawCircle3(1230, 530, 35, 100);
    drawCircle3(1190, 510, 35, 100);

    drawCircle3(1300, 560, 40, 100);
    drawCircle3(1350, 580, 40, 100);
    drawCircle3(1400, 560, 40, 100);
    drawCircle3(1350, 540, 40, 100);
    glPopMatrix();

    // Air flow
    glColor4f(1.0f, 1.0f, 1.0f, 0.5f);
    glBegin(GL_POINTS);
    for (int i = 0; i < 100; ++i) {
        glVertex2f(particles[i].x, particles[i].y);
    }
    glEnd();

    // Hills
    glColor3f(0.5f, 0.5f, 0.5f); // Gray color
    glBegin(GL_POLYGON);
    glVertex2f(0, 200);
    glVertex2f(200, 350);
    glVertex2f(400, 200);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(200, 200);
    glVertex2f(400, 400);
    glVertex2f(600, 200);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(400, 200);
    glVertex2f(600, 350);
    glVertex2f(800, 200);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(600, 200);
    glVertex2f(800, 400);
    glVertex2f(1000, 200);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(800, 200);
    glVertex2f(1000, 350);
    glVertex2f(1200, 200);
    glEnd();

    // Grass
    glColor3f(0.42f, 0.66f, 0.22f);
    glBegin(GL_POLYGON);
    glVertex2f(0, 0);
    glVertex2f(1200, 0);
    glVertex2f(1200, 200);
    glVertex2f(0, 200);
    glEnd();

    // Tree Trunk
    glColor3f(0.55f, 0.27f, 0.07f);
    glBegin(GL_POLYGON);
    glVertex2f(100, 150);
    glVertex2f(140, 150);
    glVertex2f(140, 300);
    glVertex2f(100, 300);
    glEnd();

    // Tree Roots
    glLineWidth(3.0);
    glBegin(GL_LINES);
    glVertex2f(120, 150);
    glVertex2f(110, 130);
    glVertex2f(120, 150);
    glVertex2f(130, 130);
    glEnd();
    glLineWidth(1.0);

    // Tree Leaves
    glColor3f(0.0f, 0.5f, 0.0f);
    drawCircle3(120, 350, 80, 100);
    drawCircle3(170, 320, 60, 100);
    drawCircle3(70, 320, 60, 100);

    // Pond
    glColor3f(0.0f, 0.5f, 1.0f); // Blue color
    glPushMatrix();
    glTranslatef(900, 100, 0);
    glScalef(1, 0.5, 1);
    drawCircle3(0, 0, 200, 100);
    glPopMatrix();


    // Picnic Blanket
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if ((i + j) % 2 == 0) {
                glColor3f(1.0f, 0.0f, 0.0f); // Red
            }
            else {
                glColor3f(1.0f, 1.0f, 1.0f); // White
            }
            glBegin(GL_POLYGON);
            glVertex2f(300 + i * 25, 50 + j * 15);
            glVertex2f(325 + i * 25, 50 + j * 15);
            glVertex2f(325 + i * 25, 65 + j * 15);
            glVertex2f(300 + i * 25, 65 + j * 15);
            glEnd();
        }
    }

    // Person 1
    // Body
    glColor3f(0.0f, 0.0f, 1.0f); // Blue
    glBegin(GL_POLYGON);
    glVertex2f(350, 100);
    glVertex2f(380, 100);
    glVertex2f(380, 160);
    glVertex2f(350, 160);
    glEnd();
    // Head
    glColor3f(1.0f, 0.8f, 0.6f); // Skin color
    drawCircle3(365, 180, 20, 100);
    // Arms
    glLineWidth(5.0);
    glBegin(GL_LINES);
    glVertex2f(350, 150);
    glVertex2f(330, 130);
    glVertex2f(380, 150);
    glVertex2f(400, 130);
    glEnd();
    // Legs
    glBegin(GL_LINES);
    glVertex2f(355, 100);
    glVertex2f(355, 80);
    glVertex2f(375, 100);
    glVertex2f(375, 80);
    glEnd();
    glLineWidth(1.0);

    // Person 2
    // Body
    glColor3f(1.0f, 0.0f, 1.0f); // Magenta
    glBegin(GL_POLYGON);
    glVertex2f(400, 100);
    glVertex2f(430, 100);
    glVertex2f(430, 160);
    glVertex2f(400, 160);
    glEnd();
    // Head
    glColor3f(1.0f, 0.8f, 0.6f); // Skin color
    drawCircle3(415, 180, 20, 100);
    // Arms
    glLineWidth(5.0);
    glBegin(GL_LINES);
    glVertex2f(400, 150);
    glVertex2f(380, 130);
    glVertex2f(430, 150);
    glVertex2f(450, 130);
    glEnd();
    // Legs
    glBegin(GL_LINES);
    glVertex2f(405, 100);
    glVertex2f(405, 80);
    glVertex2f(425, 100);
    glVertex2f(425, 80);
    glEnd();
    glLineWidth(1.0);


    glFlush();
}


void keyboard(unsigned char key, int x, int y) {
    PlaySound(NULL, 0, 0);
    if (key == 49)
    {
        currentFrame = 1;
    }
    if (key == 50) {
        currentFrame = 2;
    }
    if (key == 51)
    {
        currentFrame = 3;
    }
    if (key == 52)
    {
        currentFrame = 4;
    }
    if (key == 32)
    {
        paused = !paused;
        if (currentFrame == 3) {
            PlaySound("citysound.wav", NULL, SND_ASYNC | SND_LOOP);
        }
    }
    if (key == 't' || key == 'T') {
        if (!trainLeft)
        {
            trainState = 1;
            train = -1200.0f;
            trainPaused = false;
            pauseCounter = 0;
            if (currentFrame == 4) {
                PlaySound("train.wav", NULL, SND_ASYNC | SND_LOOP);
            }
        }
    }
    if (key == 'd')
    {

    }
    if (key == 'D')
    {
        isNightMode = false;
    }

    if (key == 'n')
    {

    }
    if (key == 'N')
    {
        isNightMode = true;
    }
    if (key == 53)
    {
        currentFrame = 5;
    }
    if (key == 54)
    {
        currentFrame = 6;
    }

    if (key == 55)
    {
        currentFrame = 7;
    }


    glutPostRedisplay(); // refresh window
}

void display() {
    if (currentFrame == 1) display1();
    else if (currentFrame == 2) display2();
    else if (currentFrame == 3) display3();
    else if (currentFrame == 4) display4();
    else if (currentFrame == 5) display5();
    else if (currentFrame == 6) display6();
    else display7();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(1200, 800);
    glutInitWindowPosition(120, 50);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB); // by abed
    glutCreateWindow("PICNIC SPARK");
    init();

    glutDisplayFunc(display);
    glutTimerFunc(0, update1, 0);
    glutTimerFunc(16, updateWithPause, 0);
    glutTimerFunc(0, updateTrafficLight, 0);
    glutTimerFunc(16, update2, 0);
    glutTimerFunc(0, update3, 0);
    glutTimerFunc(16, update4, 0);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(50, animate, 0);
    glutMainLoop();
    return 0;
}


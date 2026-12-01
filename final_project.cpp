#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
using namespace std;

float car1 = -120;
float car2 = 1100;
float busX = -250;

float person1 = 100;
float person2 = 700;

float cloudX = 0;
float timeCycle = 0;
float signalTimer = 0;

bool paused = false;

const float PI = 3.14159265f;

// ---------------- BASIC FUNCTIONS ----------------

void rect(float x1, float y1, float x2, float y2,
          float r, float g, float b) {
    glColor3f(r, g, b);

    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void circle(float x, float y, float radius,
            float r, float g, float b) {
    glColor3f(r, g, b);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (int i = 0; i <= 100; i++) {
        float a = 2 * PI * i / 100;

        glVertex2f(
            x + cos(a) * radius,
            y + sin(a) * radius
        );
    }

    glEnd();
}

void line(float x1, float y1, float x2, float y2,
          float r, float g, float b, float width = 2) {

    glColor3f(r, g, b);
    glLineWidth(width);

    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

void drawText(float x, float y, const char* str,
              void* font = GLUT_BITMAP_HELVETICA_18) {

    glColor3f(0.05f, 0.08f, 0.12f);
    glRasterPos2f(x, y);

    for (int i = 0; str[i] != '\0'; i++) {
        glutBitmapCharacter(font, str[i]);
    }
}

// ---------------- TIME SYSTEM ----------------

int getPeriod() {
    return ((int)timeCycle) % 5;
}

// ---------------- SKY GRADIENT ----------------

void drawGradientSky(
    float bottomR, float bottomG, float bottomB,
    float topR, float topG, float topB
) {
    glBegin(GL_QUADS);

    glColor3f(bottomR, bottomG, bottomB);
    glVertex2f(-100, 180);
    glVertex2f(1100, 180);

    glColor3f(topR, topG, topB);
    glVertex2f(1100, 700);
    glVertex2f(-100, 700);

    glEnd();
}

void drawSky() {
    int p = getPeriod();

    if (p == 0) {
        // MORNING
        drawGradientSky(
            0.98f, 0.72f, 0.42f,
            0.40f, 0.68f, 0.90f
        );

        circle(160, 570, 42,
               1.0f, 0.78f, 0.30f);
    }

    else if (p == 1) {
        // NOON
        drawGradientSky(
            0.65f, 0.85f, 0.98f,
            0.18f, 0.52f, 0.88f
        );

        circle(500, 610, 52,
               1.0f, 0.91f, 0.45f);
    }

    else if (p == 2) {
        // AFTERNOON
        drawGradientSky(
            1.0f, 0.76f, 0.52f,
            0.42f, 0.66f, 0.84f
        );

        circle(800, 500, 45,
               1.0f, 0.72f, 0.30f);
    }

    else if (p == 3) {
        // EVENING
        drawGradientSky(
            0.98f, 0.48f, 0.34f,
            0.30f, 0.24f, 0.48f
        );

        circle(850, 500, 38,
               1.0f, 0.63f, 0.36f);
    }

    else {
        // NIGHT
        drawGradientSky(
            0.08f, 0.12f, 0.27f,
            0.015f, 0.025f, 0.09f
        );

        circle(850, 590, 35,
               0.94f, 0.95f, 1.0f);

        // Stars
        for (int i = 0; i < 30; i++) {
            float x = (i * 137) % 1000;
            float y = 350 + (i * 53) % 300;

            circle(x, y, 2, 1, 1, 1);
        }
    }
}

// ---------------- CLOUDS ----------------

void drawCloud(float x, float y) {
    circle(x, y, 22, 1, 1, 1);
    circle(x + 25, y + 10, 28, 1, 1, 1);
    circle(x + 55, y, 22, 1, 1, 1);

    rect(x - 5, y - 15, x + 60, y + 5,
         1, 1, 1);
}

void drawClouds() {
    if (getPeriod() == 4) return;

    drawCloud(100 + cloudX, 610);
    drawCloud(480 + cloudX, 650);
    drawCloud(780 + cloudX, 590);
}

// ---------------- BUILDINGS ----------------

void drawBuilding(float x, float y, float w, float h,
                  const char* name, int floors,
                  float r, float g, float b) {

    // Main building
    rect(x, y, x + w, y + h, r, g, b);

    // Roof
    rect(x - 5, y + h, x + w + 5, y + h + 12,
         r * 0.75f, g * 0.75f, b * 0.75f);

    // Name board above building
    rect(x + 5, y + h + 18,
         x + w - 5, y + h + 48,
         0.95f, 0.95f, 0.88f);

    glColor3f(0.05f, 0.12f, 0.22f);

    glRasterPos2f(x + 15, y + h + 28);

    for (int i = 0; name[i] != '\0'; i++) {
        glutBitmapCharacter(
            GLUT_BITMAP_HELVETICA_12,
            name[i]
        );
    }

    // Windows
    float wr, wg, wb;

    if (getPeriod() >= 3) {
        wr = 1.0f;
        wg = 0.78f;
        wb = 0.30f;
    }
    else {
        wr = 0.65f;
        wg = 0.88f;
        wb = 1.0f;
    }

    for (int row = 0; row < floors; row++) {
        for (int col = 0; col < 3; col++) {

            float wx = x + 15 + col * (w / 3);
            float wy = y + 55 + row * 55;

            rect(wx, wy, wx + 27, wy + 32,
                 wr, wg, wb);

            line(wx + 13, wy, wx + 13, wy + 32,
                 0.25f, 0.35f, 0.45f, 1);
        }
    }

    // Main entrance door
    rect(x + w / 2 - 19, y,
         x + w / 2 + 19, y + 52,
         0.20f, 0.30f, 0.40f);

    rect(x + w / 2 - 15, y + 5,
         x + w / 2 - 2, y + 47,
         0.40f, 0.68f, 0.78f);

    rect(x + w / 2 + 2, y + 5,
         x + w / 2 + 15, y + 47,
         0.40f, 0.68f, 0.78f);

    circle(x + w / 2 - 3, y + 25, 2,
           1, 0.85f, 0.2f);

    circle(x + w / 2 + 3, y + 25, 2,
           1, 0.85f, 0.2f);

    // Entrance steps
    rect(x + w / 2 - 27, y - 7,
         x + w / 2 + 27, y,
         0.55f, 0.55f, 0.55f);
}

// Hospital sign
void drawHospitalCross() {
    rect(525, 450, 565, 510,
         0.95f, 0.95f, 0.95f);

    rect(540, 458, 550, 502,
         0.85f, 0.05f, 0.05f);

    rect(532, 474, 558, 486,
         0.85f, 0.05f, 0.05f);
}

void drawBuildings() {

    drawBuilding(
        25, 270, 150, 225,
        "HOTEL", 3,
        0.85f, 0.48f, 0.30f
    );

    drawBuilding(
        205, 270, 150, 190,
        "SCHOOL", 2,
        0.95f, 0.75f, 0.25f
    );

    drawBuilding(
        385, 270, 180, 250,
        "HOSPITAL", 3,
        0.75f, 0.85f, 0.90f
    );

    drawHospitalCross();

    drawBuilding(
        595, 270, 170, 205,
        "OFFICE", 3,
        0.60f, 0.70f, 0.85f
    );

    // Shopping mall with clear entrance
    drawBuilding(
        795, 300, 180, 190,
        "SHOPPING MALL", 2,
        0.85f, 0.65f, 0.80f
    );
}

// ---------------- ROAD AND GROUND ----------------

void drawGround() {

    // Green ground
    rect(-100, 180, 1100, 270,
         0.30f, 0.68f, 0.30f);

    // Road
    rect(-100, 0, 1100, 150,
         0.20f, 0.21f, 0.23f);

    // Sidewalk
    rect(-100, 150, 1100, 180,
         0.72f, 0.72f, 0.70f);

    // Road divider
    rect(-100, 72, 1100, 78,
         0.95f, 0.85f, 0.25f);

    // Lane markings
    for (int x = 0; x < 1100; x += 100) {
        rect(x, 105, x + 48, 110,
             1, 1, 1);

        rect(x, 35, x + 48, 40,
             1, 1, 1);
    }

    // Zebra crossing
    for (int x = 440; x < 570; x += 25) {
        rect(x, 10, x + 12, 60,
             1, 1, 1);
    }

    // Walkways
    rect(75, 180, 125, 270,
         0.65f, 0.62f, 0.55f);

    rect(255, 180, 305, 270,
         0.65f, 0.62f, 0.55f);

    rect(450, 180, 500, 270,
         0.65f, 0.62f, 0.55f);

    rect(655, 180, 705, 270,
         0.65f, 0.62f, 0.55f);

    // Shopping mall walkway
    rect(860, 180, 910, 300,
         0.65f, 0.62f, 0.55f);
}

// ---------------- TREES ----------------

void drawTree(float x, float y) {

    // Trunk
    rect(x - 7, y, x + 7, y + 45,
         0.40f, 0.20f, 0.08f);

    // Leaves
    circle(x, y + 60, 25,
           0.10f, 0.45f, 0.12f);

    circle(x - 18, y + 48, 20,
           0.12f, 0.52f, 0.15f);

    circle(x + 18, y + 48, 20,
           0.12f, 0.52f, 0.15f);

    circle(x, y + 80, 18,
           0.18f, 0.58f, 0.18f);
}

void drawTrees() {
    drawTree(185, 190);
    drawTree(370, 190);
    drawTree(580, 190);
    drawTree(780, 190);
}

// ---------------- STREET LIGHTS ----------------

void drawStreetLight(float x) {

    // Pole
    rect(x - 3, 180, x + 3, 325,
         0.28f, 0.30f, 0.32f);

    // Arm
    line(x, 325, x + 28, 340,
         0.25f, 0.25f, 0.25f, 5);

    line(x + 28, 340, x + 48, 340,
         0.25f, 0.25f, 0.25f, 5);

    // Lamp
    if (getPeriod() >= 3) {
        circle(x + 48, 338, 9,
               1.0f, 0.85f, 0.35f);
    }
    else {
        circle(x + 48, 338, 9,
               0.85f, 0.85f, 0.75f);
    }
}

void drawStreetLights() {
    drawStreetLight(30);
    drawStreetLight(360);
    drawStreetLight(760);
    drawStreetLight(970);
}

// ---------------- TRAFFIC SIGNAL ----------------

void drawTrafficSignal() {

    // Pole
    rect(485, 180, 491, 360,
         0.22f, 0.22f, 0.22f);

    // Signal box
    rect(465, 340, 510, 445,
         0.12f, 0.12f, 0.12f);

    int state = ((int)signalTimer) % 3;

    // Red
    circle(487, 425, 13,
           state == 0 ? 1 : 0.25f,
           0.05f, 0.05f);

    // Yellow
    circle(487, 392, 13,
           0.95f,
           state == 1 ? 0.75f : 0.25f,
           0.05f);

    // Green
    circle(487, 359, 13,
           0.05f,
           state == 2 ? 0.9f : 0.25f,
           0.05f);
}

// ---------------- CARS ----------------

void drawCar(float x, float y,
             float r, float g, float b) {

    // Body
    rect(x, y, x + 110, y + 35,
         r, g, b);

    // Top
    glColor3f(r * 0.8f, g * 0.8f, b * 0.8f);

    glBegin(GL_POLYGON);

    glVertex2f(x + 20, y + 35);
    glVertex2f(x + 38, y + 60);
    glVertex2f(x + 78, y + 60);
    glVertex2f(x + 95, y + 35);

    glEnd();

    // Window
    rect(x + 42, y + 38,
         x + 75, y + 55,
         0.55f, 0.82f, 0.95f);

    // Wheels
    circle(x + 25, y, 13,
           0.05f, 0.05f, 0.05f);

    circle(x + 85, y, 13,
           0.05f, 0.05f, 0.05f);

    circle(x + 25, y, 6,
           0.70f, 0.70f, 0.70f);

    circle(x + 85, y, 6,
           0.70f, 0.70f, 0.70f);

    // Headlight
    circle(x + 108, y + 18, 5,
           1, 1, 0.65f);
}

// ---------------- BUS ----------------

void drawBus(float x, float y) {

    // Main body
    rect(x, y, x + 180, y + 55,
         0.95f, 0.72f, 0.08f);

    // Window area
    rect(x + 12, y + 25,
         x + 165, y + 48,
         0.35f, 0.75f, 0.90f);

    // Windows
    for (int i = 0; i < 4; i++) {
        rect(
            x + 20 + i * 35, y + 29,
            x + 47 + i * 35, y + 45,
            0.70f, 0.90f, 0.98f
        );
    }

    // Door
    rect(x + 140, y,
         x + 165, y + 27,
         0.30f, 0.45f, 0.55f);

    // Wheels
    circle(x + 35, y, 14,
           0.05f, 0.05f, 0.05f);

    circle(x + 145, y, 14,
           0.05f, 0.05f, 0.05f);

    circle(x + 35, y, 6,
           0.70f, 0.70f, 0.70f);

    circle(x + 145, y, 6,
           0.70f, 0.70f, 0.70f);
}

// ---------------- WALKING PEOPLE ----------------

void drawPerson(float x, float y) {

    // Head
    circle(x, y + 28, 9,
           0.90f, 0.65f, 0.45f);

    // Body
    line(x, y + 18, x, y - 5,
         0.05f, 0.20f, 0.80f, 7);

    // Arms
    line(x, y + 12, x - 10, y + 2,
         0.90f, 0.65f, 0.45f, 3);

    line(x, y + 12, x + 10, y + 2,
         0.90f, 0.65f, 0.45f, 3);

    // Legs
    line(x, y - 5, x - 8, y - 18,
         0.10f, 0.10f, 0.10f, 4);

    line(x, y - 5, x + 8, y - 18,
         0.10f, 0.10f, 0.10f, 4);
}

// ---------------- DISPLAY ----------------

void drawScene() {

    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawClouds();

    drawGround();

    drawBuildings();
    drawTrees();

    drawStreetLights();
    drawTrafficSignal();

    // People
    drawPerson(person1, 200);
    drawPerson(person2, 200);

    // Vehicles
    drawCar(car1, 82, 0.85f, 0.10f, 0.10f);
    drawCar(car2, 12, 0.10f, 0.30f, 0.85f);

    drawBus(busX, 82);

    glutSwapBuffers();
}

// ---------------- ANIMATION ----------------

void update(int value) {

    if (!paused) {

        car1 += 3;

        if (car1 > 1100)
            car1 = -130;

        car2 -= 2.5f;

        if (car2 < -130)
            car2 = 1100;

        busX += 1.8f;

        if (busX > 1100)
            busX = -220;

        person1 += 1.0f;

        if (person1 > 1100)
            person1 = -30;

        person2 -= 0.8f;

        if (person2 < -30)
            person2 = 1100;

        cloudX += 0.3f;

        if (cloudX > 250)
            cloudX = -150;

        signalTimer += 0.015f;

        // Automatic time change
        timeCycle += 0.0008f;

        if (timeCycle >= 5.0f)
            timeCycle = 0;
    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

// ---------------- KEYBOARD ----------------

void keyboard(unsigned char key, int x, int y) {

    if (key == 'p' || key == 'P') {
        paused = !paused;
    }

    // Time selection
    if (key == '1') timeCycle = 0;
    if (key == '2') timeCycle = 1;
    if (key == '3') timeCycle = 2;
    if (key == '4') timeCycle = 3;
    if (key == '5') timeCycle = 4;

    if (key == 27) {
        exit(0);
    }

    glutPostRedisplay();
}

// ---------------- INITIALIZATION ----------------

void init() {

    glClearColor(0.5f, 0.7f, 1.0f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(-100, 1100, 0, 700);
}

// ---------------- MAIN FUNCTION ----------------

int main(int argc, char** argv) {

    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB
    );

    glutInitWindowSize(1100, 700);
    glutInitWindowPosition(100, 50);

    glutCreateWindow("Bangladesh Smart City");

    init();

    glutDisplayFunc(drawScene);
    glutKeyboardFunc(keyboard);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
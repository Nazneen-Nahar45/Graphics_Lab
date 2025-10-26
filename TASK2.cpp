#include <GL/glut.h>
#include <cmath>

// Window size
int width = 800, height = 600;

// Circle center
int xc = width / 2, yc = height / 2;

// Midpoint Circle Algorithm
void drawCirclePoints(int xc, int yc, int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);
    glVertex2i(xc + y, yc + x);
    glVertex2i(xc - y, yc + x);
    glVertex2i(xc + y, yc - x);
    glVertex2i(xc - y, yc - x);
    glEnd();
}

void drawCircle(int xc, int yc, int r) {
    int x = 0;
    int y = r;
    int d = 1 - r;

    while (x <= y) {
        drawCirclePoints(xc, yc, x, y);
        if (d < 0)
            d += 2 * x + 3;
        else {
            d += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}

// HSV → RGB conversion (for smooth rainbow)
void hsvToRgb(float h, float s, float v, float &r, float &g, float &b) {
    int i = int(h * 6);
    float f = h * 6 - i;
    float p = v * (1 - s);
    float q = v * (1 - f * s);
    float t = v * (1 - (1 - f) * s);
    switch (i % 6) {
        case 0: r = v; g = t; b = p; break;
        case 1: r = q; g = v; b = p; break;
        case 2: r = p; g = v; b = t; break;
        case 3: r = p; g = q; b = v; break;
        case 4: r = t; g = p; b = v; break;
        case 5: r = v; g = p; b = q; break;
    }
}

// Draw multiple circles with smooth gradient
void drawConcentricCircles() {
    int numCircles = 30;        // total circles
    int radius = 20;            // start radius
    int radiusStep = 10;        // increase per circle

    for (int i = 0; i < numCircles; i++) {
        float hue = (float)i / numCircles;   // hue 0–1
        float r, g, b;
        hsvToRgb(hue, 1.0f, 1.0f, r, g, b);
        glColor3f(r, g, b);

        int thickness = 2 + i / 2;  // gradually increase thickness
        for (int k = 0; k < thickness; k++) {
            drawCircle(xc, yc, radius + k);
        }
        radius += radiusStep;
    }
}

// Display
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_POINT_SMOOTH);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    glPointSize(2.0);
    drawConcentricCircles();
    glFlush();
}

// Initialization
void init() {
    glClearColor(0, 0, 0, 1);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, width, height, 0);
}

// Main
int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(width, height);
    glutCreateWindow("Task #02 - Concentric Circles with Smooth Gradient");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}

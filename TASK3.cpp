#include <GL/glut.h>
#include <iostream>
using namespace std;

// Window size
int width = 800, height = 600;

// Clipping window boundaries
float xmin = 150, ymin = 150, xmax = 650, ymax = 450;

// Line data structure
struct Line {
    float x1, y1, x2, y2;
};

// Test lines
Line lines[] = {
    {100, 100, 700, 500},   // partially outside
    {200, 200, 600, 400},   // fully inside
    {50, 300, 300, 100},    // partially outside
    {300, 500, 700, 300},   // partially outside
    {100, 500, 700, 100}    // diagonal across window
};
int numLines = sizeof(lines) / sizeof(lines[0]);

// Liang–Barsky clipping function
bool liangBarskyClip(float x0, float y0, float x1, float y1,
                     float xmin, float ymin, float xmax, float ymax,
                     float &cx0, float &cy0, float &cx1, float &cy1) {
    float dx = x1 - x0, dy = y1 - y0;
    float p[4] = {-dx, dx, -dy, dy};
    float q[4] = {x0 - xmin, xmax - x0, y0 - ymin, ymax - y0};

    float u1 = 0.0f, u2 = 1.0f;

    for (int i = 0; i < 4; i++) {
        if (p[i] == 0) {
            if (q[i] < 0) return false;
        } else {
            float t = q[i] / p[i];
            if (p[i] < 0) u1 = max(u1, t);
            else u2 = min(u2, t);
        }
    }

    if (u1 > u2) return false;

    cx0 = x0 + u1 * dx;
    cy0 = y0 + u1 * dy;
    cx1 = x0 + u2 * dx;
    cy1 = y0 + u2 * dy;
    return true;
}

// Draw the clipping window
void drawClippingWindow() {
    glLineWidth(2.5);
    glColor3f(1.0, 0.2, 0.2); // bright red border
    glBegin(GL_LINE_LOOP);
    glVertex2f(xmin, ymin);
    glVertex2f(xmax, ymin);
    glVertex2f(xmax, ymax);
    glVertex2f(xmin, ymax);
    glEnd();
}

// Display callback
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw clipping window
    drawClippingWindow();

    // Draw original lines (dim white/gray)
    glLineWidth(1.5);
    glColor3f(0.7, 0.7, 0.7);
    glBegin(GL_LINES);
    for (int i = 0; i < numLines; i++) {
        glVertex2f(lines[i].x1, lines[i].y1);
        glVertex2f(lines[i].x2, lines[i].y2);
    }
    glEnd();

    // Draw clipped lines (bright yellow, thicker)
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glLineWidth(4.0);
    glColor3f(1.0, 1.0, 0.0); // neon yellow
    glBegin(GL_LINES);
    for (int i = 0; i < numLines; i++) {
        float cx0, cy0, cx1, cy1;
        if (liangBarskyClip(lines[i].x1, lines[i].y1, lines[i].x2, lines[i].y2,
                            xmin, ymin, xmax, ymax, cx0, cy0, cx1, cy1)) {
            glVertex2f(cx0, cy0);
            glVertex2f(cx1, cy1);
        }
    }
    glEnd();

    glFlush();
}

// Initialize OpenGL
void init() {
    glClearColor(0, 0, 0, 1);
    gluOrtho2D(0, width, 0, height);
}

// Main
int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(width, height);
    glutCreateWindow("Task #03 - Liang-Barsky Line Clipping (Enhanced)");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}

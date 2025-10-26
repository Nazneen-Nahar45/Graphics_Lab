#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

// ===== Global variables =====
int currentTask = 1;   // 1 = standard, 2 = thick
int thickness = 3;

// ===== Initialization =====
void myInit() {
    glClearColor(0, 0, 0, 1);      // black background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);

    // Enable anti-aliasing for smooth lines
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
}

// ===== Bresenham Line =====
void draw_pixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

void draw_line(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        draw_pixel(x1, y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx)  { err += dx; y1 += sy; }
    }
}

// ===== Thick Line using perpendicular offsets =====
void draw_thick_line(int x1, int y1, int x2, int y2, int t) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    float length = sqrt(dx * dx + dy * dy);
    float offsetX = -dy / length;
    float offsetY = dx / length;

    for (int i = -t / 2; i <= t / 2; i++) {
        int x1_shift = x1 + i * offsetX;
        int y1_shift = y1 + i * offsetY;
        int x2_shift = x2 + i * offsetX;
        int y2_shift = y2 + i * offsetY;
        draw_line(x1_shift, y1_shift, x2_shift, y2_shift);
    }
}

// ===== Display =====
void myDisplay() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 1.0, 0.0);   // yellow color

    glLineWidth(thickness); // for smooth OpenGL lines

    if (currentTask == 1) {
        // Use OpenGL’s smooth line for standard mode
        glBegin(GL_LINES);
        glVertex2i(50, 50);
        glVertex2i(450, 400);
        glEnd();
        printf("Mode: Standard Bresenham Line\n");
    } else if (currentTask == 2) {
        draw_thick_line(50, 50, 450, 400, thickness);
        printf("Mode: Thick Line | Thickness = %d\n", thickness);
    }

    glFlush();
}

// ===== Keyboard Input =====
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case '1':
            currentTask = 1;
            printf("Switched to Task 1a: Standard Line\n");
            break;
        case '2':
            currentTask = 2;
            printf("Switched to Task 1b: Thick Line\n");
            break;
        case '+':
            thickness++;
            printf("Increased thickness to %d\n", thickness);
            break;
        case '-':
            if (thickness > 1) thickness--;
            printf("Decreased thickness to %d\n", thickness);
            break;
        case 'q':
        case 'Q':
            exit(0);
    }
    glutPostRedisplay();
}

// ===== Main =====
int main(int argc, char **argv) {
    // Use only ASCII characters for compatibility
    printf("CSE 426 - Task 1 Combined (Bresenham + Thick Line)\n");
    printf("--------------------------------------------------\n");
    printf("Controls:\n");
    printf(" 1 - Standard Line\n");
    printf(" 2 - Thick Line\n");
    printf(" + / - - Adjust Thickness\n");
    printf(" Q - Quit\n\n");

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Task 1a & 1b - Bresenham and Thick Line");
    myInit();

    glutDisplayFunc(myDisplay);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}

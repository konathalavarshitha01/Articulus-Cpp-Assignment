#include <GL/gl.h>
#include <GL/freeglut.h>
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>

using namespace std;

const int N = 20;
const float PI = 3.14159265f;

int windowW = 800, windowH = 800;
int mode = 1;

struct Point {
    float x, y;
};

vector<Point> selected;
bool gridSelected[N][N] = {};

bool drawing = false;
bool circleReady = false;
Point centerPoint;
float circleRadius = 0.0f;

bool fitReady = false;
Point fitCenter;
float fitRadius = 0.0f;

void setColor(float r, float g, float b) {
    glColor3f(r, g, b);
}

void drawText(float x, float y, const string& s) {
    setColor(0.05f, 0.05f, 0.05f);
    glRasterPos2f(x, y);
    for (char c : s)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

void drawCircle(float x, float y, float radius,
                float r, float g, float b, float width) {
    if (radius <= 0) return;

    setColor(r, g, b);
    glLineWidth(width);
    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 360; i++) {
        float a = i * PI / 180.0f;
        glVertex2f(x + radius * cos(a),
                   y + radius * sin(a));
    }

    glEnd();
    glLineWidth(1.0f);
}

void drawGrid() {
    glPointSize(6.0f);
    setColor(0.65f, 0.65f, 0.65f);

    glBegin(GL_POINTS);
    for (int y = 0; y < N; y++) {
        for (int x = 0; x < N; x++) {
            glVertex2f((float)x, (float)y);
        }
    }
    glEnd();

    glPointSize(10.0f);
    setColor(0.0f, 0.25f, 1.0f);

    glBegin(GL_POINTS);
    if (mode == 1) {
        for (const Point& p : selected)
            glVertex2f(p.x, p.y);
    } else {
        for (int y = 0; y < N; y++) {
            for (int x = 0; x < N; x++) {
                if (gridSelected[y][x])
                    glVertex2f((float)x, (float)y);
            }
        }
    }
    glEnd();
}

Point mouseToWorld(int x, int y) {
    Point p;

    float aspect = (float)windowW / windowH;

    float left, right, bottom, top;

    if (aspect >= 1.0f) {
        float halfWidth = 10.0f * aspect;

        left = 9.5f - halfWidth;
        right = 9.5f + halfWidth;
        bottom = -0.5f;
        top = 19.5f;
    } else {
        float halfHeight = 10.0f / aspect;

        left = -0.5f;
        right = 19.5f;
        bottom = 9.5f - halfHeight;
        top = 9.5f + halfHeight;
    }

    p.x = left + ((float)x / windowW) * (right - left);
    p.y = top - ((float)y / windowH) * (top - bottom);

    return p;
}

void rasterizeCircle() {
    selected.clear();

    float minR = 1e9f;
    float maxR = 0.0f;

    for (int y = 0; y < N; y++) {
        for (int x = 0; x < N; x++) {
            float dx = x - centerPoint.x;
            float dy = y - centerPoint.y;
            float d = sqrt(dx * dx + dy * dy);

            if (fabs(d - circleRadius) <= 0.55f) {
                selected.push_back({(float)x, (float)y});
                minR = min(minR, d);
                maxR = max(maxR, d);
            }
        }
    }

    if (!selected.empty()) {
        circleReady = true;
        fitReady = false;

        // Store inner and outer radii using selected grid points.
        // They are calculated while drawing below.
    }
}

bool solve3x3(double a[3][4], double result[3]) {
    for (int i = 0; i < 3; i++) {
        int pivot = i;

        for (int j = i + 1; j < 3; j++) {
            if (fabs(a[j][i]) > fabs(a[pivot][i]))
                pivot = j;
        }

        if (fabs(a[pivot][i]) < 1e-10)
            return false;

        for (int k = 0; k < 4; k++)
            swap(a[i][k], a[pivot][k]);

        double div = a[i][i];
        for (int k = i; k < 4; k++)
            a[i][k] /= div;

        for (int j = 0; j < 3; j++) {
            if (j == i) continue;

            double factor = a[j][i];
            for (int k = i; k < 4; k++)
                a[j][k] -= factor * a[i][k];
        }
    }

    for (int i = 0; i < 3; i++)
        result[i] = a[i][3];

    return true;
}

void calculateBestFit() {
    double sx = 0, sy = 0, sxx = 0, syy = 0;
    double sxy = 0, sxz = 0, syz = 0, sz = 0;
    int count = 0;

    for (int y = 0; y < N; y++) {
        for (int x = 0; x < N; x++) {
            if (!gridSelected[y][x]) continue;

            double X = x, Y = y;
            double Z = X * X + Y * Y;

            sx += X;
            sy += Y;
            sxx += X * X;
            syy += Y * Y;
            sxy += X * Y;
            sxz += X * Z;
            syz += Y * Z;
            sz += Z;
            count++;
        }
    }

    if (count < 3) {
        cout << "Select at least 3 points.\n";
        fitReady = false;
        return;
    }

    double a[3][4] = {
        {(double)count, sx, sy, -sz},
        {sx, sxx, sxy, -sxz},
        {sy, sxy, syy, -syz}
    };

    double result[3];

    if (!solve3x3(a, result)) {
        cout << "Selected points cannot define a circle.\n";
        fitReady = false;
        return;
    }

    double A = result[1];
    double B = result[2];
    double C = result[0];

    double cx = -A / 2.0;
    double cy = -B / 2.0;
    double r2 = cx * cx + cy * cy - C;

    if (r2 <= 0) {
        cout << "Invalid fitted circle.\n";
        fitReady = false;
        return;
    }

    fitCenter = {(float)cx, (float)cy};
    fitRadius = (float)sqrt(r2);
    fitReady = true;

    cout << "Best-fit circle calculated.\n";
    cout << "Center: (" << cx << ", " << cy << ")\n";
    cout << "Radius: " << fitRadius << "\n";
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawGrid();

    if (mode == 1) {
        drawText(0.0f, 19.0f,
                 "TASK 1: Drag mouse to draw a circle | Press 2 for Task 2");

        if (circleReady || drawing) {
            drawCircle(centerPoint.x, centerPoint.y, circleRadius,
                       0.0f, 0.1f, 1.0f, 3.0f);

            if (!selected.empty()) {
                float minR = 1e9f;
                float maxR = 0.0f;

                for (const Point& p : selected) {
                    float dx = p.x - centerPoint.x;
                    float dy = p.y - centerPoint.y;
                    float d = sqrt(dx * dx + dy * dy);
                    minR = min(minR, d);
                    maxR = max(maxR, d);
                }

                drawCircle(centerPoint.x, centerPoint.y, minR,
                           1.0f, 0.0f, 0.0f, 1.5f);

                drawCircle(centerPoint.x, centerPoint.y, maxR,
                           1.0f, 0.0f, 0.0f, 1.5f);
            }
        }

        drawText(0.0f, -0.1f,
                 "Blue: selected circumference points | Red: inner/outer circles");
    } else {
        drawText(0.0f, 19.0f,
                 "TASK 2: Click points | G: Best Fit | C: Clear | 1: Task 1");

        if (fitReady) {
            drawCircle(fitCenter.x, fitCenter.y, fitRadius,
                       0.0f, 0.0f, 1.0f, 3.0f);
        }

        drawText(0.0f, -0.1f,
                 "Select or deselect grid points. Press G to fit a circle.");
    }

    glutSwapBuffers();
}


void reshape(int w, int h) {
    windowW = max(1, w);
    windowH = max(1, h);

    glViewport(0, 0, windowW, windowH);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    double aspect = (double)windowW / windowH;

    if (aspect >= 1.0) {
        double halfWidth = 10.0 * aspect;
        gluOrtho2D(9.5 - halfWidth, 9.5 + halfWidth,
                   -0.5, 19.5);
    } else {
        double halfHeight = 10.0 / aspect;
        gluOrtho2D(-0.5, 19.5,
                   9.5 - halfHeight, 9.5 + halfHeight);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void mouse(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON) return;

    Point p = mouseToWorld(x, y);

    if (mode == 1) {
        if (state == GLUT_DOWN) {
            centerPoint = p;
            circleRadius = 0;
            drawing = true;
            circleReady = false;
            selected.clear();
        } else if (state == GLUT_UP && drawing) {
            float dx = p.x - centerPoint.x;
            float dy = p.y - centerPoint.y;
            circleRadius = sqrt(dx * dx + dy * dy);
            drawing = false;
            rasterizeCircle();
        }
    } else {
        if (state == GLUT_DOWN) {
            int gx = (int)round(p.x);
            int gy = (int)round(p.y);

            if (gx >= 0 && gx < N && gy >= 0 && gy < N) {
                gridSelected[gy][gx] = !gridSelected[gy][gx];
                fitReady = false;
            }
        }
    }

    glutPostRedisplay();
}

void motion(int x, int y) {
    if (mode == 1 && drawing) {
        Point p = mouseToWorld(x, y);
        float dx = p.x - centerPoint.x;
        float dy = p.y - centerPoint.y;
        circleRadius = sqrt(dx * dx + dy * dy);

        // Show the rasterized points while dragging.
        rasterizeCircle();
    }

    glutPostRedisplay();
}

void keyboard(unsigned char key, int x, int y) {
    if (key == '1') {
        mode = 1;
        drawing = false;
        circleReady = false;
        selected.clear();
    } else if (key == '2') {
        mode = 2;
        drawing = false;
    } else if (key == 'g' || key == 'G') {
        if (mode == 2)
            calculateBestFit();
    } else if (key == 'c' || key == 'C') {
        for (int y = 0; y < N; y++)
            for (int x = 0; x < N; x++)
                gridSelected[y][x] = false;

        selected.clear();
        circleReady = false;
        fitReady = false;
        drawing = false;
        circleRadius = 0;
    } else if (key == 27) {
        exit(0);
    }

    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Articulus - Circle Rasterization and Best Fit");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);

    cout << "Articulus Assignment Started!\n";
    cout << "1 = Circle Rasterization\n";
    cout << "2 = Best-Fit Circle\n";
    cout << "G = Calculate best-fit circle\n";
    cout << "C = Clear selections\n";

    glutMainLoop();
    return 0;
}

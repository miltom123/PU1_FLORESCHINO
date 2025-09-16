// elipse_puntomedio.cpp
#include <GL/glut.h>
#include <cmath>
#include "elipse_puntomedio.h"

// Dibuja los 4 puntos simétricos
static void plot4puntos(int xc, int yc, int x, int y) {
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);
}

void dibujarElipsePuntoMedio(int xc, int yc, int rx, int ry) {
    if (rx <= 0 || ry <= 0) return;

    glBegin(GL_POINTS);

    int x = 0;
    int y = ry;

    double rx2 = double(rx) * double(rx);
    double ry2 = double(ry) * double(ry);

    double dx = 2.0 * ry2 * x;
    double dy = 2.0 * rx2 * y;

    double p1 = ry2 - (rx2 * ry) + (0.25 * rx2);

    // Region 1
    while (dx < dy) {
        plot4puntos(xc, yc, x, y);
        if (p1 < 0.0) {
            x++;
            dx = dx + 2.0 * ry2;
            p1 = p1 + dx + ry2;
        } else {
            x++;
            y--;
            dx = dx + 2.0 * ry2;
            dy = dy - 2.0 * rx2;
            p1 = p1 + dx - dy + ry2;
        }
    }

    // Region 2
    double p2 = (ry2) * (x + 0.5)*(x + 0.5) + (rx2) * (y - 1)*(y - 1) - rx2 * ry2;
    while (y >= 0) {
        plot4puntos(xc, yc, x, y);
        if (p2 > 0.0) {
            y--;
            dy = dy - 2.0 * rx2;
            p2 = p2 + rx2 - dy;
        } else {
            y--;
            x++;
            dx = dx + 2.0 * ry2;
            dy = dy - 2.0 * rx2;
            p2 = p2 + dx - dy + rx2;
        }
    }

    glEnd();
}


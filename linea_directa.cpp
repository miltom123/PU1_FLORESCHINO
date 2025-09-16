// linea_directa.cpp
#include <GL/glut.h>
#include <cmath>
#include <algorithm>
#include "linea_directa.h"

// Método directo: y = mx + b
void dibujarLineaDirecta(int x1, int y1, int x2, int y2) {
    // Manejo vertical/horizontal
    if (x1 == x2) {
        // línea vertical
        int ymin = std::min(y1, y2);
        int ymax = std::max(y1, y2);
        glBegin(GL_POINTS);
        for (int y = ymin; y <= ymax; ++y) glVertex2i(x1, y);
        glEnd();
        return;
    }
    if (y1 == y2) {
        // línea horizontal
        int xmin = std::min(x1, x2);
        int xmax = std::max(x1, x2);
        glBegin(GL_POINTS);
        for (int x = xmin; x <= xmax; ++x) glVertex2i(x, y1);
        glEnd();
        return;
    }

    float m = float(y2 - y1) / float(x2 - x1);
    float b = y1 - m * x1;

    if (fabs(m) <= 1.0f) {
        int xmin = std::min(x1, x2);
        int xmax = std::max(x1, x2);
        glBegin(GL_POINTS);
        for (int x = xmin; x <= xmax; ++x) {
            int y = (int) std::round(m * x + b);
            glVertex2i(x, y);
        }
        glEnd();
    } else {
        int ymin = std::min(y1, y2);
        int ymax = std::max(y1, y2);
        glBegin(GL_POINTS);
        for (int y = ymin; y <= ymax; ++y) {
            int x = (int) std::round((y - b) / m);
            glVertex2i(x, y);
        }
        glEnd();
    }
}

// Algoritmo DDA (ADD / incremental)
void dibujarLineaDDA(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int pasos = std::max(abs(dx), abs(dy));
    if (pasos == 0) {
        glBegin(GL_POINTS);
        glVertex2i(x1, y1);
        glEnd();
        return;
    }

    float xInc = dx / float(pasos);
    float yInc = dy / float(pasos);

    float x = x1;
    float y = y1;

    glBegin(GL_POINTS);
    for (int i = 0; i <= pasos; ++i) {
        glVertex2i((int)std::round(x), (int)std::round(y));
        x += xInc;
        y += yInc;
    }
    glEnd();
}

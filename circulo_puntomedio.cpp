// circulo_puntomedio.cpp
#include <GL/glut.h>
#include "circulo_puntomedio.h"

// Dibuja 8 puntos simetricos
static void plot8puntos(int xc, int yc, int x, int y) {
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);
    glVertex2i(xc + y, yc + x);
    glVertex2i(xc - y, yc + x);
    glVertex2i(xc + y, yc - x);
    glVertex2i(xc - y, yc - x);
}

void dibujarCirculoPuntoMedio(int xc, int yc, int r) {
    if (r <= 0) return;
    glBegin(GL_POINTS);
    int x = 0;
    int y = r;
    int p = 1 - r;
    plot8puntos(xc, yc, x, y);
    while (x < y) {
        x++;
        if (p < 0) {
            p += 2 * x + 1;
        } else {
            y--;
            p += 2 * (x - y) + 1;
        }
        plot8puntos(xc, yc, x, y);
    }
    glEnd();
}

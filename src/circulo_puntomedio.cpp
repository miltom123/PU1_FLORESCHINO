// circulo_puntomedio.cpp
#include <GL/glut.h>
#include "circulo_puntomedio.h"

// dibuja los 8 puntos simétricos del círculo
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

// algoritmo de punto medio para dibujar un círculo
void dibujarCirculoPuntoMedio(int xc, int yc, int r) {
    if (r <= 0) return;  // si el radio no es válido, no se dibuja

    glBegin(GL_POINTS);  // empezar a dibujar puntos

    int x = 0;           // coordenada inicial en x
    int y = r;           // coordenada inicial en y
    int p = 1 - r;       // parámetro de decisión inicial

    plot8puntos(xc, yc, x, y);  // primer grupo de puntos

    while (x < y) {      // se repite mientras x < y
        x++;
        if (p < 0) {
            p += 2 * x + 1;  // se ajusta p si el punto está dentro
        } else {
            y--;
            p += 2 * (x - y) + 1;  // se ajusta p si el punto está fuera
        }
        plot8puntos(xc, yc, x, y); // dibuja los puntos simétricos
    }

    glEnd(); // terminar el dibujo
}

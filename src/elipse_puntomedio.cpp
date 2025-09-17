// elipse_puntomedio.cpp
#include <GL/glut.h>
#include <cmath>
#include "elipse_puntomedio.h"

// función auxiliar: dibuja los 4 puntos simétricos de la elipse
static void plot4puntos(int xc, int yc, int x, int y) {
    glVertex2i(xc + x, yc + y); // cuadrante superior derecho
    glVertex2i(xc - x, yc + y); // cuadrante superior izquierdo
    glVertex2i(xc + x, yc - y); // cuadrante inferior derecho
    glVertex2i(xc - x, yc - y); // cuadrante inferior izquierdo
}

// implementación del algoritmo de punto medio para dibujar una elipse
void dibujarElipsePuntoMedio(int xc, int yc, int rx, int ry) {
    if (rx <= 0 || ry <= 0) return;  // validación: radios deben ser positivos

    glBegin(GL_POINTS); // inicia modo de dibujo por puntos

    // punto inicial
    int x = 0;
    int y = ry;

    // calcular cuadrados de los radios
    double rx2 = double(rx) * double(rx);
    double ry2 = double(ry) * double(ry);

    // derivadas iniciales
    double dx = 2.0 * ry2 * x;
    double dy = 2.0 * rx2 * y;

    // parámetro inicial para la región 1
    double p1 = ry2 - (rx2 * ry) + (0.25 * rx2);

    // -------- Región 1: pendiente de la elipse > -1 --------
    while (dx < dy) {
        plot4puntos(xc, yc, x, y); // dibujar puntos simétricos
        if (p1 < 0.0) {
            // elegir punto hacia la derecha
            x++;
            dx = dx + 2.0 * ry2;
            p1 = p1 + dx + ry2;
        } else {
            // elegir punto diagonal (derecha-abajo)
            x++;
            y--;
            dx = dx + 2.0 * ry2;
            dy = dy - 2.0 * rx2;
            p1 = p1 + dx - dy + ry2;
        }
    }

    // parámetro inicial para la región 2
    double p2 = (ry2) * (x + 0.5)*(x + 0.5) + (rx2) * (y - 1)*(y - 1) - rx2 * ry2;

    // -------- Región 2: pendiente de la elipse <= -1 --------
    while (y >= 0) {
        plot4puntos(xc, yc, x, y); // dibujar puntos simétricos
        if (p2 > 0.0) {
            // elegir punto hacia abajo
            y--;
            dy = dy - 2.0 * rx2;
            p2 = p2 + rx2 - dy;
        } else {
            // elegir punto diagonal (derecha-abajo)
            y--;
            x++;
            dx = dx + 2.0 * ry2;
            dy = dy - 2.0 * rx2;
            p2 = p2 + dx - dy + rx2;
        }
    }

    glEnd(); // fin del dibujo
}


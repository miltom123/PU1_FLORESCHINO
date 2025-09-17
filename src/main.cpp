// main.cpp
// Este es el programa principal de mi mini CAD 2D.
// Aquí manejo la ventana OpenGL, eventos de mouse/teclado,
// la lista de figuras (shapes) y el menú contextual.
// Todo se basa en rasterización con algoritmos básicos
// (línea directa, DDA, círculo punto medio, elipse punto medio).

#include <GL/glut.h>
#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <algorithm>

// Incluyo los headers de mis algoritmos de rasterización
#include "linea_directa.h"
#include "circulo_puntomedio.h"
#include "elipse_puntomedio.h"

using namespace std;

// Enum para saber qué figura estoy dibujando actualmente
enum ShapeType { LINE_DIRECT, LINE_DDA, CIRCLE_PM, ELLIPSE_PM };

// Estructura que representa cualquier figura dibujada
struct Shape {
    ShapeType type;   // tipo de figura
    int x1, y1, x2, y2; // parámetros (para círculo x2 = radio; para elipse: rx, ry)
    float r, g, b;      // color RGB
    int thickness;      // grosor del punto (px)
};

// Vector que almacena todas las figuras dibujadas (persistencia del lienzo)
static vector<Shape> shapes;
// Pila auxiliar para rehacer (redo)
static vector<Shape> redoStack;

// Estado actual del programa
int currentMode = LINE_DIRECT; // por defecto línea directa
bool primerClick = true;       // control de clics para dibujar
int px1 = 0, py1 = 0;          // primer punto

// Tamaño de la ventana
int windowWidth = 800, windowHeight = 600;

// Banderas de vista
bool gridOn = false;
bool axesOn = true;
bool showCoords = false;

// Color y grosor actuales de dibujo
float currentR = 0.0f, currentG = 0.0f, currentB = 0.0f;
int currentThickness = 2;

// ---------- utilidades ----------

// Exporta el contenido actual de la ventana a un archivo PPM
void exportPPM(const string &fname) {
    int w = windowWidth;
    int h = windowHeight;
    // buffer donde se guarda lo leído de la ventana
    vector<unsigned char> pixels(w * h * 3);
    // glReadPixels lee todos los píxeles de la pantalla
    glReadPixels(0, 0, w, h, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

    ofstream ofs(fname, ios::binary);
    if (!ofs.is_open()) {
        cerr << "No se pudo abrir archivo para exportar\n";
        return;
    }
    // Cabecera del formato PPM
    ofs << "P6\n" << w << " " << h << "\n255\n";
    // Los píxeles salen invertidos en vertical, así que los escribo de abajo hacia arriba
    for (int row = h - 1; row >= 0; --row) {
        ofs.write(reinterpret_cast<char*>(pixels.data() + row * w * 3), w * 3);
    }
    ofs.close();
    cout << "Exportado: " << fname << "\n";
}

// Dibuja una rejilla cada "spacing" píxeles
void dibujarGrid(int spacing = 20) {
    glPointSize(1.0f);
    glBegin(GL_POINTS);
    for (int x = 0; x <= windowWidth; x += spacing) {
        for (int y = 0; y <= windowHeight; y += spacing) {
            glVertex2i(x, y);
        }
    }
    glEnd();
}

// Dibuja los ejes cartesianos en el centro de la ventana
void dibujarEjes() {
    glBegin(GL_POINTS);
    // eje X (horizontal)
    for (int x = 0; x <= windowWidth; ++x) glVertex2i(x, windowHeight/2);
    // eje Y (vertical)
    for (int y = 0; y <= windowHeight; ++y) glVertex2i(windowWidth/2, y);
    glEnd();
}

// Mostrar coordenadas del puntero (a futuro se puede implementar texto)
// Por ahora queda como placeholder
void dibujarCoordenadas(int x, int y) {}

// ---------- display ----------
// Función que pinta todo cada vez que OpenGL refresca
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Primero dibujo rejilla y ejes (si están activos)
    if (gridOn) {
        glColor3f(0.9f, 0.9f, 0.9f);
        dibujarGrid(20);
    }
    if (axesOn) {
        glColor3f(0.6f, 0.6f, 0.6f);
        dibujarEjes();
    }

    // Luego recorro todas las figuras almacenadas y las dibujo
    for (const Shape &s : shapes) {
        glColor3f(s.r, s.g, s.b);
        glPointSize((GLfloat) s.thickness);
        switch (s.type) {
            case LINE_DIRECT:
                dibujarLineaDirecta(s.x1, s.y1, s.x2, s.y2);
                break;
            case LINE_DDA:
                dibujarLineaDDA(s.x1, s.y1, s.x2, s.y2);
                break;
            case CIRCLE_PM:
                dibujarCirculoPuntoMedio(s.x1, s.y1, s.x2); // x2 = radio
                break;
            case ELLIPSE_PM:
                dibujarElipsePuntoMedio(s.x1, s.y1, s.x2, s.y2); // x2=rx, y2=ry
                break;
        }
    }

    // Intercambio de buffers (doble buffer)
    glutSwapBuffers();
}

// ---------- eventos ----------
// Evento de mouse (dibujo de figuras)
void mouse(int button, int state, int x, int y) {
    int fy = windowHeight - y; // Invierto coordenada Y (OpenGL vs ventana)
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        if (primerClick) {
            // Primer clic → guardo el punto inicial
            px1 = x; py1 = fy;
            primerClick = false;
        } else {
            // Segundo clic → creo la figura
            Shape s;
            s.type = (ShapeType) currentMode;
            s.x1 = px1; s.y1 = py1;
            s.r = currentR; s.g = currentG; s.b = currentB;
            s.thickness = currentThickness;

            if (currentMode == LINE_DIRECT || currentMode == LINE_DDA) {
                s.x2 = x;
                s.y2 = fy;
            } else if (currentMode == CIRCLE_PM) {
                // radio = distancia entre centro y segundo clic
                int dx = x - px1;
                int dy = fy - py1;
                int radio = (int) round(sqrt(double(dx*dx + dy*dy)));
                s.x2 = radio; // radio en x2
                s.y2 = 0;
            } else if (currentMode == ELLIPSE_PM) {
                // rx y ry a partir de las diferencias
                int rx = abs(x - px1);
                int ry = abs(fy - py1);
                s.x2 = rx; s.y2 = ry;
            }

            // Guardo la figura y limpio la pila de redo
            shapes.push_back(s);
            redoStack.clear();

            primerClick = true;
            glutPostRedisplay();
        }
    }
}

// Evento al cambiar tamaño de ventana
void reshape(int w, int h) {
    windowWidth = max(1, w);
    windowHeight = max(1, h);
    glViewport(0, 0, windowWidth, windowHeight);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, windowWidth, 0, windowHeight);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glutPostRedisplay();
}

// Evento de teclado (atajos)
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'g': case 'G': // toggle rejilla
            gridOn = !gridOn;
            glutPostRedisplay();
            break;
        case 'e': case 'E': // toggle ejes
            axesOn = !axesOn;
            glutPostRedisplay();
            break;
        case 'c': case 'C': // limpiar lienzo
            shapes.clear();
            redoStack.clear();
            glutPostRedisplay();
            break;
        case 's': case 'S': // exportar
            exportPPM("capture.ppm");
            break;
        case 'z': case 'Z': // undo
            if (!shapes.empty()) {
                redoStack.push_back(shapes.back());
                shapes.pop_back();
                glutPostRedisplay();
            }
            break;
        case 'y': case 'Y': // redo
            if (!redoStack.empty()) {
                shapes.push_back(redoStack.back());
                redoStack.pop_back();
                glutPostRedisplay();
            }
            break;
        default:
            break;
    }
}

// ------------ menú -------------
// Handlers de submenús
void menuDibujoHandler(int opcion) {
    currentMode = opcion - 1; // selecciono figura según opción
    cout << "Modo de dibujo cambiado a: " << opcion << "\n";
}

void menuColorHandler(int opcion) {
    switch (opcion) {
        case 1: currentR = 0; currentG = 0; currentB = 0; break; // negro
        case 2: currentR = 1; currentG = 0; currentB = 0; break; // rojo
        case 3: currentR = 0; currentG = 1; currentB = 0; break; // verde
        case 4: currentR = 0; currentG = 0; currentB = 1; break; // azul
    }
}

void menuGrosorHandler(int opcion) {
    switch (opcion) {
        case 1: currentThickness = 1; break;
        case 2: currentThickness = 2; break;
        case 3: currentThickness = 3; break;
        case 4: currentThickness = 5; break;
    }
}

void menuVistaHandler(int opcion) {
    switch (opcion) {
        case 1: gridOn = !gridOn; break;
        case 2: axesOn = !axesOn; break;
        case 3: showCoords = !showCoords; break;
    }
    glutPostRedisplay();
}

void menuHerramientasHandler(int opcion) {
    switch (opcion) {
        case 1: // limpiar lienzo
            shapes.clear();
            redoStack.clear();
            glutPostRedisplay();
            break;
        case 2: // borrar última figura
            if (!shapes.empty()) {
                shapes.pop_back();
                glutPostRedisplay();
            }
            break;
        case 3: // exportar PPM
            exportPPM("capture.ppm");
            break;
    }
}

// Creación del menú principal con submenús
void crearMenu() {
    int menuDibujo = glutCreateMenu(menuDibujoHandler);
    glutAddMenuEntry("Linea Directa", 1);
    glutAddMenuEntry("Linea DDA", 2);
    glutAddMenuEntry("Circulo (Punto Medio)", 3);
    glutAddMenuEntry("Elipse (Punto Medio)", 4);

    int menuColor = glutCreateMenu(menuColorHandler);
    glutAddMenuEntry("Negro", 1);
    glutAddMenuEntry("Rojo", 2);
    glutAddMenuEntry("Verde", 3);
    glutAddMenuEntry("Azul", 4);

    int menuGrosor = glutCreateMenu(menuGrosorHandler);
    glutAddMenuEntry("1 px", 1);
    glutAddMenuEntry("2 px", 2);
    glutAddMenuEntry("3 px", 3);
    glutAddMenuEntry("5 px", 4);

    int menuVista = glutCreateMenu(menuVistaHandler);
    glutAddMenuEntry("Activar/Desactivar rejilla (G)", 1);
    glutAddMenuEntry("Activar/Desactivar ejes (E)", 2);
    glutAddMenuEntry("Mostrar/ocultar coordenadas", 3);

    int menuHerramientas = glutCreateMenu(menuHerramientasHandler);
    glutAddMenuEntry("Limpiar lienzo (C)", 1);
    glutAddMenuEntry("Borrar ultima figura", 2);
    glutAddMenuEntry("Exportar PPM (S)", 3);

    // Menú principal
    int menuPrincipal = glutCreateMenu([](int){});
    glutAddSubMenu("Dibujar", menuDibujo);
    glutAddSubMenu("Color", menuColor);
    glutAddSubMenu("Grosor", menuGrosor);
    glutAddSubMenu("Vista", menuVista);
    glutAddSubMenu("Herramientas", menuHerramientas);
    glutAddMenuEntry("Ayuda: Atajos (G/E/C/S/Z/Y)", 0);
    // lo adjunto al clic derecho
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

// ---------- init ----------
void initGL() {
    glClearColor(1.0, 1.0, 1.0, 1.0); // fondo blanco
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, windowWidth, 0, windowHeight);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ---------- main ----------
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    // doble buffer y color RGB
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(windowWidth, windowHeight);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("CAD 2D - Rasterizacion");
    initGL();

    // Callbacks
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
    glutReshapeFunc(reshape);

    // Creo el menú contextual
    crearMenu();

    // Seteo color inicial (negro)
    currentR = currentG = currentB = 0.0f;
    currentThickness = 2;

    glutMainLoop();
    return 0;
}

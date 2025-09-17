# Proyecto: Mini CAD 2D en C++

## Descripción
Este proyecto consiste en el desarrollo de un software básico de dibujo asistido por computadora (CAD 2D) implementado en C++ utilizando la librería **OpenGL/FreeGLUT**.  
El sistema permite dibujar líneas (método directo y DDA), círculos y elipses (método del punto medio), además de funcionalidades como deshacer/rehacer, limpiar el lienzo y exportar la imagen en formato PPM.

## Archivos principales
- **main.cpp** → Contiene la lógica principal del programa, manejo de ventana, menús y eventos.  
- **linea_directa.h** → Declaración de funciones para dibujar líneas (método directo y DDA).  
- **circulo_puntomedio.h** → Declaración de funciones para dibujar círculos con el algoritmo de punto medio.  
- **elipse_puntomedio.h** → Declaración de funciones para dibujar elipses con el algoritmo de punto medio.  

## Requisitos
- Tener instalado un compilador de C++ (ejemplo: MinGW para Windows).  
- Instalar la librería **FreeGLUT** y **OpenGL**.  

## Compilación
1. Colocar todos los archivos (`main.cpp` y los headers `.h`) en la misma carpeta.  
2. Abrir la terminal del compilador (ejemplo: MinGW en Windows).  
3. Ejecutar el siguiente comando para compilar:  

   ```bash
   g++ main.cpp -o miniCAD -lfreeglut -lopengl32 -lglu32
   ```

4. Esto generará un ejecutable llamado `miniCAD.exe`.

## Ejecución
Para ejecutar el programa, desde la misma carpeta:  

```bash
miniCAD.exe
```

Al abrirse la ventana principal, el usuario podrá interactuar con las siguientes funciones.

## Funcionalidades principales
- **Dibujar líneas**:  
  - Método directo  
  - Método DDA  
- **Dibujar figuras**:  
  - Círculo (punto medio)  
  - Elipse (punto medio)  
- **Herramientas**:  
  - Deshacer (`Z`)  
  - Rehacer (`Y`)  
  - Limpiar lienzo (`C`)  
  - Exportar imagen (`E`)  
  - Mostrar rejilla o ejes (`G`, `S`)  

## Ejemplo de uso
1. Iniciar el programa.  
2. Seleccionar desde el menú contextual (clic derecho) la opción de dibujo deseada.  
3. Hacer clic en el lienzo para definir puntos o coordenadas según la figura.  
4. Usar las teclas rápidas para manipular el lienzo o exportar el resultado.  

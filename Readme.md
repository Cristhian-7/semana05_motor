# GUÍA 5 – Computación Gráfica

**Curso:** ISA901 – Computación Gráfica  
**Tema:** Rasterización de líneas (DDA vs Bresenham)  
**Lenguaje:** C++  
**Librería:** SDL2  

---

## Descripción

En esta práctica se implementaron algoritmos clásicos de rasterización de líneas en un entorno gráfico 2D utilizando C++ y SDL2.

El objetivo fue comprender cómo una línea matemática continua se discretiza en píxeles dentro de una pantalla raster y comparar dos enfoques distintos de implementación.

---

## Funcionalidades Implementadas

- Motor básico de píxel (`PutPixel`)
- Algoritmo DDA (Digital Differential Analyzer)
- Algoritmo de Bresenham general (todos los octantes)
- Comparación visual entre DDA y Bresenham
- Línea interactiva rotatoria controlada con teclado

---

## Requisitos

- Windows
- MSYS2 / MinGW64
- SDL2 correctamente instalado

---

## Compilación

Desde la carpeta donde se encuentra `main.cpp`, ejecutar:

```bash
g++ main.cpp -o main.exe -lmingw32 -lSDL2main -lSDL2
```

---

## Ejecución

```bash
./main.exe
```

---

##  Controles

- Flecha izquierda → rotar línea en sentido antihorario  
- Flecha derecha → rotar línea en sentido horario  
- ESC → salir del programa  

---

## Observaciones

- DDA utiliza operaciones en punto flotante.
- Bresenham utiliza únicamente operaciones enteras.
- Las diferencias visuales se observan principalmente en pendientes fraccionarias.
- Ambos algoritmos presentan aliasing debido a la naturaleza discreta del píxel.

---

## Estructura del Proyecto

```
semana05_motor/
│
├── main.cpp
├── README.md
└── capturas/
```

---

## Conclusión

La práctica permitió analizar diferencias entre dos algoritmos clásicos de trazado de líneas, evaluando simplicidad de implementación, eficiencia computacional y calidad visual percibida.

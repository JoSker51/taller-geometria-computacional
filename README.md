# Taller — Geometría Computacional en Imágenes

Programa en C++ que implementa operaciones de geometría computacional sobre imágenes, **sin usar OpenCV ni ninguna librería externa**. Todo se maneja desde el terminal de la manera más arcaica posible: la imagen es simplemente una matriz de píxeles y cada operación se implementa desde cero.

Desarrollado para la clase de Procesamiento de Imágenes — Universidad Sergio Arboleda.

---

## Compilar

```bash
g++ -O0 -o taller taller.cpp
```

> Requiere solo `g++` (GCC). No se necesita OpenCV, ni CMake, ni ninguna dependencia externa.  
> En Windows: el ejecutable quedará como `taller.exe`.

---

## Ejecutar

```bash
./taller        # Linux / macOS / Git Bash
taller.exe      # Windows CMD o PowerShell
```

El programa arranca con un canvas blanco de 512×512. Usa el menú interactivo para cargar una imagen o crear una de prueba.

---

## Formato de imagen

Se usa **PPM** (Portable Pixel Map), el formato más simple que existe — es texto o binario sin compresión, sin librerías:

- `P3` — PPM en texto (ASCII)
- `P6` — PPM binario (**el que genera este programa**)

Para convertir una imagen normal a PPM en Linux:
```bash
convert foto.jpg foto.ppm        # ImageMagick
ffmpeg -i foto.png foto.ppm      # ffmpeg
```

---

## Menú del programa

```
0. Salir
1. Cargar imagen PPM
2. Guardar imagen PPM
3. Crear imagen de prueba           ← útil para empezar sin tener un archivo
4. [#1] Puntos y Vectores
5. [#2] Líneas y Segmentos
6. [#3] Polígonos
7. [#4] Círculos y Elipses
8. [#5] Transformaciones (matrices)
9. [#6] Procesamiento de Imagen
```

---

## Las 6 secciones del taller

### 1 — Puntos y Vectores

Implementa las operaciones matemáticas base sobre puntos 2D.

| Operación | Fórmula |
|-----------|---------|
| Distancia Euclidiana | `√((x₂−x₁)² + (y₂−y₁)²)` |
| Distancia Manhattan | `|x₂−x₁| + |y₂−y₁|` |
| Punto medio | `((x₁+x₂)/2, (y₁+y₂)/2)` |
| Producto escalar | `u·v = uxvx + uyvy` |
| Mover imagen | Desplaza todos los píxeles por vector `(dx, dy)` |

**Submenú:**
- `a` — Calcular info entre dos puntos (distancias, punto medio, dot product)
- `b` — Mover/desplazar la imagen

---

### 2 — Líneas y Segmentos

- **Bresenham**: dibuja una línea entre dos puntos usando solo aritmética entera (sin flotantes).
- **Detección de bordes**: gradiente en X e Y (`gx = I(x+1,y) − I(x−1,y)`, `gy = I(x,y+1) − I(x,y−1)`), magnitud `√(gx²+gy²)`.

**Submenú:**
- `a` — Dibujar línea Bresenham entre dos puntos con color
- `b` — Detectar bordes (convierte la imagen al mapa de bordes)

---

### 3 — Polígonos

- **Producto cruz 2D** (`cross`): base para orientación y relleno.
- **Área** con la fórmula de Gauss (Shoelace): `A = ½|Σ(xᵢyᵢ₊₁ − xᵢ₊₁yᵢ)|`
- **Relleno** con Ray Casting O(n): lanza un rayo horizontal desde cada píxel y cuenta las aristas que cruza.

**Submenú:**
- `a` — Dibujar contorno del polígono
- `b` — Rellenar el polígono con un color
- `c` — Calcular el área por fórmula de Shoelace

---

### 4 — Círculos y Elipses

Algoritmo del **punto medio** (Midpoint Circle / Midpoint Ellipse):

- **Círculo**: explota la simetría de 8 octantes — solo computa un octante y refleja.
- **Elipse**: dos regiones según la pendiente de la curva.

**Submenú:**
- `a` — Dibujar círculo (centro, radio, color)
- `b` — Dibujar elipse (centro, semi-eje a horizontal, semi-eje b vertical, color)

---

### 5 — Transformaciones (Matrices Homogéneas)

Todas las transformaciones usan **matrices homogéneas 3×3** y **backward mapping**: para cada píxel de destino se calcula el origen en la imagen fuente mediante la inversa analítica de la matriz.

| Transformación | Matriz |
|----------------|--------|
| Traslación `(tx,ty)` | `[[1,0,tx],[0,1,ty],[0,0,1]]` |
| Rotación `θ` | `[[cosθ,−sinθ,0],[sinθ,cosθ,0],[0,0,1]]` |
| Escalado `(sx,sy)` | `[[sx,0,0],[0,sy,0],[0,0,1]]` |

La rotación y el escalado se aplican respecto al **centro** de la imagen. Las matrices se combinan con multiplicación: `M = T · R · T⁻¹`.

**Submenú:**
- `a` — Trasladar la imagen
- `b` — Rotar la imagen (grados)
- `c` — Escalar la imagen

---

### 6 — Procesamiento de Imagen

Combina todo lo anterior para operaciones de nivel imagen.

**Submenú:**
- `a` — **Recortar ROI**: define un polígono, recorta la región (solo los píxeles dentro del polígono) y guarda como nuevo archivo PPM.
- `b` — **Transformar región**: aplica traslación/rotación/escala únicamente dentro de un polígono, dejando el resto de la imagen intacta.
- `c` — **Punto en figura**: verifica si un punto está dentro de un polígono (Ray Casting) y lo marca visualmente en verde (dentro) o rojo (fuera).

---

## Ejemplo de sesión

```
Opcion: 3
Nombre del archivo de prueba (.ppm): imagen.ppm
Dimensiones (ancho alto): 400 300
>> Guardado: imagen.ppm

Opcion: 6
  a) Dibujar contorno
  Subopc: a
  Numero de vertices: 4
  Vertice 0 (x y): 50 50
  Vertice 1 (x y): 350 50
  Vertice 2 (x y): 350 250
  Vertice 3 (x y): 50 250
  Color (R G B, 0-255): 255 0 0
  Poligono dibujado.

Opcion: 7
  a) Dibujar circulo
  Subopc: a
  Centro (x y): 200 150
  Radio: 80
  Color (R G B, 0-255): 0 0 255
  Circulo dibujado.

Opcion: 2
Nombre de archivo (.ppm): resultado.ppm
>> Guardado: resultado.ppm
```

---

## Estructura del código

```
taller.cpp          ← todo en un solo archivo
│
├── struct Point2D  — punto con (x,y) y operaciones vectoriales
├── struct Color    — píxel RGB (uint8_t)
├── struct Image    — matriz de píxeles + set/get con bounds-check
│
├── loadPPM / savePPM          — I/O sin librerías
├── crearImagenPrueba          — genera imagen PPM de gradiente
│
├── [#1] distEuclidiana, distManhattan, puntoMedio, productoEscalar, moverImagen
├── [#2] bresenham, detectarBordes
├── [#3] cross2D, areaPoligono, puntoEnPoligono, dibujarPoligono, rellenarPoligono
├── [#4] dibujarCirculo, dibujarElipse
├── [#5] Mat3, matMul, matTraslacion, matRotacion, matEscala, aplicarTransformacion
└── [#6] recortarROI, transformarRegion
```

---

## Complejidades

| Algoritmo | Complejidad |
|-----------|------------|
| Bresenham | O(max(Δx, Δy)) |
| Detección de bordes | O(W·H) |
| Área Shoelace | O(n) |
| Relleno polígono | O(W·H·n) |
| Punto en polígono | O(n) |
| Círculo (midpoint) | O(r) |
| Elipse (midpoint) | O(a+b) |
| Transformación imagen | O(W·H) |

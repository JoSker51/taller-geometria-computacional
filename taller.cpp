// Taller - Geometria Computacional en Imagenes
// Universidad Sergio Arboleda
// Sin OpenCV. Solo #include <bits/stdc++.h>
// Imagen en formato PPM (P6 binario / P3 ASCII)
//
// Compilar: g++ -O0 -o taller taller.cpp
// Ejecutar: ./taller   (Windows: taller.exe)

#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
// Estructuras base
// ─────────────────────────────────────────────
struct Point2D {
    double x, y;
    Point2D(double x = 0, double y = 0) : x(x), y(y) {}
    Point2D operator+(const Point2D& o) const { return {x + o.x, y + o.y}; }
    Point2D operator-(const Point2D& o) const { return {x - o.x, y - o.y}; }
    Point2D operator*(double s)          const { return {x * s,   y * s}; }
};

struct Color { uint8_t r, g, b; };

// ─────────────────────────────────────────────
// Imagen como matriz de pixeles
// ─────────────────────────────────────────────
struct Image {
    int w, h;
    vector<vector<Color>> px;

    Image() : w(0), h(0) {}
    Image(int w, int h, Color bg = {255, 255, 255}) : w(w), h(h) {
        px.assign(h, vector<Color>(w, bg));
    }

    bool inBounds(int x, int y) const {
        return x >= 0 && x < w && y >= 0 && y < h;
    }
    void set(int x, int y, Color c) {
        if (inBounds(x, y)) px[y][x] = c;
    }
    Color get(int x, int y) const {
        return inBounds(x, y) ? px[y][x] : Color{0, 0, 0};
    }
};

// ─────────────────────────────────────────────
// Cargar / Guardar PPM  (sin librerias externas)
// ─────────────────────────────────────────────
Image loadPPM(const string& path) {
    ifstream f(path, ios::binary);
    if (!f) { cerr << "ERROR: No se puede abrir '" << path << "'\n"; exit(1); }

    string magic;
    f >> magic;
    // Saltar comentarios
    while (f.peek() == '#') f.ignore(4096, '\n');
    int w, h, maxval;
    f >> w >> h >> maxval;
    f.ignore(1);

    Image img(w, h);

    if (magic == "P6") {
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++) {
                uint8_t r, g, b;
                f.read((char*)&r, 1);
                f.read((char*)&g, 1);
                f.read((char*)&b, 1);
                img.px[y][x] = {r, g, b};
            }
    } else if (magic == "P3") {
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++) {
                int r, g, b;
                f >> r >> g >> b;
                img.px[y][x] = {(uint8_t)r, (uint8_t)g, (uint8_t)b};
            }
    } else {
        cerr << "ERROR: formato PPM no soportado (" << magic << "). Use P3 o P6.\n";
        exit(1);
    }
    return img;
}

void savePPM(const Image& img, const string& path) {
    ofstream f(path, ios::binary);
    if (!f) { cerr << "ERROR: No se puede escribir '" << path << "'\n"; return; }
    f << "P6\n" << img.w << " " << img.h << "\n255\n";
    for (int y = 0; y < img.h; y++)
        for (int x = 0; x < img.w; x++) {
            f.put(img.px[y][x].r);
            f.put(img.px[y][x].g);
            f.put(img.px[y][x].b);
        }
    cout << "  >> Guardado: " << path << "\n";
}

// Crea una imagen PPM de prueba con gradiente de color
void crearImagenPrueba(const string& path, int w = 400, int h = 300) {
    Image img(w, h);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            img.px[y][x] = {(uint8_t)(x * 255 / w),
                            (uint8_t)(y * 255 / h),
                            (uint8_t)((x + y) * 255 / (w + h))};
    savePPM(img, path);
    cout << "  Imagen de prueba creada: " << path << " (" << w << "x" << h << ")\n";
}

// ─────────────────────────────────────────────
// ### 1. PUNTOS Y VECTORES
// ─────────────────────────────────────────────
double distEuclidiana(Point2D p, Point2D q) {
    return sqrt((p.x-q.x)*(p.x-q.x) + (p.y-q.y)*(p.y-q.y));
}
double distManhattan(Point2D p, Point2D q) {
    return abs(p.x-q.x) + abs(p.y-q.y);
}
Point2D puntoMedio(Point2D p, Point2D q) {
    return {(p.x+q.x)/2.0, (p.y+q.y)/2.0};
}
double productoEscalar(Point2D u, Point2D v) {
    return u.x*v.x + u.y*v.y;
}

// Desplazar todos los pixeles de la imagen por vector (dx, dy)
Image moverImagen(const Image& src, int dx, int dy) {
    Image dst(src.w, src.h, {0, 0, 0});
    for (int y = 0; y < src.h; y++)
        for (int x = 0; x < src.w; x++) {
            int nx = x + dx, ny = y + dy;
            if (dst.inBounds(nx, ny))
                dst.px[ny][nx] = src.px[y][x];
        }
    return dst;
}

void menu_puntosVectores(Image& img) {
    cout << "\n  a) Info entre dos puntos\n";
    cout << "  b) Mover imagen por vector\n";
    cout << "  Subopc: ";
    char sub; cin >> sub;

    if (sub == 'a') {
        Point2D a, b;
        cout << "  Punto A (x y): "; cin >> a.x >> a.y;
        cout << "  Punto B (x y): "; cin >> b.x >> b.y;
        cout << "  Dist. Euclidiana : " << distEuclidiana(a, b) << "\n";
        cout << "  Dist. Manhattan  : " << distManhattan(a, b)  << "\n";
        auto m = puntoMedio(a, b);
        cout << "  Punto medio      : (" << m.x << ", " << m.y << ")\n";
        cout << "  Prod. escalar AB : " << productoEscalar(b-a, b-a) << "\n";
    } else if (sub == 'b') {
        int dx, dy;
        cout << "  Desplazamiento (dx dy): "; cin >> dx >> dy;
        img = moverImagen(img, dx, dy);
        cout << "  Imagen desplazada (" << dx << ", " << dy << ").\n";
    }
}

// ─────────────────────────────────────────────
// ### 2. LINEAS Y SEGMENTOS
// ─────────────────────────────────────────────

// Algoritmo de Bresenham — sin flotantes
void bresenham(Image& img, int x0, int y0, int x1, int y1, Color c) {
    int dx = abs(x1-x0), dy = abs(y1-y0);
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx - dy;
    while (true) {
        img.set(x0, y0, c);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x0 += sx; }
        if (e2 <  dx) { err += dx; y0 += sy; }
    }
}

// Deteccion de bordes: gradiente de Sobel simplificado (sin OpenCV)
Image detectarBordes(const Image& src) {
    Image dst(src.w, src.h, {0, 0, 0});
    auto gris = [&](int x, int y) -> int {
        Color c = src.get(x, y);
        return (c.r * 299 + c.g * 587 + c.b * 114) / 1000;
    };
    for (int y = 1; y < src.h - 1; y++)
        for (int x = 1; x < src.w - 1; x++) {
            int gx = gris(x+1,y) - gris(x-1,y);
            int gy = gris(x,y+1) - gris(x,y-1);
            int mag = min(255, (int)sqrt((double)(gx*gx + gy*gy)));
            uint8_t v = (uint8_t)mag;
            dst.px[y][x] = {v, v, v};
        }
    return dst;
}

void menu_lineas(Image& img) {
    cout << "\n  a) Dibujar linea (Bresenham)\n";
    cout << "  b) Detectar bordes\n";
    cout << "  Subopc: ";
    char sub; cin >> sub;

    if (sub == 'a') {
        int x0, y0, x1, y1;
        cout << "  Punto inicio (x y): "; cin >> x0 >> y0;
        cout << "  Punto fin    (x y): "; cin >> x1 >> y1;
        int r, g, b;
        cout << "  Color (R G B): "; cin >> r >> g >> b;
        bresenham(img, x0, y0, x1, y1, {(uint8_t)r, (uint8_t)g, (uint8_t)b});
        cout << "  Linea Bresenham dibujada.\n";
    } else if (sub == 'b') {
        img = detectarBordes(img);
        cout << "  Bordes detectados (imagen convertida).\n";
    }
}

// ─────────────────────────────────────────────
// ### 3. POLIGONOS
// ─────────────────────────────────────────────

// Producto cruz 2D — base de todo
double cross2D(Point2D O, Point2D A, Point2D B) {
    return (A.x-O.x)*(B.y-O.y) - (A.y-O.y)*(B.x-O.x);
}

// Area por formula de Gauss (Shoelace)
double areaPoligono(const vector<Point2D>& poly) {
    int n = (int)poly.size();
    double area = 0;
    for (int i = 0; i < n; i++) {
        int j = (i+1) % n;
        area += poly[i].x * poly[j].y;
        area -= poly[j].x * poly[i].y;
    }
    return abs(area) / 2.0;
}

// Punto dentro de poligono — Ray Casting O(n)
bool puntoEnPoligono(Point2D p, const vector<Point2D>& poly) {
    int n = (int)poly.size(), cnt = 0;
    for (int i = 0; i < n; i++) {
        Point2D a = poly[i], b = poly[(i+1)%n];
        if ((a.y <= p.y && b.y > p.y) || (b.y <= p.y && a.y > p.y)) {
            double xInt = a.x + (p.y - a.y) / (b.y - a.y) * (b.x - a.x);
            if (p.x < xInt) cnt++;
        }
    }
    return cnt % 2 == 1;
}

void dibujarPoligono(Image& img, const vector<Point2D>& poly, Color c) {
    int n = (int)poly.size();
    for (int i = 0; i < n; i++) {
        int j = (i+1) % n;
        bresenham(img,
            (int)poly[i].x, (int)poly[i].y,
            (int)poly[j].x, (int)poly[j].y, c);
    }
}

void rellenarPoligono(Image& img, const vector<Point2D>& poly, Color c) {
    int xmin = img.w, xmax = 0, ymin = img.h, ymax = 0;
    for (auto& p : poly) {
        xmin = min(xmin, (int)p.x); xmax = max(xmax, (int)p.x);
        ymin = min(ymin, (int)p.y); ymax = max(ymax, (int)p.y);
    }
    for (int y = max(0,ymin); y <= min(img.h-1,ymax); y++)
        for (int x = max(0,xmin); x <= min(img.w-1,xmax); x++)
            if (puntoEnPoligono({(double)x, (double)y}, poly))
                img.set(x, y, c);
}

vector<Point2D> leerPoligono() {
    int n;
    cout << "  Numero de vertices: "; cin >> n;
    vector<Point2D> poly(n);
    for (int i = 0; i < n; i++) {
        cout << "  Vertice " << i << " (x y): ";
        cin >> poly[i].x >> poly[i].y;
    }
    return poly;
}

Color leerColor() {
    int r, g, b;
    cout << "  Color (R G B, 0-255): "; cin >> r >> g >> b;
    return {(uint8_t)r, (uint8_t)g, (uint8_t)b};
}

void menu_poligonos(Image& img) {
    cout << "\n  a) Dibujar contorno\n";
    cout << "  b) Rellenar\n";
    cout << "  c) Calcular area\n";
    cout << "  Subopc: ";
    char sub; cin >> sub;

    if (sub == 'a') {
        auto poly = leerPoligono();
        auto c    = leerColor();
        dibujarPoligono(img, poly, c);
        cout << "  Poligono dibujado.\n";
    } else if (sub == 'b') {
        auto poly = leerPoligono();
        auto c    = leerColor();
        rellenarPoligono(img, poly, c);
        cout << "  Poligono rellenado.\n";
    } else if (sub == 'c') {
        auto poly = leerPoligono();
        cout << "  Area (Shoelace) = " << areaPoligono(poly) << " px^2\n";
    }
}

// ─────────────────────────────────────────────
// ### 4. CIRCULOS Y ELIPSES
// ─────────────────────────────────────────────

// Algoritmo del punto medio para circulo
void dibujarCirculo(Image& img, int cx, int cy, int r, Color c) {
    int x = 0, y = r;
    int d = 1 - r;
    auto plot8 = [&](int px, int py) {
        img.set(cx+px, cy+py, c); img.set(cx-px, cy+py, c);
        img.set(cx+px, cy-py, c); img.set(cx-px, cy-py, c);
        img.set(cx+py, cy+px, c); img.set(cx-py, cy+px, c);
        img.set(cx+py, cy-px, c); img.set(cx-py, cy-px, c);
    };
    while (x <= y) {
        plot8(x, y);
        if (d < 0) d += 2*x + 3;
        else      { d += 2*(x-y) + 5; y--; }
        x++;
    }
}

// Algoritmo del punto medio para elipse
void dibujarElipse(Image& img, int cx, int cy, int a, int b, Color c) {
    long long a2 = (long long)a*a, b2 = (long long)b*b;
    int x = 0, y = b;
    long long d = b2 - a2*b + a2/4;
    auto plot4 = [&](int px, int py) {
        img.set(cx+px, cy+py, c); img.set(cx-px, cy+py, c);
        img.set(cx+px, cy-py, c); img.set(cx-px, cy-py, c);
    };
    // Region 1
    while (2*b2*x < 2*a2*y) {
        plot4(x, y);
        if (d < 0) d += b2*(2*x + 3);
        else      { d += b2*(2*x + 3) + a2*(-2*y + 2); y--; }
        x++;
    }
    // Region 2
    d = (long long)(b2*(x+0.5)*(x+0.5) + a2*(y-1)*(y-1) - a2*b2);
    while (y >= 0) {
        plot4(x, y);
        if (d > 0) d += a2*(-2*y + 3);
        else      { d += b2*(2*x + 2) + a2*(-2*y + 3); x++; }
        y--;
    }
}

void menu_circulos(Image& img) {
    cout << "\n  a) Dibujar circulo\n";
    cout << "  b) Dibujar elipse\n";
    cout << "  Subopc: ";
    char sub; cin >> sub;

    if (sub == 'a') {
        int cx, cy, r;
        cout << "  Centro (x y): "; cin >> cx >> cy;
        cout << "  Radio: ";        cin >> r;
        auto c = leerColor();
        dibujarCirculo(img, cx, cy, r, c);
        cout << "  Circulo dibujado.\n";
    } else if (sub == 'b') {
        int cx, cy, a, b;
        cout << "  Centro (x y): ";          cin >> cx >> cy;
        cout << "  Semi-eje horizontal (a): "; cin >> a;
        cout << "  Semi-eje vertical   (b): "; cin >> b;
        auto c = leerColor();
        dibujarElipse(img, cx, cy, a, b, c);
        cout << "  Elipse dibujada.\n";
    }
}

// ─────────────────────────────────────────────
// ### 5. TRANSFORMACIONES (matrices homogeneas 3x3)
// ─────────────────────────────────────────────
typedef array<array<double,3>,3> Mat3;

Mat3 identidad() {
    return {{{1,0,0},{0,1,0},{0,0,1}}};
}

Mat3 matMul(const Mat3& A, const Mat3& B) {
    Mat3 C{};
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            for (int k = 0; k < 3; k++)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

Point2D aplicarMat(const Mat3& M, Point2D p) {
    return { M[0][0]*p.x + M[0][1]*p.y + M[0][2],
             M[1][0]*p.x + M[1][1]*p.y + M[1][2] };
}

Mat3 matTraslacion(double tx, double ty) {
    return {{{1,0,tx},{0,1,ty},{0,0,1}}};
}

Mat3 matRotacion(double rad) {
    double c = cos(rad), s = sin(rad);
    return {{{c,-s,0},{s,c,0},{0,0,1}}};
}

Mat3 matEscala(double sx, double sy) {
    return {{{sx,0,0},{0,sy,0},{0,0,1}}};
}

// Rotacion alrededor de punto arbitrario C=(cx,cy)
Mat3 rotacionEnPunto(double cx, double cy, double rad) {
    return matMul(matTraslacion(cx,cy),
           matMul(matRotacion(rad),
                  matTraslacion(-cx,-cy)));
}

// Backward mapping: para cada px de destino, calcula el origen en src
Image aplicarTransformacion(const Image& src, const Mat3& M) {
    double a = M[0][0], b = M[0][1], tx = M[0][2];
    double c = M[1][0], d = M[1][1], ty = M[1][2];
    double det = a*d - b*c;
    if (abs(det) < 1e-10) { cerr << "Matriz singular.\n"; return src; }
    // Inversa analitica
    Mat3 inv = {{{ d/det, -b/det, (b*ty - d*tx)/det},
                  {-c/det,  a/det, (c*tx - a*ty)/det},
                  {     0,      0,                 1}}};
    Image dst(src.w, src.h, {0, 0, 0});
    for (int y = 0; y < src.h; y++)
        for (int x = 0; x < src.w; x++) {
            Point2D sp = aplicarMat(inv, {(double)x, (double)y});
            int sx = (int)round(sp.x), sy = (int)round(sp.y);
            if (src.inBounds(sx, sy))
                dst.px[y][x] = src.px[sy][sx];
        }
    return dst;
}

void menu_transformaciones(Image& img) {
    cout << "\n  a) Trasladar imagen\n";
    cout << "  b) Rotar imagen (alrededor del centro)\n";
    cout << "  c) Escalar imagen\n";
    cout << "  Subopc: ";
    char sub; cin >> sub;

    if (sub == 'a') {
        double tx, ty;
        cout << "  Traslacion (tx ty): "; cin >> tx >> ty;
        img = aplicarTransformacion(img, matTraslacion(tx, ty));
        cout << "  Imagen trasladada.\n";
    } else if (sub == 'b') {
        double ang;
        cout << "  Angulo en grados: "; cin >> ang;
        double rad = ang * M_PI / 180.0;
        double cx = img.w / 2.0, cy = img.h / 2.0;
        img = aplicarTransformacion(img, rotacionEnPunto(cx, cy, rad));
        cout << "  Imagen rotada " << ang << " grados.\n";
    } else if (sub == 'c') {
        double sx, sy;
        cout << "  Factor escala (sx sy): "; cin >> sx >> sy;
        double cx = img.w / 2.0, cy = img.h / 2.0;
        // Escalar respecto al centro
        Mat3 M = matMul(matTraslacion(cx, cy),
                 matMul(matEscala(sx, sy),
                        matTraslacion(-cx, -cy)));
        img = aplicarTransformacion(img, M);
        cout << "  Imagen escalada x(" << sx << ", " << sy << ").\n";
    }
}

// ─────────────────────────────────────────────
// ### 6. PROCESAMIENTO DE IMAGEN
// ─────────────────────────────────────────────

// Recortar ROI usando bounding box del poligono, solo pixels dentro
Image recortarROI(const Image& src, const vector<Point2D>& poly) {
    int xmin = src.w, xmax = 0, ymin = src.h, ymax = 0;
    for (auto& p : poly) {
        xmin = min(xmin,(int)p.x); xmax = max(xmax,(int)p.x);
        ymin = min(ymin,(int)p.y); ymax = max(ymax,(int)p.y);
    }
    xmin = max(0,xmin); ymin = max(0,ymin);
    xmax = min(src.w-1,xmax); ymax = min(src.h-1,ymax);
    int nw = xmax-xmin+1, nh = ymax-ymin+1;
    Image roi(nw, nh, {0, 0, 0});
    for (int y = ymin; y <= ymax; y++)
        for (int x = xmin; x <= xmax; x++)
            if (puntoEnPoligono({(double)x,(double)y}, poly))
                roi.px[y-ymin][x-xmin] = src.px[y][x];
    return roi;
}

// Aplicar transformacion SOLO dentro de un poligono (backward mapping sobre la region)
Image transformarRegion(const Image& src, const vector<Point2D>& poly, const Mat3& M) {
    double a=M[0][0],b=M[0][1],tx=M[0][2];
    double c=M[1][0],d=M[1][1],ty=M[1][2];
    double det = a*d - b*c;
    if (abs(det) < 1e-10) return src;
    Mat3 inv = {{{ d/det,-b/det,(b*ty-d*tx)/det},
                  {-c/det, a/det,(c*tx-a*ty)/det},
                  {0,0,1}}};
    Image dst = src;
    for (int y = 0; y < src.h; y++)
        for (int x = 0; x < src.w; x++) {
            if (!puntoEnPoligono({(double)x,(double)y}, poly)) continue;
            Point2D sp = aplicarMat(inv, {(double)x,(double)y});
            int sx = (int)round(sp.x), sy = (int)round(sp.y);
            if (src.inBounds(sx, sy))
                dst.px[y][x] = src.px[sy][sx];
        }
    return dst;
}

void menu_procesamiento(Image& img) {
    cout << "\n  a) Recortar ROI (poligono) -> nuevo archivo\n";
    cout << "  b) Aplicar transformacion solo a una region\n";
    cout << "  c) Verificar si un punto esta dentro de una figura\n";
    cout << "  Subopc: ";
    char sub; cin >> sub;

    if (sub == 'a') {
        auto poly = leerPoligono();
        Image roi = recortarROI(img, poly);
        string path;
        cout << "  Guardar ROI como (.ppm): "; cin >> path;
        savePPM(roi, path);
        cout << "  ROI recortado: " << roi.w << "x" << roi.h << "\n";
    } else if (sub == 'b') {
        auto poly = leerPoligono();
        cout << "  Transformacion: 1)Trasladar  2)Rotar  3)Escalar: ";
        int t; cin >> t;
        Mat3 M = identidad();
        if (t == 1) {
            double dtx, dty;
            cout << "  tx ty: "; cin >> dtx >> dty;
            M = matTraslacion(dtx, dty);
        } else if (t == 2) {
            double ang;
            cout << "  Angulo grados: "; cin >> ang;
            ang = ang * M_PI / 180.0;
            M = rotacionEnPunto(img.w/2.0, img.h/2.0, ang);
        } else {
            double sx, sy;
            cout << "  sx sy: "; cin >> sx >> sy;
            M = matEscala(sx, sy);
        }
        img = transformarRegion(img, poly, M);
        cout << "  Region transformada.\n";
    } else if (sub == 'c') {
        auto poly = leerPoligono();
        Point2D p;
        cout << "  Punto a verificar (x y): "; cin >> p.x >> p.y;
        bool dentro = puntoEnPoligono(p, poly);
        cout << "  El punto (" << p.x << ", " << p.y << ") esta "
             << (dentro ? "DENTRO" : "FUERA") << " del poligono.\n";
        // Visualmente marcarlo en la imagen
        int ix = (int)p.x, iy = (int)p.y;
        Color marca = dentro ? Color{0,255,0} : Color{255,0,0};
        for (int dy = -3; dy <= 3; dy++)
            for (int dx = -3; dx <= 3; dx++)
                img.set(ix+dx, iy+dy, marca);
        cout << "  (Punto marcado en la imagen: verde=dentro, rojo=fuera)\n";
    }
}

// ─────────────────────────────────────────────
// Menu principal
// ─────────────────────────────────────────────
void imprimirMenu() {
    cout << "\n╔══════════════════════════════════════════╗\n";
    cout <<   "║   TALLER - Geometria Computacional       ║\n";
    cout <<   "║   Universidad Sergio Arboleda            ║\n";
    cout <<   "╠══════════════════════════════════════════╣\n";
    cout <<   "║  0. Salir                                ║\n";
    cout <<   "║  1. Cargar imagen PPM                    ║\n";
    cout <<   "║  2. Guardar imagen PPM                   ║\n";
    cout <<   "║  3. Crear imagen de prueba               ║\n";
    cout <<   "║  4. [#1] Puntos y Vectores               ║\n";
    cout <<   "║  5. [#2] Lineas y Segmentos (Bresenham)  ║\n";
    cout <<   "║  6. [#3] Poligonos                       ║\n";
    cout <<   "║  7. [#4] Circulos y Elipses              ║\n";
    cout <<   "║  8. [#5] Transformaciones (matrices)     ║\n";
    cout <<   "║  9. [#6] Procesamiento de Imagen         ║\n";
    cout <<   "╚══════════════════════════════════════════╝\n";
    cout << "Opcion: ";
}

int main() {
    cout << "Taller de Geometria Computacional en Imagenes\n";
    cout << "Canvas inicial: 512x512 blanco. Use opcion 1 para cargar una imagen.\n";

    Image img(512, 512, {255, 255, 255});
    string archivoActual = "salida.ppm";
    int op;

    do {
        imprimirMenu();
        cin >> op;

        switch (op) {
        case 0:
            cout << "Saliendo...\n";
            break;

        case 1: {
            cout << "  Ruta del archivo PPM: "; cin >> archivoActual;
            img = loadPPM(archivoActual);
            cout << "  Cargado: " << img.w << "x" << img.h << " pixeles.\n";
            break;
        }

        case 2: {
            cout << "  Nombre de archivo (.ppm): "; cin >> archivoActual;
            savePPM(img, archivoActual);
            break;
        }

        case 3: {
            cout << "  Nombre del archivo de prueba (.ppm): "; cin >> archivoActual;
            int w, h;
            cout << "  Dimensiones (ancho alto): "; cin >> w >> h;
            crearImagenPrueba(archivoActual, w, h);
            img = loadPPM(archivoActual);
            cout << "  Imagen cargada como canvas actual.\n";
            break;
        }

        case 4: menu_puntosVectores(img); break;
        case 5: menu_lineas(img);         break;
        case 6: menu_poligonos(img);      break;
        case 7: menu_circulos(img);       break;
        case 8: menu_transformaciones(img); break;
        case 9: menu_procesamiento(img);  break;

        default:
            cout << "  Opcion invalida.\n";
        }
    } while (op != 0);

    return 0;
}

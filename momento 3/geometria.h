#ifndef GEOMETRIA_H
#define GEOMETRIA_H

#include <vector>

inline constexpr double pi = 3.14159265358979323846;
inline constexpr double ancho_vista = 960.0;
inline constexpr double alto_vista = 560.0;

struct punto
{
    double x = 0.0;
    double y = 0.0;
};

struct rectangulo
{
    double x;
    double y;
    double ancho;
    double alto;

    double derecha() const;
    double abajo() const;
    bool contiene(punto p) const;
    rectangulo ampliado(double radio) const;
};

punto operator+(punto a, punto b);
punto operator-(punto a, punto b);
punto operator*(punto p, double factor);
double producto(punto a, punto b);
double norma(punto p);
double distancia(punto a, punto b);
punto direccion(double angulo);
punto unitario(punto p);
punto acercar(punto desde, punto hacia, double paso);
bool corta_segmento(const rectangulo& r, punto inicio, punto final);
bool linea_libre(punto inicio, punto final, const std::vector<rectangulo>& paredes, double margen = 0.0);
bool dentro_de_cono(punto origen, punto objetivo, double angulo, double alcance, double apertura);

#endif

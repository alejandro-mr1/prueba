#ifndef GEOMETRIA_H
#define GEOMETRIA_H

#include <algorithm>
#include <cmath>
#include <vector>

inline constexpr double pi = 3.14159265358979323846;
inline constexpr double ancho_vista = 960.0;
inline constexpr double alto_vista = 560.0;

struct punto
{
    double x = 0.0;
    double y = 0.0;
};

inline punto operator+(punto a, punto b)
{
    return {a.x + b.x, a.y + b.y};
}
inline punto operator-(punto a, punto b)
{
    return {a.x - b.x, a.y - b.y};
}
inline punto operator*(punto p, double factor)
{
    return {p.x * factor, p.y * factor};
}
inline double producto(punto a, punto b)
{
    return a.x * b.x + a.y * b.y;
}
inline double norma(punto p)
{
    return std::hypot(p.x, p.y);
}
inline double distancia(punto a, punto b)
{
    return norma(a - b);
}
inline punto direccion(double angulo)
{
    return {std::cos(angulo), std::sin(angulo)};
}

inline punto unitario(punto p)
{
    const double longitud = norma(p);
    if (longitud > 0.0001)
    {
        return p * (1.0 / longitud);
    }
    return punto{};
}

inline punto acercar(punto desde, punto hacia, double paso)
{
    const punto diferencia = hacia - desde;
    const double longitud = norma(diferencia);
    if (longitud <= paso)
    {
        return hacia;
    }
    return desde + diferencia * (paso / longitud);
}

struct rectangulo
{
    double x;
    double y;
    double ancho;
    double alto;

    double derecha() const
    {
        return x + ancho;
    }
    double abajo() const
    {
        return y + alto;
    }
    bool contiene(punto p) const
    {
        return p.x >= x && p.x <= derecha() && p.y >= y && p.y <= abajo();
    }
    rectangulo ampliado(double radio) const
    {
        return {x - radio, y - radio, ancho + 2 * radio, alto + 2 * radio};
    }
};

inline bool corta_segmento(const rectangulo& r, punto inicio, punto final)
{
    const punto d = final - inicio;
    double entrada = 0.0;
    double salida = 1.0;
    const auto recortar = [&](double posicion, double delta, double minimo, double maximo)
    {
        if (std::abs(delta) < 0.0001)
        {
            return posicion >= minimo && posicion <= maximo;
        }
        const double a = (minimo - posicion) / delta;
        const double b = (maximo - posicion) / delta;
        entrada = std::max(entrada, std::min(a, b));
        salida = std::min(salida, std::max(a, b));
        return entrada <= salida;
    };
    return recortar(inicio.x, d.x, r.x, r.derecha()) && recortar(inicio.y, d.y, r.y, r.abajo());
}

inline bool linea_libre(punto inicio, punto final, const std::vector<rectangulo>& paredes, double margen = 0.0)
{
    return std::none_of(paredes.begin(), paredes.end(),
                        [&](const rectangulo& pared)
                        {
                            return corta_segmento(pared.ampliado(margen), inicio, final);
                        });
}

inline bool dentro_de_cono(punto origen, punto objetivo, double angulo, double alcance, double apertura)
{
    const punto delta = objetivo - origen;
    const double longitud = norma(delta);
    return longitud <= alcance && producto(delta, direccion(angulo)) >= longitud * std::cos(apertura);
}

#endif

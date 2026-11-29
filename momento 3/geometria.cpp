#include "geometria.h"

#include <algorithm>
#include <cmath>

punto operator+(punto a, punto b)
{
    return {a.x + b.x, a.y + b.y};
}

punto operator-(punto a, punto b)
{
    return {a.x - b.x, a.y - b.y};
}

punto operator*(punto p, double factor)
{
    return {p.x * factor, p.y * factor};
}

double producto(punto a, punto b)
{
    return a.x * b.x + a.y * b.y;
}

double norma(punto p)
{
    return std::hypot(p.x, p.y);
}

double distancia(punto a, punto b)
{
    return norma(a - b);
}

punto direccion(double angulo)
{
    return {std::cos(angulo), std::sin(angulo)};
}

punto unitario(punto p)
{
    const double longitud = norma(p);
    if (longitud > 0.0001)
    {
        return p * (1.0 / longitud);
    }
    return punto{};
}

punto acercar(punto desde, punto hacia, double paso)
{
    const punto diferencia = hacia - desde;
    const double longitud = norma(diferencia);
    if (longitud <= paso)
    {
        return hacia;
    }
    return desde + diferencia * (paso / longitud);
}

double rectangulo::derecha() const
{
    return x + ancho;
}

double rectangulo::abajo() const
{
    return y + alto;
}

bool rectangulo::contiene(punto p) const
{
    return p.x >= x && p.x <= derecha() && p.y >= y && p.y <= abajo();
}

rectangulo rectangulo::ampliado(double radio) const
{
    return {x - radio, y - radio, ancho + 2 * radio, alto + 2 * radio};
}

bool corta_segmento(const rectangulo& r, punto inicio, punto final)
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

bool linea_libre(punto inicio, punto final, const std::vector<rectangulo>& paredes, double margen)
{
    return std::none_of(paredes.begin(), paredes.end(),
                        [&](const rectangulo& pared)
                        {
                            return corta_segmento(pared.ampliado(margen), inicio, final);
                        });
}

bool dentro_de_cono(punto origen, punto objetivo, double angulo, double alcance, double apertura)
{
    const punto delta = objetivo - origen;
    const double longitud = norma(delta);
    return longitud <= alcance && producto(delta, direccion(angulo)) >= longitud * std::cos(apertura);
}

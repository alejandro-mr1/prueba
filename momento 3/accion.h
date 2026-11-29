#ifndef ACCION_H
#define ACCION_H

#include "geometria.h"

#include <cstddef>
#include <vector>

class accion
{
public:
    punto avanzar(punto desde, punto hacia, double rapidez, double dt, const std::vector<rectangulo>& paredes);
    void reiniciar();

private:
    std::vector<punto> m_ruta;
    punto m_destino{};
    std::size_t m_siguiente = 0;
    double m_espera = 0.0;
};

#endif

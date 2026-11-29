#ifndef PENDULO_H
#define PENDULO_H

#include "geometria.h"

class pendulo
{
public:
    pendulo(punto anclaje, punto posicion, punto velocidad, double rapidez_minima, int orientacion);
    void avanzar(double gravedad, double dt);
    punto posicion() const;
    punto velocidad() const;
    punto anclaje() const;
    double longitud() const;

private:
    punto m_anclaje;
    double m_longitud;
    double m_angulo;
    double m_rapidez_angular;
};

#endif

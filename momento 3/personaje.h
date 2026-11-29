#ifndef PERSONAJE_H
#define PERSONAJE_H

#include "geometria.h"

class personaje
{
public:
    explicit personaje(punto posicion);
    virtual ~personaje();
    punto posicion() const;
    punto velocidad() const;
    int orientacion() const;
    void trasladar(punto posicion, punto velocidad = {});

private:
    punto m_posicion;
    punto m_velocidad;
    int m_orientacion = 1;
};

#endif

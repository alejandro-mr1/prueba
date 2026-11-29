#include "personaje.h"

#include <cmath>

personaje::personaje(punto posicion) : m_posicion(posicion)
{
}

personaje::~personaje() = default;

punto personaje::posicion() const
{
    return m_posicion;
}

punto personaje::velocidad() const
{
    return m_velocidad;
}

int personaje::orientacion() const
{
    return m_orientacion;
}

void personaje::trasladar(punto posicion, punto velocidad)
{
    m_posicion = posicion;
    m_velocidad = velocidad;
    if (std::abs(velocidad.x) > 0.01)
    {
        if (velocidad.x < 0.0)
        {
            m_orientacion = -1;
        }
        else
        {
            m_orientacion = 1;
        }
    }
}

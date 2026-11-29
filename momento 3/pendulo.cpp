#include "pendulo.h"

#include <cmath>
#include <stdexcept>

pendulo::pendulo(punto anclaje, punto posicion_inicial, punto velocidad_inicial, double rapidez_minima,
                 int orientacion)
    : m_anclaje(anclaje), m_longitud(distancia(anclaje, posicion_inicial)),
      m_angulo(std::atan2(posicion_inicial.x - anclaje.x, posicion_inicial.y - anclaje.y))
{
    if (!std::isfinite(m_longitud) || m_longitud < 1.0)
    {
        throw std::invalid_argument("La cuerda del gancho necesita una longitud válida.");
    }
    const punto tangente{std::cos(m_angulo), -std::sin(m_angulo)};
    const double velocidad_tangencial = producto(velocidad_inicial, tangente);
    m_rapidez_angular = velocidad_tangencial / m_longitud;
    if (std::abs(m_rapidez_angular) < rapidez_minima)
    {
        m_rapidez_angular = rapidez_minima * orientacion;
    }
}

void pendulo::avanzar(double gravedad, double dt)
{
    const double aceleracion_angular = (gravedad / m_longitud) * std::sin(m_angulo);
    m_rapidez_angular -= aceleracion_angular * dt;
    m_angulo += m_rapidez_angular * dt;
}

punto pendulo::posicion() const
{
    const punto direccion_radial{std::sin(m_angulo), std::cos(m_angulo)};
    const punto desplazamiento = direccion_radial * m_longitud;
    return m_anclaje + desplazamiento;
}

punto pendulo::velocidad() const
{
    const punto tangente{std::cos(m_angulo), -std::sin(m_angulo)};
    const double velocidad_tangencial = m_longitud * m_rapidez_angular;
    return tangente * velocidad_tangencial;
}

punto pendulo::anclaje() const
{
    return m_anclaje;
}

double pendulo::longitud() const
{
    return m_longitud;
}

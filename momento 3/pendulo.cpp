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
    m_rapidez_angular = producto(velocidad_inicial, {std::cos(m_angulo), -std::sin(m_angulo)}) / m_longitud;
    if (std::abs(m_rapidez_angular) < rapidez_minima)
    {
        m_rapidez_angular = rapidez_minima * orientacion;
    }
}

void pendulo::avanzar(double gravedad, double dt)
{
    m_rapidez_angular -= (gravedad / m_longitud) * std::sin(m_angulo) * dt;
    m_angulo += m_rapidez_angular * dt;
}

punto pendulo::posicion() const
{
    return m_anclaje + punto{std::sin(m_angulo), std::cos(m_angulo)} * m_longitud;
}

punto pendulo::velocidad() const
{
    return punto{std::cos(m_angulo), -std::sin(m_angulo)} * (m_longitud * m_rapidez_angular);
}

punto pendulo::anclaje() const
{
    return m_anclaje;
}

double pendulo::longitud() const
{
    return m_longitud;
}

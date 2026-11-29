#include "batman.h"

#include <algorithm>

batman::batman(punto posicion) : personaje(posicion)
{
}

double batman::detective_restante() const
{
    return m_detective;
}

double batman::espera_detective() const
{
    return m_espera_detective;
}

int batman::evidencias() const
{
    return m_evidencias;
}

int batman::detecciones() const
{
    return m_detecciones;
}

void batman::recoger_evidencia()
{
    ++m_evidencias;
}

void batman::registrar_deteccion()
{
    ++m_detecciones;
}

void batman::actualizar_habilidades(double dt)
{
    m_detective = std::max(0.0, m_detective - dt);
    m_espera_detective = std::max(0.0, m_espera_detective - dt);
}

bool batman::activar_detective()
{
    if (m_espera_detective > 0.0)
    {
        return false;
    }
    m_detective = 8.0;
    m_espera_detective = 13.0;
    return true;
}

void batman::cancelar_detective()
{
    m_detective = 0.0;
    m_espera_detective = 0.0;
}

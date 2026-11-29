#include "partida.h"

#include "infiltracion.h"
#include "rescate.h"

void partida::iniciar()
{
    m_nivel = std::make_unique<infiltracion>();
    m_pantalla = pantalla::jugando;
}

void partida::continuar_mision()
{
    if (m_pantalla == pantalla::transicion)
    {
        m_nivel = std::make_unique<rescate>();
        m_pantalla = pantalla::jugando;
    }
}

void partida::reiniciar_nivel()
{
    if (rescate_activo())
    {
        m_nivel = std::make_unique<rescate>();
        m_pantalla = pantalla::jugando;
    }
    else if (infiltracion_activa())
    {
        iniciar();
    }
}

void partida::volver_al_menu()
{
    m_nivel.reset();
    m_pantalla = pantalla::menu;
}

void partida::actualizar(const entrada& controles, double dt, std::vector<evento>& eventos)
{
    if (m_pantalla != pantalla::jugando)
    {
        return;
    }
    m_nivel->actualizar(controles, dt, eventos);
    switch (m_nivel->resultado_actual())
    {
    case resultado::victoria:
        if (infiltracion_activa())
        {
            m_pantalla = pantalla::transicion;
        }
        else
        {
            m_pantalla = pantalla::victoria;
        }
        break;
    case resultado::derrota:
        m_pantalla = pantalla::derrota;
        break;
    case resultado::en_curso:
        break;
    }
}

pantalla partida::pantalla_actual() const
{
    return m_pantalla;
}

const infiltracion* partida::infiltracion_activa() const
{
    return dynamic_cast<const infiltracion*>(m_nivel.get());
}
const rescate* partida::rescate_activo() const
{
    return dynamic_cast<const rescate*>(m_nivel.get());
}

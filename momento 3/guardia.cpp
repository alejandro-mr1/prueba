#include "guardia.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace
{
const std::array<punto, 3> puntos_zona{{{185, 355}, {483, 115}, {785, 307}}};
}

guardia::guardia(punto inicio, std::vector<punto> patrulla, bool aprende)
    : personaje(inicio), m_inicio(inicio), m_patrulla(std::move(patrulla)), m_aprende(aprende)
{
    if (m_patrulla.empty())
    {
        throw std::invalid_argument("Un guardia necesita al menos un punto de patrulla.");
    }
    reiniciar_patrulla();
}

conducta guardia::conducta_actual() const
{
    return m_conducta;
}

double guardia::angulo() const
{
    return m_angulo;
}

double guardia::contacto() const
{
    return m_contacto;
}

const aprendizaje& guardia::obtener_aprendizaje() const
{
    return m_aprendizaje;
}

bool guardia::aprende() const
{
    return m_aprende;
}

punto guardia::objetivo_patrulla()
{
    if (!m_desvio && m_punto_patrulla == m_patrulla.size() && m_aprende)
    {
        const std::optional<std::size_t> zona = m_aprendizaje.zona_prioritaria();
        if (zona)
        {
            m_desvio = puntos_zona[*zona];
        }
        else
        {
            m_punto_patrulla = 0;
        }
    }
    return m_desvio.value_or(m_patrulla[m_punto_patrulla % m_patrulla.size()]);
}

void guardia::avanzar_patrulla()
{
    if (m_desvio)
    {
        m_desvio.reset();
        m_punto_patrulla = 0;
    }
    else
    {
        ++m_punto_patrulla;
        if (!m_aprende && m_punto_patrulla == m_patrulla.size())
        {
            m_punto_patrulla = 0;
        }
    }
}

void guardia::actualizar(punto protagonista, double ruido, double dt, const perfil_dificultad& perfil,
                         const std::vector<rectangulo>& paredes)
{
    const punto desde = posicion();
    const bool ve = m_percepcion.ver(desde, protagonista, m_angulo, perfil, paredes);
    const bool oye = m_percepcion.oir(desde, protagonista, ruido, perfil);
    if (ve || oye)
    {
        m_objetivo = protagonista;
        m_buscando = perfil.duracion_busqueda;
    }
    else
    {
        m_buscando = std::max(0.0, m_buscando - dt);
        if (m_buscando == 0.0)
        {
            m_objetivo.reset();
            m_encuentro_registrado = false;
        }
    }
    if (ve)
    {
        m_contacto = m_contacto + dt;
    }
    else
    {
        m_contacto = std::max(0.0, m_contacto - 2.0 * dt);
    }
    if (ve && m_aprende && !m_encuentro_registrado)
    {
        m_aprendizaje.registrar(protagonista);
        m_encuentro_registrado = true;
    }
    m_conducta = m_razonamiento.decidir(ve, oye, m_objetivo.has_value(), m_buscando > 0.0);
    punto hacia = desde;
    double rapidez = perfil.rapidez_patrulla;
    if (m_conducta == conducta::patrullar)
    {
        hacia = objetivo_patrulla();
        if (distancia(desde, hacia) < 10.0)
        {
            avanzar_patrulla();
            hacia = objetivo_patrulla();
        }
    }
    else if (m_objetivo)
    {
        hacia = *m_objetivo;
        if (ve)
        {
            rapidez = perfil.rapidez_persecucion;
        }
        else
        {
            rapidez = perfil.rapidez_patrulla * 1.14;
        }
        if (!ve && !oye && distancia(desde, hacia) < 12.0)
        {
            m_objetivo.reset();
        }
    }
    else
    {
        m_angulo += dt * 1.85;
    }
    const punto siguiente = m_accion.avanzar(desde, hacia, rapidez, dt, paredes);
    if (distancia(desde, siguiente) > 0.001)
    {
        m_angulo = std::atan2(siguiente.y - desde.y, siguiente.x - desde.x);
    }
    trasladar(siguiente, (siguiente - desde) * (1.0 / dt));
}

void guardia::reiniciar_patrulla()
{
    trasladar(m_inicio);
    m_punto_patrulla = 0;
    m_objetivo.reset();
    m_desvio.reset();
    m_buscando = 0.0;
    m_contacto = 0.0;
    m_encuentro_registrado = false;
    m_conducta = conducta::patrullar;
    m_accion.reiniciar();
    const punto hacia = m_patrulla.front() - m_inicio;
    m_angulo = std::atan2(hacia.y, hacia.x);
}

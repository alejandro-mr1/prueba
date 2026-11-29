#include "rescate.h"

#include "batman.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace
{
constexpr double radio_tejado = 11.0;
}

rescate::rescate(parametros_rescate parametros)
    : nivel({110, 410}), m_parametros(parametros), m_techos{{0, 410, 440, 175},
                                                            {555, 385, 365, 200},
                                                            {1225, 420, 355, 165},
                                                            {1705, 391, 320, 194},
                                                            {2295, 402, 445, 183}},
      m_anclajes{{1054, 145}, {2161, 146}}
{
    if (!(m_parametros.gravedad > 0.0 && m_parametros.rapidez > 0.0 && m_parametros.impulso_normal > 0.0 &&
          m_parametros.cuerda_minima >= 1.0 && m_parametros.cuerda_maxima > m_parametros.cuerda_minima &&
          m_parametros.rapidez_gancho > 0.0))
    {
        throw std::invalid_argument("Parámetros de movimiento del rescate inválidos.");
    }
    m_civiles.reserve(2);
    m_civiles.emplace_back(punto{1362, 420});
    m_civiles.emplace_back(punto{2400, 402});
    m_recorrido.push_back({0.0, m_batman.posicion()});
}

const std::vector<rectangulo>& rescate::techos() const
{
    return m_techos;
}

const std::vector<punto>& rescate::anclajes() const
{
    return m_anclajes;
}

const std::vector<civil>& rescate::civiles() const
{
    return m_civiles;
}

const std::optional<pendulo>& rescate::pendulo_activo() const
{
    return m_pendulo;
}

const rectangulo& rescate::salida() const
{
    return m_salida;
}

double rescate::restante() const
{
    return m_restante;
}

double rescate::ancho_mundo() const
{
    return m_ancho_mundo;
}

bool rescate::en_suelo() const
{
    return m_en_suelo;
}

std::optional<punto> rescate::anclaje_disponible() const
{
    const punto jugador = m_batman.posicion();
    for (const punto punto_actual : m_anclajes)
    {
        const double alcance = distancia(jugador, punto_actual);
        if (alcance >= m_parametros.cuerda_minima && alcance <= m_parametros.cuerda_maxima &&
            jugador.y >= punto_actual.y + 65.0 && jugador.y < 468.0 &&
            std::abs(jugador.x - punto_actual.x) < 225.0)
        {
            return punto_actual;
        }
    }
    return std::nullopt;
}

void rescate::aplicar_gancho(int direccion, std::vector<evento>& eventos)
{
    if (m_pendulo)
    {
        m_pendulo.reset();
        return;
    }
    const std::optional<punto> anclaje = anclaje_disponible();
    if (anclaje)
    {
        int orientacion = direccion;
        if (direccion == 0)
        {
            if (anclaje->x >= m_batman.posicion().x)
            {
                orientacion = 1;
            }
            else
            {
                orientacion = -1;
            }
        }
        if (m_en_suelo)
        {
            m_preparacion_gancho = 0.24;
            m_direccion_gancho = orientacion;
            m_batman.trasladar(m_batman.posicion(),
                               {orientacion * m_parametros.rapidez, -m_parametros.impulso_normal});
            m_en_suelo = false;
            return;
        }
        m_pendulo.emplace(*anclaje, m_batman.posicion(), m_batman.velocidad(), m_parametros.rapidez_gancho,
                          orientacion);
        m_en_suelo = false;
        eventos.push_back(evento::gancho);
    }
}

bool rescate::aterrizar(punto anterior, punto& siguiente, punto& velocidad, const rectangulo& solido)
{
    if (siguiente.x + radio_tejado <= solido.x || siguiente.x - radio_tejado >= solido.derecha())
    {
        return false;
    }
    if (anterior.y <= solido.y && siguiente.y >= solido.y && velocidad.y >= 0.0)
    {
        siguiente.y = solido.y;
        velocidad.y = 0.0;
        return true;
    }
    if (siguiente.y > solido.y + 0.01 && siguiente.y < solido.abajo())
    {
        if (anterior.x + radio_tejado <= solido.x)
        {
            siguiente.x = solido.x - radio_tejado;
        }
        else if (anterior.x - radio_tejado >= solido.derecha())
        {
            siguiente.x = solido.derecha() + radio_tejado;
        }
        else
        {
            return false;
        }
        velocidad.x = 0.0;
    }
    return false;
}

void rescate::mover_pendulo(double dt)
{
    m_pendulo->avanzar(m_parametros.gravedad, dt);
    const punto origen = m_batman.posicion();
    punto siguiente = m_pendulo->posicion();
    punto velocidad = m_pendulo->velocidad();
    for (const rectangulo& techo : m_techos)
    {
        const double x = siguiente.x;
        const bool sobre_techo = aterrizar(origen, siguiente, velocidad, techo);
        if (sobre_techo || siguiente.x != x)
        {
            m_pendulo.reset();
            m_en_suelo = sobre_techo;
            break;
        }
    }
    m_batman.trasladar(siguiente, velocidad);
}

void rescate::mover(const entrada& controles, int direccion, double dt)
{
    if (m_pendulo)
    {
        mover_pendulo(dt);
        return;
    }
    const punto origen = m_batman.posicion();
    punto velocidad = m_batman.velocidad();
    if (m_en_suelo)
    {
        velocidad.x = direccion * m_parametros.rapidez;
        velocidad.y = 0.0;
        if (controles.saltar)
        {
            velocidad.y = -m_parametros.impulso_normal;
            m_en_suelo = false;
        }
    }
    if (!m_en_suelo && std::abs(velocidad.x) < 0.01 && direccion != 0)
    {
        velocidad.x = direccion * m_parametros.rapidez;
    }

    const double siguiente_x = origen.x + velocidad.x * dt;
    const double siguiente_y_sin_gravedad = origen.y + velocidad.y * dt;
    const double desplazamiento_por_gravedad = 0.5 * m_parametros.gravedad * dt * dt;
    punto siguiente{siguiente_x, siguiente_y_sin_gravedad + desplazamiento_por_gravedad};
    velocidad.y += m_parametros.gravedad * dt;
    siguiente.x = std::clamp(siguiente.x, radio_tejado, m_ancho_mundo - radio_tejado);
    m_en_suelo = false;
    for (const rectangulo& techo : m_techos)
    {
        if (aterrizar(origen, siguiente, velocidad, techo))
        {
            m_en_suelo = true;
            if (techo.x + 55 > m_control.x)
            {
                m_control = {techo.x + 55, techo.y};
            }
        }
    }
    m_batman.trasladar(siguiente, velocidad);
}

void rescate::rescatar_cercano(std::vector<evento>& eventos)
{
    for (civil& civil_actual : m_civiles)
    {
        if (!civil_actual.siguiendo() && !civil_actual.a_salvo() &&
            distancia(civil_actual.posicion(), m_batman.posicion()) < 56.0)
        {
            civil_actual.rescatar();
            eventos.push_back(evento::rescate);
        }
    }
}

void rescate::actualizar_civiles(double dt)
{
    const double tiempo = 180.0 - m_restante;
    m_recorrido.push_back({tiempo, m_batman.posicion()});
    while (m_recorrido.size() > 1 && m_recorrido[1].tiempo < tiempo - 1.0)
    {
        m_recorrido.pop_front();
    }

    for (std::size_t i = 0; i < m_civiles.size(); ++i)
    {
        civil& civil_actual = m_civiles[i];
        if (!civil_actual.siguiendo())
        {
            continue;
        }
        const double retraso = 0.36 + 0.29 * i;
        const auto muestra_retrasada = std::lower_bound(m_recorrido.begin(), m_recorrido.end(), tiempo - retraso,
                                                        [](const muestra& punto_actual, double instante)
                                                        {
                                                            return punto_actual.tiempo < instante;
                                                        });
        const punto posicion = civil_actual.posicion();
        if (muestra_retrasada != m_recorrido.end())
        {
            const punto siguiente = acercar(posicion, muestra_retrasada->posicion, 565.0 * dt);
            const punto desplazamiento = siguiente - posicion;
            const punto velocidad = desplazamiento * (1.0 / dt);
            civil_actual.trasladar(siguiente, velocidad);
        }
        if (m_salida.contiene(civil_actual.posicion()))
        {
            civil_actual.llegar_a_salvo();
        }
    }
}

void rescate::reaparecer()
{
    m_pendulo.reset();
    m_preparacion_gancho = 0.0;
    m_en_suelo = true;
    m_batman.trasladar(m_control);
    m_recorrido.clear();
    for (civil& civil_actual : m_civiles)
    {
        if (civil_actual.siguiendo())
        {
            civil_actual.trasladar({m_control.x - 21, m_control.y});
        }
    }
}

int rescate::a_salvo() const
{
    int cantidad = 0;
    for (const civil& civil_actual : m_civiles)
    {
        if (civil_actual.a_salvo())
        {
            ++cantidad;
        }
    }
    return cantidad;
}

void rescate::actualizar(const entrada& controles, double dt, std::vector<evento>& eventos)
{
    if (m_resultado != resultado::en_curso)
    {
        return;
    }
    m_restante = std::max(0.0, m_restante - dt);
    if (m_restante == 0.0)
    {
        m_resultado = resultado::derrota;
        return;
    }
    m_batman.actualizar_habilidades(dt);
    const int direccion = controles.derecha - controles.izquierda;
    if (controles.gancho && m_preparacion_gancho == 0.0)
    {
        aplicar_gancho(direccion, eventos);
    }
    mover(controles, direccion, dt);
    if (m_preparacion_gancho > 0.0)
    {
        m_preparacion_gancho = std::max(0.0, m_preparacion_gancho - dt);
        if (m_preparacion_gancho == 0.0 && !m_en_suelo)
        {
            aplicar_gancho(m_direccion_gancho, eventos);
        }
    }
    if (m_batman.posicion().y > 620.0)
    {
        eventos.push_back(evento::alerta);
        reaparecer();
    }
    if (controles.accion)
    {
        rescatar_cercano(eventos);
    }
    actualizar_civiles(dt);
    if (a_salvo() == static_cast<int>(m_civiles.size()) && m_salida.contiene(m_batman.posicion()))
    {
        m_resultado = resultado::victoria;
    }
}

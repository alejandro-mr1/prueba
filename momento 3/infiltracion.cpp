#include "infiltracion.h"

#include "batman.h"

#include <algorithm>
#include <cmath>

namespace
{
perfil_dificultad crear_perfil()
{
    return {115.5, 30.5 * pi / 180.0, 123, 68, 136, 2.625, 1.12, 0.93, 0.99};
}

constexpr double radio_cenital = 11.0;
}

double reflector::angulo(double tiempo, double factor_rapidez) const
{
    const double fase_actual = tiempo * frecuencia * factor_rapidez + fase;
    const double desplazamiento_angular = amplitud * std::sin(fase_actual);
    return central + desplazamiento_angular;
}

infiltracion::infiltracion()
    : nivel(m_inicio), m_perfil(crear_perfil()),
      m_paredes{{0, 0, 402, 138},    {553, 0, 407, 138},   {0, 138, 112, 422},  {819, 138, 141, 422},
                {112, 473, 219, 87}, {350, 336, 263, 224}, {127, 203, 109, 57}, {235, 173, 76, 44},
                {151, 347, 36, 35},  {260, 365, 36, 43},   {680, 147, 112, 79}, {621, 448, 57, 92},
                {763, 312, 37, 51}},
      m_reflectores{{{382, 159}, 0.84, 0.72, 1.18, 0.1, 181, 0.24},
                    {{633, 308}, 0.55, 1.05, 1.32, 1.6, 171, 0.25}},
      m_evidencias{{{202, 424}, "Registro de vigilancia"},
                   {{503, 153}, "Mapa de las azoteas"},
                   {{763, 254}, "Ubicación de los civiles"}}
{
    m_guardias.reserve(2);
    m_guardias.emplace_back(
        punto{194, 310},
        std::vector<punto>{{317, 305}, {418, 266}, {579, 260}, {491, 144}, {334, 253}, {188, 307}}, true);
    m_guardias.emplace_back(punto{761, 432},
                            std::vector<punto>{{720, 349}, {742, 263}, {668, 264}, {640, 388}, {723, 429}}, false);
}

const std::vector<rectangulo>& infiltracion::paredes() const
{
    return m_paredes;
}

const std::vector<guardia>& infiltracion::guardias() const
{
    return m_guardias;
}

const std::vector<reflector>& infiltracion::reflectores() const
{
    return m_reflectores;
}

const std::vector<evidencia>& infiltracion::evidencias() const
{
    return m_evidencias;
}

const perfil_dificultad& infiltracion::perfil() const
{
    return m_perfil;
}

const rectangulo& infiltracion::salida() const
{
    return m_salida;
}

double infiltracion::tiempo() const
{
    return m_tiempo;
}

double infiltracion::alerta() const
{
    return m_alerta;
}

double infiltracion::proteccion() const
{
    return m_proteccion;
}

const char* infiltracion::aviso() const
{
    return m_aviso;
}

bool infiltracion::posicion_libre(punto posicion) const
{
    const bool dentro_del_escenario = posicion.x >= radio_cenital && posicion.x <= ancho_vista - radio_cenital &&
                                      posicion.y >= radio_cenital && posicion.y <= alto_vista - radio_cenital;
    if (!dentro_del_escenario)
    {
        return false;
    }
    for (const rectangulo& pared : m_paredes)
    {
        if (pared.ampliado(radio_cenital).contiene(posicion))
        {
            return false;
        }
    }
    return true;
}

void infiltracion::mover(const entrada& controles, double dt)
{
    const punto origen = m_batman.posicion();
    const punto direccion_movimiento{static_cast<double>(controles.derecha - controles.izquierda),
                                     static_cast<double>(controles.abajo - controles.arriba)};
    const bool detective = m_batman.detective_restante() > 0.0;
    double rapidez = 194.0;
    if (detective)
    {
        rapidez = 96.0;
    }
    else if (controles.sigilo)
    {
        rapidez = 122.0;
    }
    const punto direccion_unitaria = unitario(direccion_movimiento);
    const double distancia_paso = rapidez * dt;
    const punto desplazamiento = direccion_unitaria * distancia_paso;
    punto siguiente = origen;
    if (posicion_libre({origen.x + desplazamiento.x, origen.y}))
    {
        siguiente.x += desplazamiento.x;
    }
    if (posicion_libre({siguiente.x, origen.y + desplazamiento.y}))
    {
        siguiente.y += desplazamiento.y;
    }
    const punto desplazamiento_real = siguiente - origen;
    const punto velocidad = desplazamiento_real * (1.0 / dt);
    m_batman.trasladar(siguiente, velocidad);
}

void infiltracion::interactuar(std::vector<evento>& eventos)
{
    const punto jugador = m_batman.posicion();
    for (evidencia& pista : m_evidencias)
    {
        if (!pista.recogida && distancia(jugador, pista.posicion) <= 33.0 &&
            linea_libre(jugador, pista.posicion, m_paredes))
        {
            pista.recogida = true;
            m_batman.recoger_evidencia();
            m_aviso = pista.nombre;
            m_tiempo_aviso = 2.25;
            eventos.push_back(evento::evidencia);
            return;
        }
    }
    if (m_salida.ampliado(23).contiene(jugador) && m_batman.evidencias() < 3)
    {
        m_aviso = "Faltan evidencias para salir";
        m_tiempo_aviso = 2.25;
    }
}

void infiltracion::actualizar_vigilancia(double ruido, double dt, std::vector<evento>& eventos)
{
    const punto jugador = m_batman.posicion();
    double contacto = 0.0;
    for (guardia& vigilante : m_guardias)
    {
        vigilante.actualizar(jugador, ruido, dt, m_perfil, m_paredes);
        contacto = std::max(contacto, vigilante.contacto() / m_perfil.tiempo_deteccion_visual);
        if (vigilante.conducta_actual() == conducta::perseguir &&
            distancia(vigilante.posicion(), jugador) < 16.0 &&
            linea_libre(vigilante.posicion(), jugador, m_paredes))
        {
            contacto = 1.0;
        }
    }
    bool iluminado = false;
    for (const reflector& foco : m_reflectores)
    {
        const double angulo = foco.angulo(m_tiempo, m_perfil.rapidez_reflector);
        if (dentro_de_cono(foco.origen, jugador, angulo, foco.alcance, foco.semi_apertura) &&
            linea_libre(foco.origen, jugador, m_paredes))
        {
            iluminado = true;
            break;
        }
    }
    if (iluminado)
    {
        m_exposicion = m_exposicion + dt;
    }
    else
    {
        m_exposicion = std::max(0.0, m_exposicion - 1.8 * dt);
    }
    m_alerta = std::clamp(std::max(contacto, m_exposicion / m_perfil.exposicion_reflector), 0.0, 1.0);
    if (m_alerta >= 1.0 && m_proteccion <= 0.0)
    {
        registrar_deteccion(eventos);
    }
}

void infiltracion::registrar_deteccion(std::vector<evento>& eventos)
{
    m_batman.registrar_deteccion();
    eventos.push_back(evento::alerta);
    m_aviso = "Te descubrieron";
    m_tiempo_aviso = 2.0;
    if (m_batman.detecciones() >= 3)
    {
        m_resultado = resultado::derrota;
        return;
    }
    m_batman.trasladar(m_inicio);
    m_batman.cancelar_detective();
    for (guardia& vigilante : m_guardias)
    {
        vigilante.reiniciar_patrulla();
    }
    m_proteccion = 1.25;
    m_exposicion = 0.0;
    m_alerta = 0.0;
}

void infiltracion::actualizar(const entrada& controles, double dt, std::vector<evento>& eventos)
{
    if (m_resultado != resultado::en_curso)
    {
        return;
    }
    m_tiempo += dt;
    m_proteccion = std::max(0.0, m_proteccion - dt);
    m_tiempo_aviso = std::max(0.0, m_tiempo_aviso - dt);
    if (m_tiempo_aviso == 0.0)
    {
        m_aviso = nullptr;
    }
    m_batman.actualizar_habilidades(dt);
    if (controles.detective)
    {
        m_batman.activar_detective();
    }
    mover(controles, dt);
    if (controles.accion)
    {
        interactuar(eventos);
    }
    double ruido = 0.0;
    if (norma(m_batman.velocidad()) > 1.0)
    {
        if (controles.sigilo || m_batman.detective_restante() > 0.0)
        {
            ruido = 0.19;
        }
        else
        {
            ruido = 1.0;
        }
    }
    actualizar_vigilancia(ruido, dt, eventos);
    if (m_resultado == resultado::en_curso && m_batman.evidencias() == 3 && m_salida.contiene(m_batman.posicion()))
    {
        m_resultado = resultado::victoria;
    }
}

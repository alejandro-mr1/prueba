#include "niveles.h"

#include <stdexcept>

namespace
{
perfil_dificultad crear_perfil()
{
    return {115.5, 30.5 * pi / 180.0, 123, 68, 136, 2.625, 1.12, 0.93, 0.99};
}

constexpr double radio_cenital = 11.0;
constexpr double radio_tejado = 11.0;
}

nivel::nivel(punto inicio) : m_batman(std::make_unique<batman>(inicio))
{
}

nivel::~nivel() = default;

const batman& nivel::batman_jugador() const
{
    return *m_batman;
}

resultado nivel::resultado_actual() const
{
    return m_resultado;
}

double reflector::angulo(double tiempo, double factor_rapidez) const
{
    return central + amplitud * std::sin(tiempo * frecuencia * factor_rapidez + fase);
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
    m_guardias.push_back(std::make_unique<guardia>(
        punto{194, 310},
        std::vector<punto>{{317, 305}, {418, 266}, {579, 260}, {491, 144}, {334, 253}, {188, 307}}, true));
    m_guardias.push_back(std::make_unique<guardia>(
        punto{761, 432}, std::vector<punto>{{720, 349}, {742, 263}, {668, 264}, {640, 388}, {723, 429}}, false));
}

const std::vector<rectangulo>& infiltracion::paredes() const
{
    return m_paredes;
}

const std::vector<std::unique_ptr<guardia>>& infiltracion::guardias() const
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
    return posicion.x >= radio_cenital && posicion.x <= ancho_vista - radio_cenital &&
           posicion.y >= radio_cenital && posicion.y <= alto_vista - radio_cenital &&
           std::none_of(m_paredes.begin(), m_paredes.end(),
                        [&](const rectangulo& pared)
                        {
                            return pared.ampliado(radio_cenital).contiene(posicion);
                        });
}

void infiltracion::mover(const entrada& controles, double dt)
{
    const punto origen = m_batman->posicion();
    const punto direccion_movimiento{static_cast<double>(controles.derecha - controles.izquierda),
                                     static_cast<double>(controles.abajo - controles.arriba)};
    const bool detective = m_batman->detective_restante() > 0.0;
    double rapidez = 194.0;
    if (detective)
    {
        rapidez = 96.0;
    }
    else if (controles.sigilo)
    {
        rapidez = 122.0;
    }
    const punto desplazamiento = unitario(direccion_movimiento) * (rapidez * dt);
    punto siguiente = origen;
    if (posicion_libre({origen.x + desplazamiento.x, origen.y}))
    {
        siguiente.x += desplazamiento.x;
    }
    if (posicion_libre({siguiente.x, origen.y + desplazamiento.y}))
    {
        siguiente.y += desplazamiento.y;
    }
    m_batman->trasladar(siguiente, (siguiente - origen) * (1.0 / dt));
}

void infiltracion::interactuar(std::vector<evento>& eventos)
{
    const punto jugador = m_batman->posicion();
    for (evidencia& pista : m_evidencias)
    {
        if (!pista.recogida && distancia(jugador, pista.posicion) <= 33.0 &&
            linea_libre(jugador, pista.posicion, m_paredes))
        {
            pista.recogida = true;
            m_batman->recoger_evidencia();
            m_aviso = pista.nombre;
            m_tiempo_aviso = 2.25;
            eventos.push_back(evento::evidencia);
            return;
        }
    }
    if (m_salida.ampliado(23).contiene(jugador) && m_batman->evidencias() < 3)
    {
        m_aviso = "Faltan evidencias para salir";
        m_tiempo_aviso = 2.25;
    }
}

void infiltracion::actualizar_vigilancia(double ruido, double dt, std::vector<evento>& eventos)
{
    const punto jugador = m_batman->posicion();
    double contacto = 0.0;
    for (const std::unique_ptr<guardia>& vigilante : m_guardias)
    {
        vigilante->actualizar(jugador, ruido, dt, m_perfil, m_paredes);
        contacto = std::max(contacto, vigilante->contacto() / m_perfil.tiempo_deteccion_visual);
        if (vigilante->conducta_actual() == conducta::perseguir &&
            distancia(vigilante->posicion(), jugador) < 16.0 &&
            linea_libre(vigilante->posicion(), jugador, m_paredes))
        {
            contacto = 1.0;
        }
    }
    const bool iluminado = std::any_of(m_reflectores.begin(), m_reflectores.end(),
                                       [&](const reflector& foco)
                                       {
                                           return dentro_de_cono(foco.origen, jugador,
                                                                 foco.angulo(m_tiempo, m_perfil.rapidez_reflector),
                                                                 foco.alcance, foco.semi_apertura) &&
                                                  linea_libre(foco.origen, jugador, m_paredes);
                                       });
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
    m_batman->registrar_deteccion();
    eventos.push_back(evento::alerta);
    m_aviso = "Te descubrieron";
    m_tiempo_aviso = 2.0;
    if (m_batman->detecciones() >= 3)
    {
        m_resultado = resultado::derrota;
        return;
    }
    m_batman->trasladar(m_inicio);
    m_batman->cancelar_detective();
    for (const std::unique_ptr<guardia>& vigilante : m_guardias)
    {
        vigilante->reiniciar_patrulla();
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
    m_batman->actualizar_habilidades(dt);
    if (controles.detective)
    {
        m_batman->activar_detective();
    }
    mover(controles, dt);
    if (controles.accion)
    {
        interactuar(eventos);
    }
    double ruido = 0.0;
    if (norma(m_batman->velocidad()) > 1.0)
    {
        if (controles.sigilo || m_batman->detective_restante() > 0.0)
        {
            ruido = 0.19;
        }
        else
        {
            ruido = 1.0;
        }
    }
    actualizar_vigilancia(ruido, dt, eventos);
    if (m_resultado == resultado::en_curso && m_batman->evidencias() == 3 &&
        m_salida.contiene(m_batman->posicion()))
    {
        m_resultado = resultado::victoria;
    }
}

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
    m_civiles.push_back(std::make_unique<civil>(punto{1362, 420}));
    m_civiles.push_back(std::make_unique<civil>(punto{2400, 402}));
    m_recorrido.push_back({0.0, m_batman->posicion()});
}

const std::vector<rectangulo>& rescate::techos() const
{
    return m_techos;
}

const std::vector<punto>& rescate::anclajes() const
{
    return m_anclajes;
}

const std::vector<std::unique_ptr<civil>>& rescate::civiles() const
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
    const punto jugador = m_batman->posicion();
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
            if (anclaje->x >= m_batman->posicion().x)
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
            m_batman->trasladar(m_batman->posicion(),
                                {orientacion * m_parametros.rapidez, -m_parametros.impulso_normal});
            m_en_suelo = false;
            return;
        }
        m_pendulo.emplace(*anclaje, m_batman->posicion(), m_batman->velocidad(), m_parametros.rapidez_gancho,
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
    const punto origen = m_batman->posicion();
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
    m_batman->trasladar(siguiente, velocidad);
}

void rescate::mover(const entrada& controles, int direccion, double dt)
{
    if (m_pendulo)
    {
        mover_pendulo(dt);
        return;
    }
    const punto origen = m_batman->posicion();
    punto velocidad = m_batman->velocidad();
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

    punto siguiente{origen.x + velocidad.x * dt,
                    origen.y + velocidad.y * dt + 0.5 * m_parametros.gravedad * dt * dt};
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
    m_batman->trasladar(siguiente, velocidad);
}

void rescate::rescatar_cercano(std::vector<evento>& eventos)
{
    for (const std::unique_ptr<civil>& civil_actual : m_civiles)
    {
        if (!civil_actual->siguiendo() && !civil_actual->a_salvo() &&
            distancia(civil_actual->posicion(), m_batman->posicion()) < 56.0)
        {
            civil_actual->rescatar();
            eventos.push_back(evento::rescate);
        }
    }
}

void rescate::actualizar_civiles(double dt)
{
    const double tiempo = 180.0 - m_restante;
    m_recorrido.push_back({tiempo, m_batman->posicion()});
    while (m_recorrido.size() > 1 && m_recorrido[1].tiempo < tiempo - 1.0)
    {
        m_recorrido.pop_front();
    }

    for (std::size_t i = 0; i < m_civiles.size(); ++i)
    {
        civil& civil_actual = *m_civiles[i];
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
            civil_actual.trasladar(siguiente, (siguiente - posicion) * (1.0 / dt));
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
    m_batman->trasladar(m_control);
    m_recorrido.clear();
    for (const std::unique_ptr<civil>& civil_actual : m_civiles)
    {
        if (civil_actual->siguiendo())
        {
            civil_actual->trasladar({m_control.x - 21, m_control.y});
        }
    }
}

int rescate::a_salvo() const
{
    return static_cast<int>(std::count_if(m_civiles.begin(), m_civiles.end(),
                                          [](const auto& civil_actual)
                                          {
                                              return civil_actual->a_salvo();
                                          }));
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
    m_batman->actualizar_habilidades(dt);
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
    if (m_batman->posicion().y > 620.0)
    {
        eventos.push_back(evento::alerta);
        reaparecer();
    }
    if (controles.accion)
    {
        rescatar_cercano(eventos);
    }
    actualizar_civiles(dt);
    if (a_salvo() == static_cast<int>(m_civiles.size()) && m_salida.contiene(m_batman->posicion()))
    {
        m_resultado = resultado::victoria;
    }
}

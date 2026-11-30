#include "vista.h"

#include "batman.h"
#include "civil.h"
#include "geometria.h"
#include "guardia.h"
#include "infiltracion.h"
#include "partida.h"
#include "pendulo.h"
#include "razonamiento.h"
#include "rescate.h"

#include <QFont>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QRadialGradient>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <vector>

namespace
{
const QColor oro("#ffd47a");
const QColor turquesa("#77e9ca");
const QColor rojo("#ff836f");
const QColor blanco("#f4f5ef");
const QColor tenue("#a5b0bd");
const QRectF cuadro(0, 0, ancho_vista, alto_vista);

QPixmap cargar(const char* nombre)
{
    const QString ruta = QStringLiteral(":/juego/") + QString::fromLatin1(nombre);
    QPixmap imagen(ruta);
    if (imagen.isNull())
    {
        throw std::runtime_error(QStringLiteral("No se pudo abrir el recurso %1").arg(ruta).toStdString());
    }
    return imagen;
}

QPointF punto_qt(punto posicion)
{
    return {posicion.x, posicion.y};
}
QRectF geometria_qt(const rectangulo& area)
{
    return {area.x, area.y, area.ancho, area.alto};
}

QColor opacidad(QColor color, int alpha)
{
    color.setAlpha(alpha);
    return color;
}

void texto(QPainter& pintor, QRectF caja, const QString& contenido, int tamano, const QColor& color,
           int alineacion = Qt::AlignLeft | Qt::AlignVCenter, bool negrita = false)
{
    QFont fuente = pintor.font();
    fuente.setPixelSize(tamano);
    fuente.setBold(negrita);
    pintor.setFont(fuente);
    pintor.setPen(color);
    pintor.drawText(caja, alineacion, contenido);
}

void panel(QPainter& pintor, QRectF caja, QColor borde = QColor(181, 199, 220, 52))
{
    pintor.setPen(QPen(borde, 1));
    pintor.setBrush(QColor(10, 14, 21, 234));
    pintor.drawRoundedRect(caja, 8, 8);
}

void barra(QPainter& pintor, QRectF caja, double fraccion, QColor color)
{
    pintor.setPen(Qt::NoPen);
    pintor.setBrush(QColor(64, 76, 91));
    pintor.drawRoundedRect(caja, 3, 3);
    if (fraccion > 0.0)
    {
        caja.setWidth(caja.width() * std::clamp(fraccion, 0.0, 1.0));
        pintor.setBrush(color);
        pintor.drawRoundedRect(caja, 3, 3);
    }
}

void dibujar_personaje(QPainter& pintor, const QPixmap& pix, punto pies, double alto, bool reflejar)
{
    const double ancho = alto * pix.width() / pix.height();
    pintor.save();
    pintor.translate(punto_qt(pies));
    if (reflejar)
    {
        pintor.scale(-1, 1);
    }
    pintor.drawPixmap(QRectF(-ancho / 2, -alto, ancho, alto), pix, pix.rect());
    pintor.restore();
}

void cono(QPainter& pintor, punto origen, double angulo, double alcance, double semi_apertura,
          const std::vector<rectangulo>& paredes, QColor color, int opacidad_haz)
{
    QPolygonF vertices;
    vertices << punto_qt(origen);
    constexpr int rayos = 32;
    for (int i = 0; i <= rayos; ++i)
    {
        const punto vector = direccion(angulo - semi_apertura + 2.0 * semi_apertura * i / rayos);
        double longitud = alcance;
        if (!linea_libre(origen, origen + vector * alcance, paredes))
        {
            double minimo = 0.0;
            for (int j = 0; j < 8; ++j)
            {
                const double medio = (minimo + longitud) * 0.5;
                if (linea_libre(origen, origen + vector * medio, paredes))
                {
                    minimo = medio;
                }
                else
                {
                    longitud = medio;
                }
            }
        }
        vertices << punto_qt(origen + vector * longitud);
    }
    QRadialGradient gradiente(punto_qt(origen), alcance);
    gradiente.setColorAt(0, opacidad(color, opacidad_haz));
    gradiente.setColorAt(0.83, opacidad(color, opacidad_haz / 2));
    gradiente.setColorAt(1, opacidad(color, 8));
    pintor.setPen(Qt::NoPen);
    pintor.setBrush(gradiente);
    pintor.drawPolygon(vertices);
}

void marcador(QPainter& pintor, QRectF caja, const QString& etiqueta, const QColor& color)
{
    panel(pintor, caja, opacidad(color, 155));
    texto(pintor, caja, etiqueta, 12, color, Qt::AlignCenter, true);
}

void sello_salida(QPainter& pintor, QRectF caja, bool listo, const QString& etiqueta)
{
    QColor color = tenue;
    int alfa = 22;
    if (listo)
    {
        color = turquesa;
        alfa = 43;
    }
    pintor.setPen(QPen(opacidad(color, 158), 1.6, Qt::DashLine));
    pintor.setBrush(opacidad(color, alfa));
    pintor.drawRoundedRect(caja, 5, 5);
    texto(pintor, caja.adjusted(0, -18, 0, 0), etiqueta, 11, color, Qt::AlignHCenter | Qt::AlignTop, true);
}

void pie(QPainter& pintor, const QString& contenido)
{
    const QRectF caja(22, 515, 916, 30);
    panel(pintor, caja);
    texto(pintor, caja.adjusted(12, 0, -12, 0), contenido, 12, blanco, Qt::AlignCenter);
}

void tejado(QPainter& pintor, const rectangulo& techo, int indice)
{
    const QRectF caja = geometria_qt(techo);
    QLinearGradient pared(caja.topLeft(), caja.bottomLeft());
    pared.setColorAt(0, QColor("#43373e"));
    pared.setColorAt(1, QColor("#151b28"));
    pintor.fillRect(caja, pared);
    pintor.save();
    pintor.setClipRect(caja);
    pintor.setPen(QPen(QColor(12, 16, 25, 107), 1));
    for (int y = 17; y < techo.alto; y += 13)
    {
        pintor.drawLine(QPointF(techo.x, techo.y + y), QPointF(techo.derecha(), techo.y + y));
        for (double x = techo.x + ((y / 13) % 2) * 17; x < techo.derecha(); x += 34)
        {
            pintor.drawLine(QPointF(x, techo.y + y), QPointF(x, techo.y + y + 13));
        }
    }
    for (double x = techo.x + 24; x + 19 < techo.derecha(); x += 60)
    {
        const QRectF marco_ventana(x, techo.y + 38, 23, 34);
        pintor.fillRect(marco_ventana.adjusted(-2, -2, 2, 3), QColor("#61535a"));
        pintor.fillRect(marco_ventana, QColor("#111822"));
        if ((static_cast<int>(x) + indice) % 3 == 0)
        {
            pintor.fillRect(marco_ventana.adjusted(4, 4, -4, -4), QColor("#8f6944"));
        }
    }
    pintor.restore();
    pintor.fillRect(QRectF(techo.x, techo.y, techo.ancho, 6), QColor("#9297a0"));
    pintor.fillRect(QRectF(techo.x, techo.y + 6, techo.ancho, 5), QColor("#333b49"));
}

int cuadro_cenital(punto rumbo, double tiempo)
{
    if (std::abs(rumbo.y) > std::abs(rumbo.x))
    {
        if (rumbo.y < 0)
        {
            return 1;
        }
        return 0;
    }
    if (std::fmod(tiempo * 7, 2.0) < 1.0)
    {
        return 2;
    }
    return 3;
}

void pintar_vigilancia(QPainter& pintor, const infiltracion& nivel_actual)
{
    const double tiempo = nivel_actual.tiempo();
    const perfil_dificultad& perfil = nivel_actual.perfil();
    const std::vector<rectangulo>& paredes = nivel_actual.paredes();
    for (const reflector& foco : nivel_actual.reflectores())
    {
        cono(pintor, foco.origen, foco.angulo(tiempo, perfil.rapidez_reflector), foco.alcance, foco.semi_apertura,
             paredes, oro, 121);
        pintor.setPen(QPen(QColor("#3c342b"), 2));
        pintor.setBrush(oro);
        pintor.drawEllipse(punto_qt(foco.origen), 5, 5);
    }
    for (const guardia& vigilante : nivel_actual.guardias())
    {
        QColor color = oro;
        int alfa = 69;
        if (vigilante.conducta_actual() == conducta::perseguir)
        {
            color = rojo;
            alfa = 128;
        }
        cono(pintor, vigilante.posicion(), vigilante.angulo(), perfil.alcance_vision, perfil.semi_apertura,
             paredes, color, alfa);
    }
}

void pintar_indicadores_infiltracion(QPainter& pintor, const infiltracion& nivel_actual, bool detective)
{
    const batman& protagonista = nivel_actual.batman_jugador();
    panel(pintor, {22, 17, 231, 63});
    texto(pintor, {35, 22, 207, 17}, QStringLiteral("01  /  INFILTRACIÓN"), 12, oro, Qt::AlignLeft, true);
    texto(pintor, {35, 42, 207, 30}, QStringLiteral("Evidencias   %1 / 3").arg(protagonista.evidencias()), 18,
          blanco, Qt::AlignLeft | Qt::AlignVCenter, true);
    panel(pintor, {700, 17, 238, 67});
    QColor color_detecciones = blanco;
    if (protagonista.detecciones() > 0)
    {
        color_detecciones = rojo;
    }
    texto(pintor, {712, 23, 208, 24}, QStringLiteral("Detecciones   %1 / 3").arg(protagonista.detecciones()), 17,
          color_detecciones, Qt::AlignLeft | Qt::AlignVCenter, true);
    barra(pintor, {712, 56, 211, 6}, nivel_actual.alerta(), rojo);
    panel(pintor, {22, 442, 176, 54});
    QString indicacion = QStringLiteral("Q  Modo detective");
    QColor color_detective = blanco;
    double progreso;
    if (detective)
    {
        indicacion = QStringLiteral("Detective  %1 s").arg(std::ceil(protagonista.detective_restante()));
        color_detective = turquesa;
        progreso = protagonista.detective_restante() / 8.0;
    }
    else
    {
        if (protagonista.espera_detective() > 0.0)
        {
            indicacion = QStringLiteral("Detective · recargando");
        }
        progreso = 1.0 - protagonista.espera_detective() / 5.0;
    }
    texto(pintor, {33, 449, 154, 22}, indicacion, 12, color_detective, Qt::AlignLeft | Qt::AlignVCenter, true);
    barra(pintor, {33, 476, 154, 5}, progreso, turquesa);
    const char* aviso = nivel_actual.aviso();
    if (aviso)
    {
        marcador(pintor, {342, 20, 276, 29}, QString::fromUtf8(aviso), oro);
    }
    pie(pintor, QStringLiteral("WASD  Moverse     Mayús  Sigilo     E  Interactuar"));
}

void pintar_gancho(QPainter& pintor, const rescate& nivel_actual, punto jugador,
                   const std::optional<punto>& disponible)
{
    for (const punto anclaje : nivel_actual.anclajes())
    {
        const bool cerca = disponible && disponible->x == anclaje.x;
        QColor color = oro;
        if (cerca)
        {
            color = turquesa;
        }
        const QPointF centro_anclaje = punto_qt(anclaje);
        pintor.setPen(QPen(opacidad(color, 158), 1.5));
        pintor.setBrush(opacidad(color, 43));
        pintor.drawEllipse(centro_anclaje, 16, 16);
        pintor.drawLine(centro_anclaje + QPointF(-6, 0), centro_anclaje + QPointF(6, 0));
        pintor.drawLine(centro_anclaje + QPointF(0, -6), centro_anclaje + QPointF(0, 6));
        texto(pintor, {anclaje.x - 52, anclaje.y - 36, 104, 16}, QStringLiteral("ANCLAJE"), 10, color,
              Qt::AlignCenter, true);
    }
    const std::optional<pendulo>& pendulo_actual = nivel_actual.pendulo_activo();
    if (pendulo_actual)
    {
        pintor.setPen(QPen(turquesa, 2.2));
        pintor.drawLine(punto_qt(pendulo_actual->anclaje()), punto_qt(jugador) - QPointF(0, 33));
    }
}

void pintar_indicadores_rescate(QPainter& pintor, const rescate& nivel_actual)
{
    panel(pintor, {22, 17, 260, 63});
    texto(pintor, {35, 22, 222, 17}, QStringLiteral("02  /  RESCATE"), 12, oro, Qt::AlignLeft, true);
    texto(pintor, {35, 42, 231, 30}, QStringLiteral("Civiles a salvo   %1 / 2").arg(nivel_actual.a_salvo()), 18,
          blanco, Qt::AlignLeft | Qt::AlignVCenter, true);
    panel(pintor, {750, 17, 188, 63});
    const int segundos = static_cast<int>(std::ceil(nivel_actual.restante()));
    const QString reloj = QStringLiteral("%1:%2")
                              .arg(segundos / 60, 2, 10, QLatin1Char('0'))
                              .arg(segundos % 60, 2, 10, QLatin1Char('0'));
    QColor color_reloj = blanco;
    QColor color_barra = turquesa;
    if (segundos <= 30)
    {
        color_reloj = rojo;
        color_barra = rojo;
    }
    texto(pintor, {759, 24, 169, 32}, reloj, 24, color_reloj, Qt::AlignCenter, true);
    barra(pintor, {766, 62, 156, 5}, nivel_actual.restante() / 180.0, color_barra);
    pie(pintor, QStringLiteral("A D  Correr     Espacio  Saltar     F  Gancho     E  Rescatar"));
}
}

vista::vista(const partida& partida_actual, QWidget* parent)
    : QWidget(parent), m_partida(partida_actual), m_callejones(cargar("callejones.jpg")),
      m_azoteas(cargar("azoteas.jpg")), m_evidencia(cargar("evidencia.png")),
      m_batman_cenital{cargar("batman-frente.png"), cargar("batman-espalda.png"),
                       cargar("batman-cenital-lado.png"), cargar("batman-cenital-paso.png")},
      m_guardia{cargar("guardia-frente.png"), cargar("guardia-espalda.png"), cargar("guardia-lado.png"),
                cargar("guardia-paso.png")},
      m_batman_lateral{cargar("batman-lateral.png"),   cargar("batman-carrera-1.png"),
                       cargar("batman-carrera-2.png"), cargar("batman-carrera-3.png"),
                       cargar("batman-salto.png"),     cargar("batman-gancho.png")},
      m_civiles{cargar("civil-1.png"), cargar("civil-2.png"), cargar("civil-espera-1.png"),
                cargar("civil-espera-2.png")}
{
    setFocusPolicy(Qt::NoFocus);
    setAttribute(Qt::WA_OpaquePaintEvent);
}

void vista::paintEvent(QPaintEvent*)
{
    QPainter pintor(this);
    pintor.fillRect(rect(), QColor("#090d14"));
    const double escala = std::min(width() / ancho_vista, height() / alto_vista);
    const double desplazamiento_x = (width() - ancho_vista * escala) / 2;
    const double desplazamiento_y = (height() - alto_vista * escala) / 2;
    pintor.translate(desplazamiento_x, desplazamiento_y);
    pintor.scale(escala, escala);
    pintor.setClipRect(cuadro);
    pintor.setRenderHint(QPainter::Antialiasing);
    pintor.setRenderHint(QPainter::SmoothPixmapTransform);
    if (const infiltracion* nivel_actual = m_partida.infiltracion_activa())
    {
        pintar_infiltracion(pintor, *nivel_actual);
    }
    else if (const rescate* nivel_actual = m_partida.rescate_activo())
    {
        pintar_rescate(pintor, *nivel_actual);
    }
    else
    {
        pintar_menu(pintor);
    }

    if (m_partida.pantalla_actual() != pantalla::jugando && m_partida.pantalla_actual() != pantalla::menu)
    {
        pintor.fillRect(cuadro, QColor(5, 9, 16, 180));
    }
}

void vista::pintar_menu(QPainter& pintor) const
{
    pintor.drawPixmap(cuadro, m_azoteas, m_azoteas.rect());
    QLinearGradient sombra(0, 0, ancho_vista, 0);
    sombra.setColorAt(0, QColor(8, 11, 18, 249));
    sombra.setColorAt(.44, QColor(8, 11, 18, 212));
    sombra.setColorAt(.83, QColor(8, 11, 18, 28));
    sombra.setColorAt(1, QColor(8, 11, 18, 95));
    pintor.fillRect(cuadro, sombra);
    QLinearGradient vineta(0, 70, 0, alto_vista);
    vineta.setColorAt(0, QColor(9, 12, 20, 0));
    vineta.setColorAt(1, QColor(9, 12, 20, 177));
    pintor.fillRect(cuadro, vineta);
    pintor.setPen(QPen(QColor(226, 226, 210, 52), 1));
    pintor.setBrush(Qt::NoBrush);
    pintor.drawRect(QRectF(18, 18, 924, 524));
    texto(pintor, {600, 495, 316, 22}, QStringLiteral("BOGOTÁ  /  2016"), 13, blanco,
          Qt::AlignRight | Qt::AlignVCenter, true);
}

void vista::pintar_infiltracion(QPainter& pintor, const infiltracion& nivel_actual) const
{
    pintor.drawPixmap(cuadro, m_callejones, m_callejones.rect());
    pintor.fillRect(cuadro, QColor(14, 22, 33, 25));
    pintar_vigilancia(pintor, nivel_actual);

    const batman& protagonista = nivel_actual.batman_jugador();
    sello_salida(pintor, geometria_qt(nivel_actual.salida()), protagonista.evidencias() == 3,
                 QStringLiteral("SALIDA"));
    const bool detective = protagonista.detective_restante() > 0.0;
    const bool cerca_de_evidencia = pintar_evidencias(pintor, nivel_actual, detective);
    pintar_personajes_infiltracion(pintor, nivel_actual);
    if (cerca_de_evidencia)
    {
        const punto jugador = protagonista.posicion();
        marcador(pintor, {jugador.x - 50, jugador.y - 63, 100, 22}, QStringLiteral("E  Recoger"), oro);
    }

    pintar_indicadores_infiltracion(pintor, nivel_actual, detective);
}

bool vista::pintar_evidencias(QPainter& pintor, const infiltracion& nivel_actual, bool detective) const
{
    const punto jugador = nivel_actual.batman_jugador().posicion();
    if (detective)
    {
        QRadialGradient halo(punto_qt(jugador), 164);
        halo.setColorAt(0, opacidad(turquesa, 56));
        halo.setColorAt(1, opacidad(turquesa, 0));
        pintor.fillRect(cuadro, halo);
        pintor.setPen(QPen(opacidad(turquesa, 130), 1, Qt::DashLine));
        pintor.setBrush(Qt::NoBrush);
        pintor.drawEllipse(punto_qt(jugador), 73, 73);
    }
    bool cerca_de_evidencia = false;
    for (const evidencia& pista : nivel_actual.evidencias())
    {
        if (pista.recogida)
        {
            continue;
        }
        const double separacion = distancia(jugador, pista.posicion);
        if (!detective && separacion > 125.0)
        {
            continue;
        }
        const punto pos = pista.posicion;
        QColor color = oro;
        int radio = 12;
        if (detective)
        {
            color = turquesa;
            radio = 18;
        }
        pintor.setPen(QPen(opacidad(color, 190), 1.3));
        pintor.setBrush(opacidad(color, 42));
        pintor.drawEllipse(punto_qt(pos), radio, radio);
        pintor.drawPixmap(QRectF(pos.x - 11, pos.y - 8, 22, 16), m_evidencia, m_evidencia.rect());
        cerca_de_evidencia =
            cerca_de_evidencia || (separacion <= 33.0 && linea_libre(jugador, pos, nivel_actual.paredes()));
    }
    return cerca_de_evidencia;
}

void vista::pintar_personajes_infiltracion(QPainter& pintor, const infiltracion& nivel_actual) const
{
    const double tiempo = nivel_actual.tiempo();
    for (const guardia& vigilante : nivel_actual.guardias())
    {
        const punto pos = vigilante.posicion();
        const punto rumbo = direccion(vigilante.angulo());
        dibujar_personaje(pintor, m_guardia[cuadro_cenital(rumbo, tiempo)], pos + punto{0, 7}, 40, rumbo.x < 0);
        const conducta estado = vigilante.conducta_actual();
        if (estado != conducta::patrullar)
        {
            QString senal = QStringLiteral("?");
            QColor color = oro;
            if (estado == conducta::perseguir)
            {
                senal = QStringLiteral("!");
                color = rojo;
            }
            marcador(pintor, {pos.x - 10, pos.y - 50, 20, 19}, senal, color);
        }
    }
    const batman& protagonista = nivel_actual.batman_jugador();
    const punto jugador = protagonista.posicion();
    if (nivel_actual.proteccion() == 0.0 || std::fmod(nivel_actual.proteccion() * 10.0, 2.0) < 1.0)
    {
        pintor.setPen(Qt::NoPen);
        pintor.setBrush(QColor(15, 24, 34, 150));
        pintor.drawEllipse(punto_qt(jugador), 14, 8);
        const punto rumbo = protagonista.velocidad();
        int cuadro_actual = 0;
        if (norma(rumbo) > 1.0)
        {
            cuadro_actual = cuadro_cenital(rumbo, tiempo);
        }
        dibujar_personaje(pintor, m_batman_cenital[cuadro_actual], jugador + punto{0, 8}, 45, rumbo.x < 0);
    }
}

void vista::pintar_rescate(QPainter& pintor, const rescate& nivel_actual) const
{
    const punto jugador = nivel_actual.batman_jugador().posicion();
    const double camara = std::clamp(jugador.x - 380.0, 0.0, nivel_actual.ancho_mundo() - ancho_vista);
    pintor.drawPixmap(QRectF(-camara * 0.30, 0, 1510, 560), m_azoteas, m_azoteas.rect());
    QLinearGradient neblina(0, 200, 0, 560);
    neblina.setColorAt(0, QColor(10, 17, 29, 10));
    neblina.setColorAt(1, QColor(10, 17, 29, 210));
    pintor.fillRect(cuadro, neblina);
    pintor.save();
    pintor.translate(-camara, 0);
    sello_salida(pintor, geometria_qt(nivel_actual.salida()), true, QStringLiteral("ZONA SEGURA"));
    int indice_techo = 0;
    for (const rectangulo& techo : nivel_actual.techos())
    {
        const int indice_actual = indice_techo;
        ++indice_techo;
        tejado(pintor, techo, indice_actual);
    }

    const std::optional<punto> disponible = nivel_actual.anclaje_disponible();
    pintar_gancho(pintor, nivel_actual, jugador, disponible);
    const bool cerca_de_civil = pintar_civiles(pintor, nivel_actual);
    pintar_batman_lateral(pintor, nivel_actual, cerca_de_civil, disponible.has_value());
    pintor.restore();

    pintar_indicadores_rescate(pintor, nivel_actual);
}

bool vista::pintar_civiles(QPainter& pintor, const rescate& nivel_actual) const
{
    const punto jugador = nivel_actual.batman_jugador().posicion();
    bool cerca_de_civil = false;
    for (std::size_t i = 0; i < nivel_actual.civiles().size(); ++i)
    {
        const civil& civil_actual = nivel_actual.civiles()[i];
        const punto pos = civil_actual.posicion();
        if (civil_actual.a_salvo())
        {
            continue;
        }
        std::size_t cuadro_civil = i;
        if (!civil_actual.siguiendo())
        {
            cuadro_civil += 2;
        }
        dibujar_personaje(pintor, m_civiles[cuadro_civil], pos, 46, civil_actual.orientacion() < 0);
        if (!civil_actual.siguiendo())
        {
            marcador(pintor, {pos.x - 31, pos.y - 64, 62, 18}, QStringLiteral("CIVIL"), oro);
            cerca_de_civil = cerca_de_civil || distancia(pos, jugador) < 56.0;
        }
    }
    return cerca_de_civil;
}

void vista::pintar_batman_lateral(QPainter& pintor, const rescate& nivel_actual, bool cerca_de_civil,
                                  bool anclaje_disponible) const
{
    const batman& protagonista = nivel_actual.batman_jugador();
    const punto jugador = protagonista.posicion();
    const bool colgado = nivel_actual.pendulo_activo().has_value();
    int sprite = 0;
    if (colgado)
    {
        sprite = 5;
    }
    else if (!nivel_actual.en_suelo())
    {
        sprite = 4;
    }
    else if (std::abs(protagonista.velocidad().x) > 1.0)
    {
        const double tiempo_transcurrido = 180.0 - nivel_actual.restante();
        sprite = 1 + static_cast<int>(tiempo_transcurrido * 11.0) % 3;
    }
    dibujar_personaje(pintor, m_batman_lateral[sprite], jugador, 59, protagonista.orientacion() < 0);
    if (colgado)
    {
        marcador(pintor, {jugador.x - 48, jugador.y - 81, 96, 22}, QStringLiteral("F  Soltar"), turquesa);
    }
    else if (cerca_de_civil)
    {
        marcador(pintor, {jugador.x - 51, jugador.y - 89, 102, 22}, QStringLiteral("E  Rescatar"), oro);
    }
    else if (anclaje_disponible)
    {
        marcador(pintor, {jugador.x - 51, jugador.y - 81, 102, 22}, QStringLiteral("F  Enganchar"), turquesa);
    }
}

#include "ventana.h"
#include "vista.h"

#include <QFrame>
#include <QGridLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include <algorithm>

namespace
{
// el paso fijo separa el avance de la simulación del ritmo de dibujo.
constexpr double paso = 1.0 / 120.0;
constexpr double maximo_transcurrido = 0.20;
const QString estilo = QStringLiteral(R"(
    QWidget { color: #f4f5ef; font-size: 14px; }
    QFrame#panel { background-color: rgba(13, 18, 27, 246); border: 1px solid #465363; border-radius: 12px; }
    QLabel#categoria { color: #ffd47a; font-weight: 700; font-size: 12px; }
    QLabel#titulo { color: #faf6eb; font-weight: 900; font-size: 42px; }
    QLabel#descripcion { color: #c7d0dc; font-size: 14px; }
    QPushButton { border: 1px solid #506073; border-radius: 6px; padding: 8px 18px;
                  min-height: 25px; background-color: #222c39; font-weight: 700; }
    QPushButton:hover, QPushButton:focus { background-color: #354659; border: 1px solid #91b3bf; }
    QPushButton#principal { color: #161d26; background: #ffd47a; border-color: #ffd47a; }
    QPushButton#principal:hover, QPushButton#principal:focus { background: #ffe4a6; border-color: #fff1ce; }
)");
}

ventana::ventana()
    : m_vista(new vista(m_partida, this)), m_capas(new QGridLayout(this)), m_panel(new QFrame(this)),
      m_categoria(new QLabel(m_panel)), m_titulo(new QLabel(m_panel)), m_descripcion(new QLabel(m_panel)),
      m_principal(new QPushButton(m_panel)), m_menu(new QPushButton(QStringLiteral("Volver al menú"), m_panel))
{
    configurar_ventana();
    configurar_interfaz();
    conectar_senales();
    configurar_temporizador();
    sincronizar_pantalla();
}

void ventana::configurar_ventana()
{
    setWindowTitle(QStringLiteral("Batman: Operación Bronx"));
    setMinimumSize(800, 480);
    resize(1120, 650);
    setFocusPolicy(Qt::StrongFocus);
    setStyleSheet(estilo);
}

void ventana::configurar_interfaz()
{
    m_capas->setContentsMargins(0, 0, 0, 0);
    m_capas->addWidget(m_vista, 0, 0, 1, 3);
    m_capas->setColumnStretch(0, 1);
    m_capas->setColumnStretch(1, 7);
    m_capas->setColumnStretch(2, 2);
    m_capas->addWidget(m_panel, 0, 1, Qt::AlignLeft | Qt::AlignVCenter);
    m_panel->setObjectName(QStringLiteral("panel"));
    m_panel->setFixedWidth(360);
    m_categoria->setObjectName(QStringLiteral("categoria"));
    m_titulo->setObjectName(QStringLiteral("titulo"));
    m_descripcion->setObjectName(QStringLiteral("descripcion"));
    m_principal->setObjectName(QStringLiteral("principal"));
    m_descripcion->setWordWrap(true);
    m_titulo->setWordWrap(true);

    QVBoxLayout* contenido = new QVBoxLayout(m_panel);
    contenido->setContentsMargins(26, 24, 26, 24);
    contenido->setSpacing(9);
    contenido->addWidget(m_categoria);
    contenido->addWidget(m_titulo);
    contenido->addWidget(m_descripcion);
    contenido->addSpacing(5);
    contenido->addWidget(m_principal);
    contenido->addWidget(m_menu);
}

void ventana::conectar_senales()
{
    connect(m_principal, &QPushButton::clicked, this, &ventana::ejecutar_accion_principal);
    connect(m_menu, &QPushButton::clicked, this, &ventana::volver_al_menu);
    connect(&m_pulso, &QTimer::timeout, this, &ventana::actualizar);
}

void ventana::configurar_temporizador()
{
    m_pulso.setTimerType(Qt::PreciseTimer);
    m_pulso.start(16);
}

void ventana::sincronizar_pantalla()
{
    m_sostenidas.clear();
    m_pulsos = {};
    m_acumulado = 0.0;
    m_reloj.restart();
    const pantalla pantalla_activa = m_partida.pantalla_actual();
    const bool jugando = pantalla_activa == pantalla::jugando;
    const bool es_menu = pantalla_activa == pantalla::menu;
    m_audio.ambiente(jugando && m_partida.infiltracion_activa());
    m_panel->setVisible(!jugando);
    m_menu->setVisible(!es_menu && pantalla_activa != pantalla::victoria);
    if (es_menu)
    {
        m_capas->setAlignment(m_panel, Qt::AlignLeft | Qt::AlignVCenter);
    }
    else
    {
        m_capas->setAlignment(m_panel, Qt::AlignCenter);
    }
    switch (pantalla_activa)
    {
    case pantalla::menu:
        m_categoria->setText(QStringLiteral("BATMAN"));
        m_titulo->setText(QStringLiteral("OPERACIÓN\nBRONX"));
        m_descripcion->setText(
            QStringLiteral("Investiga los callejones del Bronx y lleva a dos civiles a salvo por las azoteas."));
        m_principal->setText(QStringLiteral("Iniciar operación"));
        break;
    case pantalla::jugando:
        setFocus(Qt::OtherFocusReason);
        break;
    case pantalla::transicion:
        m_categoria->setText(QStringLiteral("INFILTRACIÓN COMPLETADA"));
        m_titulo->setText(QStringLiteral("Las azoteas"));
        m_descripcion->setText(QStringLiteral(
            "Tenemos la ubicación de los civiles. Usa F para engancharte y suéltate con F cuando avances hacia el otro techo. Llévalos a salvo en tres minutos."));
        m_principal->setText(QStringLiteral("Iniciar rescate"));
        break;
    case pantalla::derrota:
        m_categoria->setText(QStringLiteral("OPERACIÓN INTERRUMPIDA"));
        m_titulo->setText(QStringLiteral("Misión fallida"));
        if (m_partida.infiltracion_activa())
        {
            m_descripcion->setText(QStringLiteral("Los guardias te descubrieron tres veces."));
        }
        else
        {
            m_descripcion->setText(QStringLiteral("Se agotó el tiempo de rescate."));
        }
        m_principal->setText(QStringLiteral("Reintentar nivel"));
        break;
    case pantalla::victoria:
        m_categoria->setText(QStringLiteral("OPERACIÓN COMPLETADA"));
        m_titulo->setText(QStringLiteral("A salvo"));
        m_descripcion->setText(
            QStringLiteral("Recogiste las tres evidencias y los dos civiles llegaron a la zona segura."));
        m_principal->setText(QStringLiteral("Volver al menú"));
        break;
    }
    if (!jugando)
    {
        m_panel->raise();
        m_principal->setFocus(Qt::OtherFocusReason);
    }
    m_vista->update();
}

void ventana::ejecutar_accion_principal()
{
    switch (m_partida.pantalla_actual())
    {
    case pantalla::menu:
        m_partida.iniciar();
        break;
    case pantalla::transicion:
        m_partida.continuar_mision();
        break;
    case pantalla::derrota:
        m_partida.reiniciar_nivel();
        break;
    case pantalla::victoria:
        volver_al_menu();
        return;
    case pantalla::jugando:
        return;
    }
    sincronizar_pantalla();
}

void ventana::volver_al_menu()
{
    m_partida.volver_al_menu();
    sincronizar_pantalla();
}

entrada ventana::entrada_actual()
{
    entrada controles = m_pulsos;
    m_pulsos = {};
    controles.izquierda = m_sostenidas.contains(Qt::Key_A);
    controles.derecha = m_sostenidas.contains(Qt::Key_D);
    controles.arriba = m_sostenidas.contains(Qt::Key_W);
    controles.abajo = m_sostenidas.contains(Qt::Key_S);
    controles.sigilo = m_sostenidas.contains(Qt::Key_Shift);
    return controles;
}

void ventana::actualizar()
{
    const double transcurrido_segundos = m_reloj.nsecsElapsed() * 1e-9;
    m_reloj.restart();
    if (m_partida.pantalla_actual() != pantalla::jugando)
    {
        return;
    }
    m_acumulado += std::min(transcurrido_segundos, maximo_transcurrido);
    m_eventos.clear();
    while (m_acumulado >= paso && m_partida.pantalla_actual() == pantalla::jugando)
    {
        m_partida.actualizar(entrada_actual(), paso, m_eventos);
        m_acumulado -= paso;
    }
    for (const evento evento_actual : m_eventos)
    {
        m_audio.reproducir(evento_actual);
    }
    if (m_partida.pantalla_actual() != pantalla::jugando)
    {
        sincronizar_pantalla();
    }
    m_vista->update();
}

void ventana::keyPressEvent(QKeyEvent* evento_actual)
{
    if (evento_actual->isAutoRepeat())
    {
        return;
    }
    if (m_partida.pantalla_actual() != pantalla::jugando)
    {
        QWidget::keyPressEvent(evento_actual);
        return;
    }
    m_sostenidas.insert(evento_actual->key());
    switch (evento_actual->key())
    {
    case Qt::Key_E:
        m_pulsos.accion = true;
        break;
    case Qt::Key_Q:
        m_pulsos.detective = true;
        break;
    case Qt::Key_Space:
        m_pulsos.saltar = true;
        break;
    case Qt::Key_F:
        m_pulsos.gancho = true;
        break;
    default:
        break;
    }
}

void ventana::keyReleaseEvent(QKeyEvent* evento_actual)
{
    if (!evento_actual->isAutoRepeat())
    {
        m_sostenidas.remove(evento_actual->key());
    }
}

void ventana::changeEvent(QEvent* evento_actual)
{
    QWidget::changeEvent(evento_actual);
    if (evento_actual->type() == QEvent::ActivationChange && !isActiveWindow())
    {
        m_sostenidas.clear();
        m_pulsos = {};
    }
}

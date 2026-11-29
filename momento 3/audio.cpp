#include "audio.h"

#include <QUrl>

namespace
{
void cargar(QSoundEffect& sonido, const char* nombre, float volumen)
{
    sonido.setVolume(volumen);
    sonido.setSource(QUrl(QStringLiteral("qrc:/juego/") + QString::fromLatin1(nombre)));
}
}

audio::audio()
{
    cargar(m_ambiente, "ambiente.wav", 0.32f);
    cargar(m_evidencia, "confirmar.wav", 0.64f);
    cargar(m_alerta, "alerta.wav", 0.55f);
    cargar(m_rescate, "rescate.wav", 0.64f);
    cargar(m_gancho, "gancho.wav", 0.48f);
    m_ambiente.setLoopCount(QSoundEffect::Infinite);
    QObject::connect(&m_ambiente, &QSoundEffect::statusChanged, &m_ambiente,
                     [this]
                     {
                         if (m_ambiente.isLoaded() && m_ambiente_activo && !m_ambiente.isPlaying())
                         {
                             m_ambiente.play();
                         }
                     });
}

void audio::ambiente(bool activo)
{
    m_ambiente_activo = activo;
    if (!activo)
    {
        m_ambiente.stop();
    }
    else if (m_ambiente.isLoaded() && !m_ambiente.isPlaying())
    {
        m_ambiente.play();
    }
}

void audio::reproducir(evento evento_actual)
{
    switch (evento_actual)
    {
    case evento::evidencia:
        m_evidencia.play();
        break;
    case evento::alerta:
        m_alerta.play();
        break;
    case evento::rescate:
        m_rescate.play();
        break;
    case evento::gancho:
        m_gancho.play();
        break;
    }
}

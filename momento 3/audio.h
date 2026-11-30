#ifndef AUDIO_H
#define AUDIO_H

#include "nivel.h"

#include <QSoundEffect>

class audio
{
public:
    audio();
    void ambiente(bool activo);
    void reproducir(evento evento_actual);

private:
    void iniciar_ambiente_si_listo();

    QSoundEffect m_ambiente;
    QSoundEffect m_evidencia;
    QSoundEffect m_alerta;
    QSoundEffect m_rescate;
    QSoundEffect m_gancho;
    bool m_ambiente_activo = false;
};

#endif

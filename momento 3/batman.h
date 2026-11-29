#ifndef BATMAN_H
#define BATMAN_H

#include "geometria.h"
#include "personaje.h"

class batman final : public personaje
{
public:
    explicit batman(punto posicion);
    void actualizar_habilidades(double dt);
    bool activar_detective();
    void cancelar_detective();
    double detective_restante() const;
    double espera_detective() const;
    int evidencias() const;
    int detecciones() const;
    void recoger_evidencia();
    void registrar_deteccion();

private:
    double m_detective = 0.0;
    double m_espera_detective = 0.0;
    int m_evidencias = 0;
    int m_detecciones = 0;
};

#endif

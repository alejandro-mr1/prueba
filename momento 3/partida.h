#ifndef PARTIDA_H
#define PARTIDA_H

#include "nivel.h"

#include <memory>
#include <vector>

class infiltracion;
class rescate;

enum class pantalla
{
    menu,
    jugando,
    transicion,
    derrota,
    victoria
};

class partida
{
public:
    void iniciar();
    void continuar_mision();
    void reiniciar_nivel();
    void volver_al_menu();
    void actualizar(const entrada& controles, double dt, std::vector<evento>& eventos);

    const infiltracion* infiltracion_activa() const;
    const rescate* rescate_activo() const;
    pantalla pantalla_actual() const;

private:
    pantalla m_pantalla = pantalla::menu;
    std::unique_ptr<nivel> m_nivel;
};

#endif

#ifndef NIVEL_H
#define NIVEL_H

#include "geometria.h"

#include <memory>
#include <vector>

class batman;

struct entrada
{
    bool izquierda = false;
    bool derecha = false;
    bool arriba = false;
    bool abajo = false;
    bool sigilo = false;
    bool accion = false;
    bool detective = false;
    bool saltar = false;
    bool gancho = false;
};

enum class evento
{
    evidencia,
    alerta,
    rescate,
    gancho
};
enum class resultado
{
    en_curso,
    victoria,
    derrota
};

class nivel
{
public:
    virtual ~nivel();
    virtual void actualizar(const entrada& controles, double dt, std::vector<evento>& eventos) = 0;
    const batman& batman_jugador() const;
    resultado resultado_actual() const;

protected:
    explicit nivel(punto inicio);
    std::unique_ptr<batman> m_batman;
    resultado m_resultado = resultado::en_curso;
};

#endif

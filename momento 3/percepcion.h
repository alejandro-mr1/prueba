#ifndef PERCEPCION_H
#define PERCEPCION_H

#include "geometria.h"

#include <vector>

struct perfil_dificultad
{
    double alcance_vision;
    double semi_apertura;
    double alcance_oido;
    double rapidez_patrulla;
    double rapidez_persecucion;
    double duracion_busqueda;
    double rapidez_reflector;
    double exposicion_reflector;
    double tiempo_deteccion_visual;
};

class percepcion
{
public:
    bool ver(punto origen, punto objetivo, double angulo, const perfil_dificultad& perfil,
             const std::vector<rectangulo>& paredes) const;
    bool oir(punto origen, punto ruido, double intensidad, const perfil_dificultad& perfil) const;
};

#endif

#include "percepcion.h"

bool percepcion::ver(punto origen, punto objetivo, double angulo, const perfil_dificultad& perfil,
                     const std::vector<rectangulo>& paredes) const
{
    return dentro_de_cono(origen, objetivo, angulo, perfil.alcance_vision, perfil.semi_apertura) &&
           linea_libre(origen, objetivo, paredes);
}

bool percepcion::oir(punto origen, punto ruido, double intensidad, const perfil_dificultad& perfil) const
{
    return intensidad > 0.0 && distancia(origen, ruido) < intensidad * perfil.alcance_oido;
}

#ifndef GUARDIA_H
#define GUARDIA_H

#include "accion.h"
#include "aprendizaje.h"
#include "geometria.h"
#include "percepcion.h"
#include "personaje.h"
#include "razonamiento.h"

#include <cstddef>
#include <optional>
#include <vector>

class guardia final : public personaje
{
public:
    guardia(punto inicio, std::vector<punto> patrulla, bool aprende);
    void actualizar(punto protagonista, double ruido, double dt, const perfil_dificultad& perfil,
                    const std::vector<rectangulo>& paredes);
    void reiniciar_patrulla();
    conducta conducta_actual() const;
    double angulo() const;
    double contacto() const;
    const aprendizaje& obtener_aprendizaje() const;
    bool aprende() const;

private:
    punto objetivo_patrulla();
    void avanzar_patrulla();

    punto m_inicio;
    std::vector<punto> m_patrulla;
    bool m_aprende;
    percepcion m_percepcion;
    razonamiento m_razonamiento;
    accion m_accion;
    aprendizaje m_aprendizaje;
    conducta m_conducta = conducta::patrullar;
    std::optional<punto> m_objetivo;
    std::optional<punto> m_desvio;
    std::size_t m_punto_patrulla = 0;
    double m_angulo = 0.0;
    double m_buscando = 0.0;
    double m_contacto = 0.0;
    bool m_encuentro_registrado = false;
};

#endif

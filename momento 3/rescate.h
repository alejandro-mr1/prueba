#ifndef RESCATE_H
#define RESCATE_H

#include "civil.h"
#include "geometria.h"
#include "nivel.h"
#include "pendulo.h"

#include <deque>
#include <memory>
#include <optional>
#include <vector>

struct parametros_rescate
{
    double gravedad = 790.0;
    double rapidez = 238.0;
    double impulso_normal = 318.0;
    double cuerda_minima = 170.0;
    double cuerda_maxima = 330.0;
    double rapidez_gancho = 1.35;
};

class rescate final : public nivel
{
public:
    explicit rescate(parametros_rescate parametros = {});
    void actualizar(const entrada& controles, double dt, std::vector<evento>& eventos) override;

    const std::vector<rectangulo>& techos() const;
    const std::vector<punto>& anclajes() const;
    const std::vector<std::unique_ptr<civil>>& civiles() const;
    const std::optional<pendulo>& pendulo_activo() const;
    std::optional<punto> anclaje_disponible() const;
    const rectangulo& salida() const;
    double restante() const;
    double ancho_mundo() const;
    bool en_suelo() const;
    int a_salvo() const;

private:
    struct muestra
    {
        double tiempo;
        punto posicion;
    };

    void aplicar_gancho(int direccion, std::vector<evento>& eventos);
    void mover(const entrada& controles, int direccion, double dt);
    void mover_pendulo(double dt);
    bool aterrizar(punto anterior, punto& siguiente, punto& velocidad, const rectangulo& solido);
    void rescatar_cercano(std::vector<evento>& eventos);
    void actualizar_civiles(double dt);
    void reaparecer();

    parametros_rescate m_parametros;
    std::vector<rectangulo> m_techos;
    std::vector<punto> m_anclajes;
    std::vector<std::unique_ptr<civil>> m_civiles;
    std::optional<pendulo> m_pendulo;
    std::deque<muestra> m_recorrido;
    rectangulo m_salida{2590, 328, 130, 76};
    punto m_control{110, 410};
    double m_restante = 180.0;
    double m_preparacion_gancho = 0.0;
    int m_direccion_gancho = 1;
    double m_ancho_mundo = 2740.0;
    bool m_en_suelo = true;
};

#endif

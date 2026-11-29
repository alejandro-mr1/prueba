#ifndef INFILTRACION_H
#define INFILTRACION_H

#include "geometria.h"
#include "guardia.h"
#include "nivel.h"
#include "percepcion.h"

#include <memory>
#include <vector>

struct reflector
{
    punto origen;
    double central;
    double amplitud;
    double frecuencia;
    double fase;
    double alcance;
    double semi_apertura;

    double angulo(double tiempo, double factor_rapidez) const;
};

struct evidencia
{
    punto posicion;
    const char* nombre;
    bool recogida = false;
};

class infiltracion final : public nivel
{
public:
    infiltracion();
    void actualizar(const entrada& controles, double dt, std::vector<evento>& eventos) override;

    const std::vector<rectangulo>& paredes() const;
    const std::vector<std::unique_ptr<guardia>>& guardias() const;
    const std::vector<reflector>& reflectores() const;
    const std::vector<evidencia>& evidencias() const;
    const perfil_dificultad& perfil() const;
    const rectangulo& salida() const;
    double tiempo() const;
    double alerta() const;
    double proteccion() const;
    const char* aviso() const;

private:
    bool posicion_libre(punto posicion) const;
    void mover(const entrada& controles, double dt);
    void interactuar(std::vector<evento>& eventos);
    void actualizar_vigilancia(double ruido, double dt, std::vector<evento>& eventos);
    void registrar_deteccion(std::vector<evento>& eventos);

    static constexpr punto m_inicio{741, 484};
    rectangulo m_salida{469, 47, 76, 59};
    perfil_dificultad m_perfil;
    std::vector<rectangulo> m_paredes;
    std::vector<std::unique_ptr<guardia>> m_guardias;
    std::vector<reflector> m_reflectores;
    std::vector<evidencia> m_evidencias;
    double m_tiempo = 0.0;
    double m_exposicion = 0.0;
    double m_alerta = 0.0;
    double m_proteccion = 0.0;
    double m_tiempo_aviso = 0.0;
    const char* m_aviso = nullptr;
};

#endif

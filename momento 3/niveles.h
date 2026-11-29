#ifndef NIVELES_H
#define NIVELES_H

#include "batman.h"
#include "civil.h"
#include "guardia.h"
#include "percepcion.h"

#include <deque>
#include <memory>
#include <optional>
#include <vector>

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

struct parametros_rescate
{
    double gravedad = 790.0;
    double rapidez = 238.0;
    double impulso_normal = 318.0;
    double cuerda_minima = 170.0;
    double cuerda_maxima = 330.0;
    double rapidez_gancho = 1.35;
};

class pendulo
{
public:
    pendulo(punto anclaje, punto posicion, punto velocidad, double rapidez_minima, int orientacion);
    void avanzar(double gravedad, double dt);
    punto posicion() const;
    punto velocidad() const;
    punto anclaje() const;
    double longitud() const;

private:
    punto m_anclaje;
    double m_longitud;
    double m_angulo;
    double m_rapidez_angular;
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

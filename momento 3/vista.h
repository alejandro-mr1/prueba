#ifndef VISTA_H
#define VISTA_H

#include <QPixmap>
#include <QWidget>

#include <array>

class QPaintEvent;
class QPainter;
class infiltracion;
class partida;
class rescate;

class vista final : public QWidget
{
public:
    explicit vista(const partida& partida_actual, QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* evento_actual) override;

private:
    void pintar_menu(QPainter& pintor) const;

    void pintar_infiltracion(QPainter& pintor, const infiltracion& nivel_actual) const;
    bool pintar_evidencias(QPainter& pintor, const infiltracion& nivel_actual, bool detective) const;
    void pintar_personajes_infiltracion(QPainter& pintor, const infiltracion& nivel_actual) const;

    void pintar_rescate(QPainter& pintor, const rescate& nivel_actual) const;
    bool pintar_civiles(QPainter& pintor, const rescate& nivel_actual) const;
    void pintar_batman_lateral(QPainter& pintor, const rescate& nivel_actual, bool cerca_de_civil,
                               bool anclaje_disponible) const;

    const partida& m_partida;
    QPixmap m_callejones;
    QPixmap m_azoteas;
    QPixmap m_evidencia;
    std::array<QPixmap, 4> m_batman_cenital;
    std::array<QPixmap, 4> m_guardia;
    std::array<QPixmap, 6> m_batman_lateral;
    std::array<QPixmap, 4> m_civiles;
};

#endif

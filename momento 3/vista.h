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
    void pintar_menu(QPainter& p) const;
    void pintar_infiltracion(QPainter& p, const infiltracion& nivel_actual) const;
    void pintar_rescate(QPainter& p, const rescate& nivel_actual) const;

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

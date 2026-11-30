#ifndef VENTANA_H
#define VENTANA_H

#include "audio.h"
#include "nivel.h"
#include "partida.h"

#include <QElapsedTimer>
#include <QSet>
#include <QTimer>
#include <QWidget>

#include <vector>

class QEvent;
class QFrame;
class QGridLayout;
class QKeyEvent;
class QLabel;
class QPushButton;
class vista;

class ventana final : public QWidget
{
public:
    ventana();

protected:
    void keyPressEvent(QKeyEvent* evento) override;
    void keyReleaseEvent(QKeyEvent* evento) override;
    void changeEvent(QEvent* evento) override;

private:
    void configurar_ventana();
    void configurar_interfaz();
    void conectar_senales();
    void configurar_temporizador();

    void actualizar();
    void sincronizar_pantalla();
    void ejecutar_accion_principal();
    void volver_al_menu();
    entrada entrada_actual();

    partida m_partida;
    audio m_audio;
    vista* m_vista;
    QGridLayout* m_capas;
    QFrame* m_panel;
    QLabel* m_categoria;
    QLabel* m_titulo;
    QLabel* m_descripcion;
    QPushButton* m_principal;
    QPushButton* m_menu;
    QTimer m_pulso;
    QElapsedTimer m_reloj;
    QSet<int> m_sostenidas;
    entrada m_pulsos;
    std::vector<evento> m_eventos;
    double m_acumulado = 0.0;
};

#endif

#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H

#include <QMainWindow>

class QComboBox;
class QStackedWidget;
class VistaJuego;
class Nivel;
class Aprendizaje;

// Ventana principal: menu, historia (cuadros de mensaje) y juego.
// Une la capa logica (crea los niveles) con la grafica (VistaJuego).
class VentanaPrincipal : public QMainWindow
{
    Q_OBJECT
public:
    explicit VentanaPrincipal(bool demo);   // demo: el nivel 2 dura 45 s en vez de 5 min
    ~VentanaPrincipal() override;

private slots:
    void jugar(int numero);
    void alTerminar(bool victoria);

private:
    QStackedWidget *pantallas_;
    QWidget *menu_;
    QComboBox *dificultad_;
    VistaJuego *vista_;
    Nivel *nivel_ = nullptr;
    Aprendizaje *memoria_[2];   // una por nivel; sobrevive a los reintentos
    int numero_ = 1;
    bool historia_ = false, demo_;
};

#endif

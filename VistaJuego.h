#ifndef VISTAJUEGO_H
#define VISTAJUEGO_H

#include <QElapsedTimer>
#include <QGraphicsView>
#include <QMap>

#include "fisica/Vector2D.h"

class QGraphicsPixmapItem;
class QSoundEffect;
class QTimer;
class Nivel;

// ---------------------------------------------------------------------------
// VistaJuego: donde se juega. Todo lo que se ve son sprites (PNG de la carpeta
// sprites/) puestos en una QGraphicsScene como QGraphicsPixmapItem.
//
// Ciclo de juego (QTimer de 16 ms -> slot tick()):
//   1. nivel->actualizar(dt)   la capa logica avanza
//   2. sincronizar()           cada entidad mueve / crea / borra su sprite (por id)
//   3. eventos del nivel       sonidos y mensajes
//   4. repintado               los sprites y el texto del HUD
// ---------------------------------------------------------------------------
class VistaJuego : public QGraphicsView
{
    Q_OBJECT
public:
    explicit VistaJuego(QWidget *parent = nullptr);
    void iniciar(Nivel *nivel);   // el nivel no se borra aqui: es de la ventana
    void detener();

signals:
    void nivelTerminado(bool victoria);

protected:
    void keyPressEvent(QKeyEvent *e) override;
    void keyReleaseEvent(QKeyEvent *e) override;
    void resizeEvent(QResizeEvent *e) override;
    void drawForeground(QPainter *p, const QRectF &zona) override;
    bool focusNextPrevChild(bool) override { return false; }   // Tab no cambia el foco

private slots:
    void tick();

private:
    void sincronizar();
    QGraphicsPixmapItem *sprite(int clave);
    void poner(QGraphicsPixmapItem *item, const QString &nombre, Vector2D pos, double alto,
               bool espejo = false, bool pies = true);
    void sonar(const QString &nombre);

    QGraphicsScene *escena_;
    QTimer *timer_;
    QElapsedTimer reloj_;
    Nivel *nivel_ = nullptr;
    QMap<int, QGraphicsPixmapItem *> sprites_;   // id de la entidad -> su sprite
    QGraphicsPixmapItem *tridente_ = nullptr;
    QMap<QString, QSoundEffect *> sonidos_;
    QString mensaje_;
    double relojMensaje_ = 0, relojFin_ = 0;
    bool pausa_ = false, verAgente_ = false;
};

#endif

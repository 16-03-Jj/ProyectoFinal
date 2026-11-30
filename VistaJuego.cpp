#include "gui/VistaJuego.h"

#include <QGraphicsPixmapItem>
#include <QKeyEvent>
#include <QMessageBox>
#include <QSet>
#include <QSoundEffect>
#include <QTimer>
#include <QtMath>

#include "logica/NivelRestaurante.h"
#include "logica/agente/AgenteInteligente.h"
#include "logica/agente/Aprendizaje.h"

namespace {
// Carga un PNG de los recursos (una sola vez). Si falta, lanza una excepcion.
QPixmap cargar(const QString &nombre)
{
    static QMap<QString, QPixmap> cache;
    if (!cache.contains(nombre)) {
        QPixmap px(":/sprites/" + nombre + ".png");
        if (px.isNull())
            throw std::runtime_error("Falta el sprite " + nombre.toStdString() + ".png");
        cache.insert(nombre, px);
    }
    return cache.value(nombre);
}

// Textos para el panel del agente y sonido de cada evento (en el orden de los enum).
const char *ACCIONES[] = {"Esperar", "Disparo directo", "Disparo anticipado", "Lanzar machete", "Golpear",
                          "Reposicionarse", "Disparo alto", "Disparo medio", "Disparo bajo", "Agacharse"};
const char *REACCIONES[] = {"Quieto", "Esquiva a la izquierda", "Esquiva a la derecha", "Tridente arriba",
                            "Tridente abajo"};
const char *SONIDOS[] = {"disparo", "machete", "golpe", "rebote", "trago", "dash", "sirena", ""};
}

VistaJuego::VistaJuego(QWidget *parent)
    : QGraphicsView(parent), escena_(new QGraphicsScene(0, 0, 960, 600, this)), timer_(new QTimer(this))
{
    setScene(escena_);
    setRenderHint(QPainter::SmoothPixmapTransform);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setBackgroundBrush(Qt::black);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);   // el HUD cambia en cada cuadro
    connect(timer_, &QTimer::timeout, this, &VistaJuego::tick);

    for (QString n : {"disparo", "machete", "golpe", "rebote", "trago", "dash", "sirena", "victoria", "derrota",
                      "musica_finca", "musica_restaurante"}) {
        QSoundEffect *s = new QSoundEffect(this);   // hijo de la vista: Qt lo borra
        s->setSource(QUrl("qrc:/sonidos/" + n + ".wav"));
        s->setVolume(n.startsWith("musica") ? 0.35 : 0.7);
        if (n.startsWith("musica"))
            s->setLoopCount(QSoundEffect::Infinite);
        sonidos_[n] = s;
    }
}

void VistaJuego::iniciar(Nivel *nivel)
{
    detener();
    nivel_ = nivel;
    const bool finca = nivel_->numero() == 1;
    escena_->addPixmap(cargar(finca ? "fondo_finca" : "fondo_restaurante"))->setZValue(-1000);
    if (!finca) {
        tridente_ = escena_->addPixmap(cargar("tridente"));
        tridente_->setTransformationMode(Qt::SmoothTransformation);
        tridente_->setZValue(502);
    }
    pausa_ = false;
    relojFin_ = relojMensaje_ = 0;
    sonar(finca ? "musica_finca" : "musica_restaurante");
    sincronizar();
    fitInView(escena_->sceneRect(), Qt::KeepAspectRatio);
    reloj_.start();
    timer_->start(16);
    setFocus();
}

void VistaJuego::detener()
{
    timer_->stop();
    for (QSoundEffect *s : sonidos_)
        s->stop();
    escena_->clear();   // borra todos los sprites de la escena
    sprites_.clear();
    tridente_ = nullptr;
    nivel_ = nullptr;
}

void VistaJuego::tick()
{
    const double dt = reloj_.restart() / 1000.0;
    if (pausa_) {
        viewport()->update();
        return;
    }
    try {
        nivel_->actualizar(dt);
        sincronizar();
    } catch (const std::exception &e) {   // por ejemplo, un sprite que falta
        timer_->stop();
        QMessageBox::critical(this, "Error", e.what());
        emit nivelTerminado(false);
        return;
    }

    for (const EventoJuego &ev : nivel_->tomarEventos()) {
        sonar(SONIDOS[int(ev.tipo)]);
        if (!ev.texto.empty()) {
            mensaje_ = QString::fromStdString(ev.texto);
            relojMensaje_ = 2.5;
        }
        if (ev.tipo == Evento::Policia) {   // entran tres policias
            for (double x : {820, 900, 140}) {
                QGraphicsPixmapItem *policia = escena_->addPixmap(QPixmap());
                policia->setTransformationMode(Qt::SmoothTransformation);
                poner(policia, "policia", Vector2D(x, NivelRestaurante::SUELO), 170);
            }
        }
    }
    relojMensaje_ -= dt;

    if (nivel_->estado() != Estado::Jugando) {   // se deja ver el final 3 segundos
        if (relojFin_ == 0) {
            sonidos_["musica_finca"]->stop();
            sonidos_["musica_restaurante"]->stop();
            sonar(nivel_->estado() == Estado::Victoria ? "victoria" : "derrota");
        }
        relojFin_ += dt;
        if (relojFin_ > 3) {
            timer_->stop();
            emit nivelTerminado(nivel_->estado() == Estado::Victoria);
            return;
        }
    }
    viewport()->update();
}

// Cada entidad logica tiene un sprite con su mismo id. Aqui se crean los que
// faltan, se actualizan todos y se borran los de entidades que ya no existen.
void VistaJuego::sincronizar()
{
    QSet<int> vivos;
    for (const Entidad *e : nivel_->entidades()) {
        vivos.insert(e->id());
        QGraphicsPixmapItem *s = sprite(e->id());
        const Vector2D pos = e->posicion();
        switch (e->tipo()) {
        case Tipo::Octavio: {
            const Octavio *o = static_cast<const Octavio *>(e);
            if (nivel_->numero() == 1) {
                poner(s, "octavio", pos, o->fortachon() ? 80 : 67, o->lado() < 0, false);   // fortachon: mas grande
            } else {
                const double x = static_cast<const NivelRestaurante *>(nivel_)->xTorso();   // con tambaleo
                poner(s, "octavio_lateral", Vector2D(x, pos.y), 140, o->lado() < 0);
                s->setZValue(501);
            }
            s->setRotation(o->atacando() ? 25 * o->lado() : qRadiansToDegrees(o->inclinacion()) * 0.35);
            s->setOpacity(o->tiempoDesdeGolpe() < 0.6 && int(o->tiempoDesdeGolpe() * 20) % 2 ? 0.3 : 1);
            break;
        }
        case Tipo::Andres: {
            const bool asustado = static_cast<const Personaje *>(e)->tiempoDesdeGolpe() < 1.2;
            poner(s, asustado ? "andres_asustado" : "andres", pos, 205);
            break;
        }
        case Tipo::Narco: {
            const Narco *n = static_cast<const Narco *>(e);
            const QString nombres[] = {"pistolero", "machetero", "jefe"};
            poner(s, nombres[int(n->rol())], pos, n->rol() == Narco::Rol::Jefe ? 75 : 67, n->lado() < 0, false);
            s->setOpacity(n->vivo() ? 1 : 0.35);   // derrotado: tendido y transparente
            s->setRotation(n->vivo() ? 0 : 90);
            break;
        }
        case Tipo::Tirador: {
            const Tirador *t = static_cast<const Tirador *>(e);
            const bool agachado = t->estado() == Tirador::Estado::Agachado;
            poner(s, agachado ? "tirador_agachado" : "tirador", pos, agachado ? 80 : 165, t->lado() < 0);
            s->setRotation(t->estado() == Tirador::Estado::Aturdido ? 12 : 0);
            break;
        }
        case Tipo::Bala: {
            const Vector2D v = static_cast<const Bala *>(e)->velocidad();
            poner(s, "bala", pos, 6, false, false);
            s->setRotation(qRadiansToDegrees(std::atan2(v.y, v.x)));
            s->setZValue(2000);
            break;
        }
        case Tipo::Machete: {
            const Machete *m = static_cast<const Machete *>(e);
            poner(s, "machete", Vector2D(pos.x, pos.y - m->altura()), 30, false, false);   // a su altura z
            s->setRotation(m->giro());
            s->setZValue(2000);
            vivos.insert(-e->id());   // la marca de donde va a caer usa el id negativo
            poner(sprite(-e->id()), "marca_impacto", m->destino(), 72, false, false);
            sprite(-e->id())->setZValue(-500);
            break;
        }
        case Tipo::Obstaculo: {
            const Obstaculo *o = static_cast<const Obstaculo *>(e);
            poner(s, QString::fromStdString(o->clase()), pos, o->rect().h, false, false);
            break;
        }
        case Tipo::Aguardiente: {
            const double r = static_cast<const Aguardiente *>(e)->restante();
            poner(s, "botella", pos, 40, false, false);
            s->setVisible(r > 2.5 || int(r * 8) % 2);   // parpadea antes de evaporarse
            break;
        }
        }
    }
    for (auto it = sprites_.begin(); it != sprites_.end();) {
        if (vivos.contains(it.key())) {
            ++it;
        } else {
            delete it.value();   // al borrar el item, Qt lo saca de la escena
            it = sprites_.erase(it);
        }
    }

    // Tridente (nivel 2): su punta va justo donde la fisica dice que cubre.
    if (tridente_) {
        const NivelRestaurante *r = static_cast<const NivelRestaurante *>(nivel_);
        const Octavio &o = r->octavio();
        double arriba, abajo;
        r->bandaTridente(arriba, abajo);
        const bool alta = o.postura() == Postura::Alta;
        const double escala = 157.0 / tridente_->pixmap().height();
        tridente_->setOffset(-tridente_->pixmap().width() / 2.0, 0);           // el origen es la punta
        tridente_->setTransform(QTransform::fromScale(escala, alta ? escala : -escala));   // abajo: volteado
        tridente_->setPos(r->xTridente(), alta ? arriba : abajo);
        tridente_->setRotation(qRadiansToDegrees(o.inclinacion()));
        tridente_->setOpacity(o.cambiandoPostura() ? 0.3 : 1);
    }
}

QGraphicsPixmapItem *VistaJuego::sprite(int clave)
{
    QGraphicsPixmapItem *&item = sprites_[clave];   // si no existe, QMap lo crea en nullptr
    if (!item) {
        item = escena_->addPixmap(QPixmap());
        item->setTransformationMode(Qt::SmoothTransformation);
    }
    return item;
}

// Pone el PNG 'nombre' en 'pos' con la altura dada. 'pies': el punto de
// apoyo son los pies (vista lateral); si no, el centro (vista desde arriba).
void VistaJuego::poner(QGraphicsPixmapItem *item, const QString &nombre, Vector2D pos, double alto,
                       bool espejo, bool pies)
{
    const QPixmap px = cargar(nombre);
    if (item->pixmap().cacheKey() != px.cacheKey())
        item->setPixmap(px);
    item->setOffset(-px.width() / 2.0, pies ? -px.height() : -px.height() / 2.0);
    const double escala = alto / px.height();
    item->setTransform(QTransform::fromScale(espejo ? -escala : escala, escala));
    item->setPos(pos.x, pos.y);
    item->setZValue(pos.y);   // lo que esta mas abajo se dibuja encima
}

void VistaJuego::sonar(const QString &nombre)
{
    if (QSoundEffect *s = sonidos_.value(nombre, nullptr))
        s->play();
}

// ------------------------------- Teclado -----------------------------------
void VistaJuego::keyPressEvent(QKeyEvent *e)
{
    if (!nivel_ || e->isAutoRepeat())
        return;
    EntradaJugador &in = nivel_->entrada();
    switch (e->key()) {
    case Qt::Key_W: case Qt::Key_Up:    in.arriba = in.alta = true; break;
    case Qt::Key_S: case Qt::Key_Down:  in.abajo = in.baja = true; break;
    case Qt::Key_A: case Qt::Key_Left:  in.izquierda = true; break;
    case Qt::Key_D: case Qt::Key_Right: in.derecha = true; break;
    case Qt::Key_Space: in.ataque = true; break;
    case Qt::Key_Shift: in.dash = true; break;
    case Qt::Key_P:     pausa_ = !pausa_; break;
    case Qt::Key_Tab:   verAgente_ = !verAgente_; break;
    }
}

void VistaJuego::keyReleaseEvent(QKeyEvent *e)
{
    if (!nivel_ || e->isAutoRepeat())
        return;
    EntradaJugador &in = nivel_->entrada();
    switch (e->key()) {
    case Qt::Key_W: case Qt::Key_Up:    in.arriba = false; break;
    case Qt::Key_S: case Qt::Key_Down:  in.abajo = false; break;
    case Qt::Key_A: case Qt::Key_Left:  in.izquierda = false; break;
    case Qt::Key_D: case Qt::Key_Right: in.derecha = false; break;
    }
}

void VistaJuego::resizeEvent(QResizeEvent *e)
{
    QGraphicsView::resizeEvent(e);
    fitInView(escena_->sceneRect(), Qt::KeepAspectRatio);
}

// --------------------------------- HUD -------------------------------------
// El HUD es solo texto (no se dibuja ninguna imagen con codigo).
void VistaJuego::drawForeground(QPainter *p, const QRectF &)
{
    if (!nivel_)
        return;
    auto texto = [p](const QRectF &r, const QString &t, int alineacion) {
        p->setPen(Qt::black);
        p->drawText(r.translated(2, 2), alineacion, t);   // sombra para que se lea
        p->setPen(Qt::white);
        p->drawText(r, alineacion, t);
    };
    QFont fuente = p->font();
    fuente.setPixelSize(20);
    fuente.setBold(true);
    p->setFont(fuente);
    texto(QRectF(14, 8, 940, 30), QString::fromStdString(nivel_->textoHud()), Qt::AlignLeft);
    if (relojMensaje_ > 0)
        texto(QRectF(0, 190, 960, 40), mensaje_, Qt::AlignCenter);
    if (pausa_)
        texto(QRectF(0, 260, 960, 40), "PAUSA  (P para seguir)", Qt::AlignCenter);
    for (const Enemigo *e : nivel_->enemigos())   // aviso: este tirador va a disparar
        if (e->tipo() == Tipo::Tirador && static_cast<const Tirador *>(e)->estado() == Tirador::Estado::Apuntando)
            texto(QRectF(e->posicion().x - 20, 285, 40, 30), "!", Qt::AlignCenter);

    if (!verAgente_)
        return;
    // Tecla Tab: lo que aprendio la banda y la ultima decision de cada enemigo.
    fuente.setPixelSize(14);
    p->setFont(fuente);
    const Aprendizaje &m = nivel_->memoria();
    QString t = QString("MEMORIA DE LA BANDA (%1 muestras)\n").arg(m.muestras());
    for (Reaccion r : m.posibles())
        t += QString("   %1: %2%\n").arg(REACCIONES[int(r)]).arg(qRound(m.probabilidad(r) * 100));
    for (const Enemigo *e : nivel_->enemigos()) {
        const Decision &d = e->agente()->ultimaDecision();
        t += QString("%1 -> %2 (u = %3)%4\n")
                 .arg(QString::fromStdString(e->nombre()), ACCIONES[int(d.accion)])
                 .arg(d.utilidad, 0, 'f', 2)
                 .arg(d.explorando ? "  explorando" : "");
    }
    texto(QRectF(540, 45, 410, 300), t, Qt::AlignLeft);
}

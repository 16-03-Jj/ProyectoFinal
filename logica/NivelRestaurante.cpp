#include "logica/NivelRestaurante.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "logica/agente/Aprendizaje.h"

namespace {
// Alturas en pantalla (y crece hacia abajo; el piso esta en y = 500).
const double TORSO_ARRIBA = 372, TORSO_ABAJO = 455;   // donde una bala le pega a Octavio
const double ALTO_ANDRES = 205, ALTO_TIRADOR = 165;
}

NivelRestaurante::NivelRestaurante(const Dificultad &d, Aprendizaje *memoria, double duracion)
    : Nivel(2, d, memoria), duracion_(duracion)
{
    andres_ = new Personaje(Tipo::Andres, Vector2D(X_ANDRES, SUELO), 24, 6);
    escenario_.push_back(andres_);
    octavio_ = new Octavio(Vector2D(X_ANDRES + 80, SUELO), 10, true, d.tambaleo);
    crearTirador(890);
    emitir(Evento::Mensaje, "¡Resiste hasta que llegue la policía!");
}

void NivelRestaurante::crearTirador(double x)
{
    enemigos_.push_back(new Tirador(Vector2D(x, SUELO), dif_.cadencia * 1.5, dif_.tiempoApuntado, this));
    enemigos_.back()->conectarAgente(memoria_, dif_);
}

void NivelRestaurante::paso(double dt)
{
    // 1. Octavio se mueve en una franja y cubre el lado en el que esta respecto a Andres.
    octavio_->mover(Vector2D(entrada_.derecha - entrada_.izquierda, 0));
    if (entrada_.alta) octavio_->setPostura(Postura::Alta);
    if (entrada_.baja) octavio_->setPostura(Postura::Baja);
    entrada_.alta = entrada_.baja = false;
    octavio_->actualizar(dt);
    Vector2D p = octavio_->posicion();
    p.x = std::clamp(p.x, 250.0, 750.0);
    octavio_->setPosicion(p);
    octavio_->setLado(p.x >= X_ANDRES ? 1 : -1);
    andres_->actualizar(dt);

    // 2. Fases segun el tiempo transcurrido.
    if (fase_ == 1 && tiempo_ > duracion_ / 3) {
        fase_ = 2;
        crearTirador(840);
        emitir(Evento::Mensaje, "¡Llegó otro tirador!");
    } else if (fase_ == 2 && tiempo_ > 2 * duracion_ / 3) {
        fase_ = 3;
        static_cast<Tirador *>(enemigos_.back())->flanquear();
        emitir(Evento::Mensaje, "¡Flanco izquierdo!");
        if (dif_.tiradores > 2)
            crearTirador(915);
    }

    // 3. Tiradores y balas (en este nivel todos los proyectiles son balas).
    for (Enemigo *e : enemigos_)
        e->actualizar(dt);
    for (Proyectil *b : proyectiles_) {
        b->actualizar(dt);
        resolverBala(static_cast<Bala *>(b));
    }

    if (!andres_->vivo() || !octavio_->vivo()) {
        estado_ = Estado::Derrota;
    } else if (tiempo_ >= duracion_) {
        estado_ = Estado::Victoria;
        emitir(Evento::Policia, "¡Llegó la policía! Andrés está a salvo.");
    }
}

// Franja vertical que cubre el tridente. Al inclinarse por el tambaleo, su
// largo proyectado es L cos(theta): la punta baja y cubre menos.
void NivelRestaurante::bandaTridente(double &arriba, double &abajo) const
{
    const double c = std::cos(octavio_->inclinacion());
    if (octavio_->postura() == Postura::Alta) {
        arriba = 405 - 112 * c;
        abajo = arriba + 45;
    } else {
        abajo = 430 + 60 * c;
        arriba = abajo - 45;
    }
}

void NivelRestaurante::resolverBala(Bala *b)
{
    const Vector2D q = b->posicion();
    if (b->rebotada()) {   // la bala devuelta puede aturdir a un tirador
        for (Enemigo *e : enemigos_) {
            Tirador *t = static_cast<Tirador *>(e);
            if (t->vulnerable() && std::fabs(q.x - t->posicion().x) < 20 && q.y > SUELO - ALTO_TIRADOR) {
                t->aturdir();
                b->desactivar();
                emitir(Evento::Mensaje, "¡Tome de su propio chocolate!");
                return;
            }
        }
        if (q.y > SUELO || q.x < -40 || q.x > 1000)
            b->desactivar();
        return;
    }

    // APRENDIZAJE: que postura tenia Octavio cuando le llego una bala alta o baja.
    if (!b->observada && std::fabs(q.x - xTorso()) < 40 && b->altura() != Altura::Media) {
        b->observada = true;
        memoria_->registrarReaccion(octavio_->postura() == Postura::Alta ? Reaccion::Alta : Reaccion::Baja);
    }

    const int sentido = b->velocidad().x > 0 ? 1 : -1;
    double arriba, abajo;
    bandaTridente(arriba, abajo);
    if (octavio_->lado() == -sentido && std::fabs(q.x - xTridente()) < 14 && !octavio_->cambiandoPostura()
        && q.y >= arriba && q.y <= abajo) {
        // REFLEXION: la normal del tridente se inclina con el tambaleo.
        const double sesgo = octavio_->postura() == Postura::Alta ? -0.2 : -0.5;
        b->rebotar(Vector2D(octavio_->lado(), sesgo).rotado(octavio_->inclinacion()), 0.8, 180);
        b->resultado(false);
        emitir(Evento::Rebote);
    } else if (std::fabs(q.x - xTorso()) < 14 && q.y >= TORSO_ARRIBA && q.y <= TORSO_ABAJO) {
        if (octavio_->danar(1)) {
            octavio_->golpeGuayabo(dif_.tambaleo * 0.5);   // el golpe lo hace tambalear mas
            emitir(Evento::Golpe);
        }
        b->desactivar();
        b->resultado(true);
    } else if (std::fabs(q.x - X_ANDRES) < 16 && q.y >= SUELO - ALTO_ANDRES) {
        andres_->danar(1);
        b->desactivar();
        b->resultado(true);
        emitir(Evento::Golpe, "¡Le dieron a Andrés!");
    } else if (q.x < -30 || q.x > 990) {
        b->desactivar();
        b->resultado(false);
    }
}

bool NivelRestaurante::amenaza(const Enemigo &yo) const
{
    // Hay amenaza si una bala rebotada viene hacia mi y esta a menos de 300 px.
    for (const Proyectil *p : proyectiles_) {
        const Bala *b = static_cast<const Bala *>(p);
        const double dx = yo.posicion().x - b->posicion().x;
        if (b->rebotada() && dx * b->velocidad().x > 0 && std::fabs(dx) < 300)
            return true;
    }
    return false;
}

bool NivelRestaurante::turnoOcupado(const Enemigo &yo) const
{
    // Los tiradores se turnan: nadie dispara si otro esta apuntando o si
    // todavia hay una bala en camino hacia Andres.
    for (const Enemigo *e : enemigos_)
        if (e != &yo && static_cast<const Tirador *>(e)->estado() == Tirador::Estado::Apuntando)
            return true;
    for (const Proyectil *p : proyectiles_) {
        const Bala *b = static_cast<const Bala *>(p);
        if (!b->rebotada() && (X_ANDRES - b->posicion().x) * b->velocidad().x > 0)
            return true;
    }
    return false;
}

void NivelRestaurante::disparar(Enemigo &yo, Vector2D, Altura altura, Accion accion)
{
    // Alta: cabeza de Andres. Media: torso de Octavio. Baja: piernas de Andres.
    const double y = (altura == Altura::Alta ? 318 : altura == Altura::Baja ? 478 : 415) + azar(-7, 7);
    const int lado = yo.lado();
    proyectiles_.push_back(new Bala(Vector2D(yo.posicion().x + 30 * lado, y),
                                    Vector2D(lado * dif_.velocidadBala, 0), altura, memoria_, accion));
    emitir(Evento::Disparo);
}

std::string NivelRestaurante::textoHud() const
{
    const int s = int(std::ceil(std::max(0.0, duracion_ - tiempo_)));
    char reloj[16];
    std::snprintf(reloj, sizeof reloj, "%d:%02d", s / 60, s % 60);
    return std::string(reloj) + "    Andrés " + std::to_string(andres_->vida()) + "/6    Octavio "
           + std::to_string(octavio_->vida()) + "/10    Tridente "
           + (octavio_->postura() == Postura::Alta ? "ARRIBA" : "ABAJO") + "    Fase " + std::to_string(fase_);
}

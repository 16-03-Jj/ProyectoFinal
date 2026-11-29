#include "logica/Octavio.h"

#include "fisica/Oscilaciones.h"

namespace {
const double PI = 3.14159265358979;
const double VELOCIDAD = 230, VELOCIDAD_LATERAL = 260, VELOCIDAD_DASH = 700;   // [px/s]
}

Octavio::Octavio(Vector2D posicion, int vida, bool vistaLateral, double guayabo)
    : Personaje(Tipo::Octavio, posicion, 16, vida), lateral_(vistaLateral)
{
    if (lateral_)   // guayabo: A0 segun la dificultad, gamma 0.2, f 0.9 Hz, amplitud maxima 50 px
        guayabo_ = new OscilacionAmortiguada(guayabo, 0.2, 2 * PI * 0.9, 50);
}

Octavio::~Octavio()
{
    delete fortachon_;
    delete guayabo_;
}

void Octavio::actualizar(double dt)
{
    Personaje::actualizar(dt);
    relojDash_ -= dt;
    recargaDash_ -= dt;
    recargaAtaque_ -= dt;
    relojAtaque_ += dt;
    relojCambio_ -= dt;

    if (lateral_) {                  // nivel 2: solo se mueve de lado a lado
        pos_.x += dir_.x * VELOCIDAD_LATERAL * dt;
        guayabo_->actualizar(dt);
        return;
    }
    if (dir_.x != 0)
        lado_ = dir_.x > 0 ? 1 : -1;
    pos_ = pos_ + (enDash() ? dirDash_ * VELOCIDAD_DASH : dir_ * VELOCIDAD) * dt;

    if (fortachon_) {
        // OSCILACION ARMONICA: al movimiento se le suma lo que cambio x_osc(t) en este cuadro.
        fortachon_->actualizar(dt);
        const double d = fortachon_->desplazamiento();
        pos_.x += d - ultimoDesplazamiento_;
        ultimoDesplazamiento_ = d;
        tiempoFortachon_ -= dt;
        if (tiempoFortachon_ <= 0) {
            delete fortachon_;
            fortachon_ = nullptr;
        }
    }
}

bool Octavio::danar(int cantidad)
{
    if (enDash())
        return false;   // el dash da invulnerabilidad
    return Personaje::danar(cantidad);
}

bool Octavio::dash()
{
    if (recargaDash_ > 0 || lateral_)
        return false;
    dirDash_ = dir_.norma() > 0 ? dir_ : Vector2D(lado_, 0);
    relojDash_ = 0.18;    // 700 px/s * 0.18 s = 126 px
    recargaDash_ = 1.5;
    return true;
}

bool Octavio::atacar()
{
    if (recargaAtaque_ > 0)
        return false;
    recargaAtaque_ = 0.45;
    relojAtaque_ = 0;
    return true;
}

void Octavio::tomarAguardiente()
{
    if (!fortachon_) {
        fortachon_ = new OscilacionArmonica(16, 2 * PI * 1.3);
        ultimoDesplazamiento_ = fortachon_->desplazamiento();
    }
    tiempoFortachon_ = 10;
}

void Octavio::golpeGuayabo(double extra)
{
    if (guayabo_)
        guayabo_->golpe(extra);
}

double Octavio::tambaleo() const
{
    return guayabo_ ? guayabo_->desplazamiento() : 0;
}

double Octavio::intensidadTambaleo() const
{
    return guayabo_ ? guayabo_->intensidad() : 0;
}

void Octavio::setPostura(Postura p)
{
    if (p == postura_)
        return;
    postura_ = p;
    relojCambio_ = 0.15;   // mientras sube o baja el tridente no cubre
}

#ifndef OSCILACIONES_H
#define OSCILACIONES_H

#include "fisica/ModeloFisico.h"

// FISICA 3a - Oscilacion armonica: x(t) = A cos(w t)   (fortachon, nivel 1).
// posicion() devuelve el desplazamiento como vector (x, 0).
class OscilacionArmonica : public ModeloFisico
{
public:
    OscilacionArmonica(double amplitud, double omega);
    virtual double envolvente() const { return A_; }   // amplitud en el instante t
    double desplazamiento() const { return envolvente() * std::cos(w_ * t_); }
    Vector2D posicion() const override { return Vector2D(desplazamiento(), 0); }

protected:
    double A_, w_;
};

// FISICA 3 - Oscilacion amortiguada: x(t) = A e^(-gamma t) cos(w t)   (guayabo, nivel 2).
// Hereda de la armonica y solo cambia la envolvente.
class OscilacionAmortiguada : public OscilacionArmonica
{
public:
    OscilacionAmortiguada(double amplitud, double gamma, double omega, double amplitudMaxima);
    double envolvente() const override { return A_ * std::exp(-gamma_ * t_); }
    void golpe(double extra);                                    // cada impacto suma amplitud
    double intensidad() const { return envolvente() / Amax_; }   // 0..1

private:
    double gamma_, Amax_;
};

#endif

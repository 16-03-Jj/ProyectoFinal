#ifndef MOVIMIENTOS_H
#define MOVIMIENTOS_H

#include "fisica/ModeloFisico.h"

// Movimiento rectilineo uniforme: p = p0 + v t.
// No cuenta como fisica del proyecto; lo usan las balas antes de rebotar.
class MovimientoRectilineo : public ModeloFisico
{
public:
    MovimientoRectilineo(Vector2D inicio, Vector2D velocidad) : p0_(inicio), v_(velocidad) {}
    Vector2D posicion() const override { return p0_ + v_ * t_; }
    Vector2D velocidad() const override { return v_; }

private:
    Vector2D p0_, v_;
};

// FISICA 1 - Movimiento parabolico (machete, nivel 1).
//   avance sobre el suelo:  s(t) = origen + (destino - origen) * t / T
//   altura:                 z(t) = z0 + vz t - g t^2 / 2,   con vz tal que z(T) = 0
class MovimientoParabolico : public ModeloFisico
{
public:
    MovimientoParabolico(Vector2D origen, Vector2D destino, double tiempoVuelo, double gravedad,
                         double alturaInicial);
    Vector2D posicion() const override;
    Vector2D velocidad() const override { return (destino_ - origen_) * (1 / T_); }
    bool terminado() const override { return t_ >= T_; }
    double altura() const;
    Vector2D destino() const { return destino_; }

private:
    Vector2D origen_, destino_;
    double T_, g_, z0_, vz_;
};

// FISICA 2 - Reflexion (bala contra el tridente, nivel 2).
//   v' = v - (1 + e)(v . n) n        y despues vuela con gravedad:
//   p(t) = p0 + v' t + (0, g t^2 / 2)
class Reflexion : public ModeloFisico
{
public:
    Reflexion(Vector2D punto, Vector2D vIncidente, Vector2D normal, double restitucion, double gravedad);
    Vector2D posicion() const override;
    Vector2D velocidad() const override { return v_ + Vector2D(0, g_ * t_); }
    bool terminado() const override { return t_ > 3; }

private:
    Vector2D p0_, v_;
    double g_;
};

#endif

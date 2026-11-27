#ifndef MODELOFISICO_H
#define MODELOFISICO_H

#include <stdexcept>
#include "fisica/Vector2D.h"

// Clase base abstracta de todas las fisicas (jerarquia propia, sin Qt).
// Todos los modelos son analiticos: su estado depende solo del tiempo t.
// actualizar(dt) avanza el reloj y cada modelo calcula su posicion con su
// propia ecuacion (polimorfismo: quien lo usa no sabe que fisica es).
class ModeloFisico
{
public:
    virtual ~ModeloFisico() = default;

    void actualizar(double dt)
    {
        if (dt < 0)
            throw std::invalid_argument("ModeloFisico: dt no puede ser negativo");
        t_ += dt;
    }

    virtual Vector2D posicion() const = 0;
    virtual Vector2D velocidad() const { return Vector2D(); }
    virtual bool terminado() const { return false; }
    double tiempo() const { return t_; }

protected:
    double t_ = 0;
};

#endif

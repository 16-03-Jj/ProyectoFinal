#include "logica/Entidad.h"

#include <algorithm>

int Entidad::contador_ = 0;

Entidad::Entidad(Tipo tipo, Vector2D posicion, double radio)
    : pos_(posicion), radio_(radio), id_(++contador_), tipo_(tipo)
{
}

Personaje::Personaje(Tipo tipo, Vector2D posicion, double radio, int vida)
    : Entidad(tipo, posicion, radio), vida_(vida), vidaMax_(vida)
{
}

void Personaje::actualizar(double dt)
{
    relojGolpe_ += dt;
    invulnerable_ = std::max(0.0, invulnerable_ - dt);
}

bool Personaje::danar(int cantidad)
{
    if (!vivo() || invulnerable_ > 0)
        return false;
    vida_ = std::max(0, vida_ - cantidad);
    relojGolpe_ = 0;
    invulnerable_ = 0.3;
    return true;
}

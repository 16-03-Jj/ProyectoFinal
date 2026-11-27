#include "fisica/Movimientos.h"

#include <algorithm>

MovimientoParabolico::MovimientoParabolico(Vector2D origen, Vector2D destino, double tiempoVuelo,
                                           double gravedad, double alturaInicial)
    : origen_(origen), destino_(destino), T_(tiempoVuelo), g_(gravedad), z0_(alturaInicial)
{
    if (tiempoVuelo <= 0 || gravedad <= 0)
        throw std::invalid_argument("Parabolico: el tiempo de vuelo y la gravedad deben ser > 0");
    vz_ = (0.5 * g_ * T_ * T_ - z0_) / T_;   // despejado de z(T) = 0
}

Vector2D MovimientoParabolico::posicion() const
{
    return origen_ + (destino_ - origen_) * std::min(1.0, t_ / T_);
}

double MovimientoParabolico::altura() const
{
    const double t = std::min(t_, T_);
    return std::max(0.0, z0_ + vz_ * t - 0.5 * g_ * t * t);
}

Reflexion::Reflexion(Vector2D punto, Vector2D vIncidente, Vector2D normal, double restitucion,
                     double gravedad)
    : p0_(punto), g_(gravedad)
{
    if (restitucion < 0 || restitucion > 1)
        throw std::invalid_argument("Reflexion: la restitucion debe estar entre 0 y 1");
    const Vector2D n = normal.unitario();
    const double vn = vIncidente.punto(n);
    // Solo hay choque si la bala se acerca a la superficie (v . n < 0).
    v_ = (vn < 0) ? vIncidente - n * ((1 + restitucion) * vn) : vIncidente;
}

Vector2D Reflexion::posicion() const
{
    return p0_ + v_ * t_ + Vector2D(0, 0.5 * g_ * t_ * t_);
}

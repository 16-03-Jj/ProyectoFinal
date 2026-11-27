#include "fisica/Oscilaciones.h"

#include <algorithm>

OscilacionArmonica::OscilacionArmonica(double amplitud, double omega) : A_(amplitud), w_(omega)
{
    if (amplitud < 0 || omega <= 0)
        throw std::invalid_argument("Oscilacion: la amplitud debe ser >= 0 y omega > 0");
}

OscilacionAmortiguada::OscilacionAmortiguada(double amplitud, double gamma, double omega,
                                             double amplitudMaxima)
    : OscilacionArmonica(amplitud, omega), gamma_(gamma), Amax_(amplitudMaxima)
{
    if (gamma < 0 || amplitudMaxima <= 0)
        throw std::invalid_argument("Oscilacion amortiguada: gamma >= 0 y amplitud maxima > 0");
}

void OscilacionAmortiguada::golpe(double extra)
{
    A_ = std::min(envolvente() + extra, Amax_);
    t_ = 0;   // la oscilacion vuelve a empezar con la nueva amplitud
}

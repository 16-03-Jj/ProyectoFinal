#include "logica/agente/Aprendizaje.h"

#include <cmath>

Aprendizaje::Aprendizaje(const std::vector<Reaccion> &posibles) : posibles_(posibles)
{
    for (Reaccion r : posibles_)
        frecuencia_[r] = 1.0 / posibles_.size();   // al principio todas igual de probables
}

void Aprendizaje::setAlfa(double alfa)
{
    if (alfa <= 0 || alfa > 1)
        throw ErrorJuego("Aprendizaje: alfa debe estar en (0, 1]");
    alfa_ = alfa;
}

void Aprendizaje::registrarReaccion(Reaccion r)
{
    if (frecuencia_.count(r) == 0)
        return;   // reaccion que no aplica a este nivel
    for (auto &par : frecuencia_)
        par.second = (1 - alfa_) * par.second + alfa_ * (par.first == r ? 1 : 0);
    ++muestras_;
}

void Aprendizaje::registrarResultado(Accion a, bool acerto)
{
    double &e = efectividad_.emplace(a, 0.5).first->second;   // 0.5 la primera vez
    e = (1 - alfa_) * e + alfa_ * (acerto ? 1 : 0);
}

void Aprendizaje::observarDisparo(double instante, Vector2D posOctavio, Vector2D direccion)
{
    pendientes_.push_back({instante, posOctavio, direccion.unitario()});
    if (pendientes_.size() > 30)
        pendientes_.pop_front();
}

void Aprendizaje::revisarDisparos(double instante, Vector2D posOctavio)
{
    for (auto it = pendientes_.begin(); it != pendientes_.end();) {
        if (instante - it->instante < 0.5) {
            ++it;
            continue;
        }
        // Cuanto se movio Octavio de lado, visto desde la direccion del disparo.
        const double lateral = (posOctavio - it->pos).punto(it->dir.perpendicular());
        if (std::fabs(lateral) < 20)
            registrarReaccion(Reaccion::Quieto);
        else
            registrarReaccion(lateral > 0 ? Reaccion::Derecha : Reaccion::Izquierda);
        it = pendientes_.erase(it);
    }
}

double Aprendizaje::probabilidad(Reaccion r) const
{
    auto it = frecuencia_.find(r);
    return it == frecuencia_.end() ? 0 : it->second;
}

double Aprendizaje::efectividad(Accion a) const
{
    auto it = efectividad_.find(a);
    return it == efectividad_.end() ? 0.5 : it->second;
}

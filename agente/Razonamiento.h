#ifndef RAZONAMIENTO_H
#define RAZONAMIENTO_H

#include <random>

#include "logica/agente/MundoAgente.h"

class Aprendizaje;

// COMPONENTE 2 - RAZONAMIENTO.
// Calcula la UTILIDAD de cada accion del repertorio con el Percepto y la
// memoria, y elige la mayor. Con probabilidad epsilon elige otra al azar
// (exploracion "epsilon-greedy"), para seguir probando cosas nuevas.
class Razonamiento
{
public:
    explicit Razonamiento(double exploracion);
    Decision decidir(const Percepto &p, const Aprendizaje &memoria, const Enemigo &yo);

private:
    double utilidad(Accion a, const Percepto &p, const Aprendizaje &m) const;
    Vector2D anticipar(const Percepto &p, const Aprendizaje &m) const;

    double epsilon_;
    std::mt19937 azar_;
};

#endif

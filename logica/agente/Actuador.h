#ifndef ACTUADOR_H
#define ACTUADOR_H

#include <random>

#include "logica/agente/MundoAgente.h"

class Aprendizaje;

// COMPONENTE 3 - ACCION.
// Convierte la Decision en efectos sobre el mundo (disparar, lanzar, golpear,
// moverse, apuntar, agacharse), con un error de punteria. Despues de disparar
// le pide a la memoria que observe como reacciona Octavio.
class Actuador
{
public:
    explicit Actuador(double errorPunteria) : error_(errorPunteria), azar_(std::random_device{}()) {}
    void ejecutar(const Decision &d, Enemigo &yo, MundoAgente &mundo, Aprendizaje &memoria,
                  const Percepto &p);

private:
    double error_;
    std::mt19937 azar_;
};

#endif

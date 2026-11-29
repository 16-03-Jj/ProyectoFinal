#ifndef PERCEPCION_H
#define PERCEPCION_H

#include <deque>

#include "logica/agente/MundoAgente.h"

// COMPONENTE 1 - PERCEPCION.
// Lee el mundo con los sensores y entrega el Percepto con RETARDO, para
// simular el tiempo de reaccion: guarda lo percibido en un std::deque (entra
// por atras, sale por delante) y entrega lo que vio hace 'retardo' segundos.
class Percepcion
{
public:
    explicit Percepcion(double retardo) : retardo_(retardo) {}
    Percepto percibir(const MundoAgente &mundo, const Enemigo &yo);

private:
    double retardo_;
    std::deque<Percepto> memoria_;
};

#endif

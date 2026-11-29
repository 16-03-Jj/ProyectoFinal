#ifndef AGENTEINTELIGENTE_H
#define AGENTEINTELIGENTE_H

#include "logica/agente/MundoAgente.h"

class Aprendizaje;
class Percepcion;
class Razonamiento;
class Actuador;
struct Dificultad;

// El "cerebro" de narcos y tiradores. En cada ciclo:
//     PERCEPCION -> APRENDIZAJE -> RAZONAMIENTO -> ACCION
// Crea y borra (new/delete) su percepcion, razonamiento y actuador.
// La memoria (Aprendizaje) es compartida: no la borra.
class AgenteInteligente
{
public:
    AgenteInteligente(Enemigo *cuerpo, MundoAgente *mundo, Aprendizaje *memoria, const Dificultad &d);
    ~AgenteInteligente();
    AgenteInteligente(const AgenteInteligente &) = delete;
    AgenteInteligente &operator=(const AgenteInteligente &) = delete;

    void ciclo(double dt);
    const Decision &ultimaDecision() const { return decision_; }

private:
    Enemigo *cuerpo_;
    MundoAgente *mundo_;
    Aprendizaje *memoria_;
    Percepcion *percepcion_;
    Razonamiento *razonamiento_;
    Actuador *actuador_;
    double reloj_ = 0.5;
    Decision decision_;
};

#endif

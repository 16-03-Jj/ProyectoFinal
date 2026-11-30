#ifndef APRENDIZAJE_H
#define APRENDIZAJE_H

#include <list>
#include <map>
#include <vector>

#include "logica/agente/MundoAgente.h"

// COMPONENTE 4 - APRENDIZAJE.
// Guarda y resume lo que ha pasado, con promedios moviles exponenciales
// (lo reciente pesa mas, asi se adapta si el jugador cambia de habito):
//   frecuencia de cada reaccion:  f = (1 - alfa) f + alfa * [r observada]
//   efectividad de cada accion:   e = (1 - alfa) e + alfa * [acerto]
// La comparten todos los enemigos de un nivel (memoria de la banda).
class Aprendizaje
{
public:
    explicit Aprendizaje(const std::vector<Reaccion> &posibles);
    void setAlfa(double alfa);   // lanza ErrorJuego si no esta en (0, 1]

    void registrarReaccion(Reaccion r);
    void registrarResultado(Accion a, bool acerto);

    // Nivel 1: se anota cada disparo y 0.5 s despues se mira hacia donde se movio Octavio.
    void observarDisparo(double instante, Vector2D posOctavio, Vector2D direccion);
    void revisarDisparos(double instante, Vector2D posOctavio);

    double probabilidad(Reaccion r) const;
    double efectividad(Accion a) const;
    int muestras() const { return muestras_; }
    const std::vector<Reaccion> &posibles() const { return posibles_; }

private:
    struct Disparo { double instante; Vector2D pos, dir; };

    double alfa_ = 0.2;
    std::vector<Reaccion> posibles_;
    std::map<Reaccion, double> frecuencia_;
    std::map<Accion, double> efectividad_;
    std::list<Disparo> pendientes_;   // se borran de cualquier posicion en O(1)
    int muestras_ = 0;
};

#endif

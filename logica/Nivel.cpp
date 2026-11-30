#include "logica/Nivel.h"

#include <algorithm>

#include "logica/NivelFinca.h"
#include "logica/NivelRestaurante.h"
#include "logica/agente/Aprendizaje.h"

Nivel *Nivel::crear(int numero, const Dificultad &d, Aprendizaje *memoria, double duracion)
{
    if (numero == 1)
        return new NivelFinca(d, memoria);
    if (numero == 2)
        return new NivelRestaurante(d, memoria, duracion);
    throw ErrorJuego("No existe el nivel " + std::to_string(numero));
}

Nivel::Nivel(int numero, const Dificultad &d, Aprendizaje *memoria)
    : numero_(numero), dif_(d), memoria_(memoria), rng_(std::random_device{}())
{
    memoria_->setAlfa(d.aprendizaje);
}

Nivel::~Nivel()
{
    for (Proyectil *p : proyectiles_) delete p;
    for (Enemigo *e : enemigos_) delete e;
    for (Entidad *e : escenario_) delete e;
    delete octavio_;
}

void Nivel::actualizar(double dt)
{
    if (estado_ != Estado::Jugando)
        return;
    dt = std::min(dt, 0.04);   // si la ventana se congela, se evita un salto enorme
    tiempo_ += dt;
    paso(dt);
    // Se borran los proyectiles que ya terminaron.
    for (auto it = proyectiles_.begin(); it != proyectiles_.end();) {
        if ((*it)->activa()) {
            ++it;
        } else {
            delete *it;
            it = proyectiles_.erase(it);
        }
    }
}

std::vector<const Entidad *> Nivel::entidades() const
{
    std::vector<const Entidad *> v(escenario_.begin(), escenario_.end());
    v.insert(v.end(), enemigos_.begin(), enemigos_.end());
    v.push_back(octavio_);
    v.insert(v.end(), proyectiles_.begin(), proyectiles_.end());
    return v;
}

std::vector<EventoJuego> Nivel::tomarEventos()
{
    std::vector<EventoJuego> salida;
    salida.swap(eventos_);   // la interfaz se queda con los eventos y la cola queda vacia
    return salida;
}

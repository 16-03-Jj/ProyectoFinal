#include "logica/agente/Razonamiento.h"

#include <algorithm>
#include <vector>

#include "logica/Enemigos.h"
#include "logica/agente/Aprendizaje.h"

namespace {
const double INVALIDA = -1;   // la accion no se puede hacer ahora
}

Razonamiento::Razonamiento(double exploracion) : epsilon_(exploracion), azar_(std::random_device{}())
{
}

Decision Razonamiento::decidir(const Percepto &p, const Aprendizaje &memoria, const Enemigo &yo)
{
    // 1. Evaluar todo el repertorio y quedarse con la de mayor utilidad.
    Decision d;
    d.utilidad = INVALIDA;
    std::vector<Accion> validas;
    for (Accion a : yo.repertorio()) {
        const double u = utilidad(a, p, memoria);
        if (u < 0)
            continue;
        validas.push_back(a);
        if (u > d.utilidad) {
            d.accion = a;
            d.utilidad = u;
        }
    }
    // 2. Exploracion (nunca cuando hay que cubrirse de una bala).
    std::uniform_real_distribution<double> moneda(0, 1);
    if (validas.size() > 1 && d.accion != Accion::Agacharse && moneda(azar_) < epsilon_) {
        d.accion = validas[azar_() % validas.size()];
        d.utilidad = utilidad(d.accion, p, memoria);
        d.explorando = true;
    }
    // 3. A donde apuntar.
    const bool anticipa = d.accion == Accion::DispararAnticipado || d.accion == Accion::LanzarMachete;
    d.objetivo = anticipa ? anticipar(p, memoria) : p.octavio;
    return d;
}

Vector2D Razonamiento::anticipar(const Percepto &p, const Aprendizaje &m) const
{
    // Corre el punto de mira hacia el lado al que Octavio suele esquivar.
    const Vector2D lateral = (p.octavio - p.yo).unitario().perpendicular();
    const double sesgo = m.probabilidad(Reaccion::Derecha) - m.probabilidad(Reaccion::Izquierda);
    return p.octavio + lateral * (70 * sesgo);
}

double Razonamiento::utilidad(Accion a, const Percepto &p, const Aprendizaje &m) const
{
    const double d = p.distancia;
    const double ef = m.efectividad(a);
    switch (a) {
    case Accion::Esperar:
        return p.armaLista ? 0.05 : 0.3;

    // ------------------------------ Nivel 1 ------------------------------
    case Accion::DispararDirecto:   // conviene si Octavio se queda quieto o esta cerca
        if (!p.armaLista || !p.lineaLibre || d > 560) return INVALIDA;
        return 0.35 + 0.35 * m.probabilidad(Reaccion::Quieto) + (d < 180 ? 0.3 : 0) + 0.3 * ef;
    case Accion::DispararAnticipado:   // conviene si Octavio esquiva siempre hacia el mismo lado
        if (!p.armaLista || !p.lineaLibre || d > 560) return INVALIDA;
        return 0.2 + 0.6 * std::max(m.probabilidad(Reaccion::Izquierda), m.probabilidad(Reaccion::Derecha))
               + 0.3 * ef;
    case Accion::LanzarMachete:   // vuela por encima de los obstaculos
        if (!p.armaLista || d < 100 || d > 440) return INVALIDA;
        return 0.42 + 0.25 * ef + (p.lineaLibre ? 0 : 0.3);
    case Accion::Golpear:
        if (!p.armaLista || d > 60) return INVALIDA;
        return 0.9 + 0.2 * ef;
    case Accion::Reposicionarse:
        return 0.05 + (p.lineaLibre ? 0 : 0.55) + (d < 180 ? 0.3 : 0) + (d > 380 ? 0.45 : 0)
               + (p.armaLista ? 0 : 0.3);

    // ------------------------------ Nivel 2 ------------------------------
    case Accion::Agacharse:
        return p.amenaza ? 2 : INVALIDA;
    case Accion::DispararAlto:   // pega en la cabeza de Andres si el tridente esta abajo
        if (!p.armaLista || p.turnoOcupado) return INVALIDA;
        return 0.25 + 0.5 * m.probabilidad(Reaccion::Baja) + (p.postura == Postura::Baja ? 0.2 : 0)
               + 0.25 * ef + 0.15 * p.tambaleo;
    case Accion::DispararBajo:   // pega en las piernas si el tridente esta arriba
        if (!p.armaLista || p.turnoOcupado) return INVALIDA;
        return 0.25 + 0.5 * m.probabilidad(Reaccion::Alta) + (p.postura == Postura::Alta ? 0.2 : 0)
               + 0.25 * ef + 0.15 * p.tambaleo;
    case Accion::DispararMedio:   // pega seguro en Octavio y lo hace tambalear mas
        if (!p.armaLista || p.turnoOcupado) return INVALIDA;
        return 0.12 + 0.15 * ef + 0.25 * p.tambaleo;
    }
    return INVALIDA;
}

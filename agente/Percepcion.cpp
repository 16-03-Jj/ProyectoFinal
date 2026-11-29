#include "logica/agente/Percepcion.h"

#include "logica/Enemigos.h"

Percepto Percepcion::percibir(const MundoAgente &mundo, const Enemigo &yo)
{
    Percepto ahora;
    ahora.instante = mundo.tiempo();
    ahora.octavio = mundo.posicionOctavio();
    ahora.postura = mundo.posturaOctavio();
    ahora.tambaleo = mundo.tambaleoOctavio();
    ahora.amenaza = mundo.amenaza(yo);
    memoria_.push_back(ahora);

    // Se descarta lo que ya es mas viejo que el retardo.
    while (memoria_.size() > 1 && memoria_[1].instante <= ahora.instante - retardo_)
        memoria_.pop_front();

    Percepto p = memoria_.front();   // lo que "le llega al cerebro" en este momento
    p.yo = yo.posicion();            // lo propio se sabe sin retardo
    p.armaLista = yo.armaLista();
    p.turnoOcupado = mundo.turnoOcupado(yo);
    p.distancia = (p.octavio - p.yo).norma();
    p.lineaLibre = mundo.lineaLibre(p.yo, p.octavio);
    return p;
}

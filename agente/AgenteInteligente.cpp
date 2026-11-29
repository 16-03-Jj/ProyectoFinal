#include "logica/agente/AgenteInteligente.h"

#include "logica/Dificultad.h"
#include "logica/Enemigos.h"
#include "logica/agente/Actuador.h"
#include "logica/agente/Aprendizaje.h"
#include "logica/agente/Percepcion.h"
#include "logica/agente/Razonamiento.h"

AgenteInteligente::AgenteInteligente(Enemigo *cuerpo, MundoAgente *mundo, Aprendizaje *memoria,
                                     const Dificultad &d)
    : cuerpo_(cuerpo), mundo_(mundo), memoria_(memoria),
      percepcion_(new Percepcion(d.retardo)),
      razonamiento_(new Razonamiento(d.exploracion)),
      actuador_(new Actuador(d.errorPunteria))
{
}

AgenteInteligente::~AgenteInteligente()
{
    delete percepcion_;
    delete razonamiento_;
    delete actuador_;
}

void AgenteInteligente::ciclo(double dt)
{
    // 1. PERCEPCION: que estoy viendo (con retardo).
    const Percepto p = percepcion_->percibir(*mundo_, *cuerpo_);

    // 2. APRENDIZAJE: como reacciono Octavio a los disparos anteriores.
    memoria_->revisarDisparos(p.instante, p.octavio);

    // Solo decide cada 0.35 s y si no esta ocupado (salvo que haya una amenaza).
    reloj_ -= dt;
    if (reloj_ > 0 || (cuerpo_->ocupado() && !p.amenaza))
        return;
    reloj_ = 0.35;

    // 3. RAZONAMIENTO: la accion de mayor utilidad.
    decision_ = razonamiento_->decidir(p, *memoria_, *cuerpo_);

    // 4. ACCION: se ejecuta sobre el mundo.
    actuador_->ejecutar(decision_, *cuerpo_, *mundo_, *memoria_, p);
}

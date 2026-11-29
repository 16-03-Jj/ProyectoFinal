#include "logica/agente/Actuador.h"

#include "logica/Enemigos.h"
#include "logica/agente/Aprendizaje.h"

void Actuador::ejecutar(const Decision &d, Enemigo &yo, MundoAgente &mundo, Aprendizaje &memoria,
                        const Percepto &p)
{
    std::normal_distribution<double> error(0, error_);
    const Vector2D apuntado = yo.posicion() + (d.objetivo - yo.posicion()).rotado(error(azar_));

    switch (d.accion) {
    case Accion::Esperar:
        break;
    case Accion::DispararDirecto:
    case Accion::DispararAnticipado:
        mundo.disparar(yo, apuntado, Altura::Ninguna, d.accion);
        yo.recargar();
        memoria.observarDisparo(p.instante, p.octavio, apuntado - yo.posicion());
        break;
    case Accion::LanzarMachete:
        mundo.lanzarMachete(yo, apuntado, d.accion);
        yo.recargar();
        memoria.observarDisparo(p.instante, p.octavio, apuntado - yo.posicion());
        break;
    case Accion::Golpear:
        mundo.golpear(yo);
        yo.recargar();
        break;
    case Accion::Reposicionarse: {
        // Se ubica a unos 260 px de Octavio, girando un poco a su alrededor.
        std::uniform_real_distribution<double> giro(-0.6, 0.6);
        const Vector2D desde = (p.yo - p.octavio).unitario();
        yo.moverA(p.octavio + desde.rotado(giro(azar_)) * 260);
        break;
    }
    case Accion::DispararAlto:  yo.apuntar(Altura::Alta, d.accion); break;
    case Accion::DispararMedio: yo.apuntar(Altura::Media, d.accion); break;
    case Accion::DispararBajo:  yo.apuntar(Altura::Baja, d.accion); break;
    case Accion::Agacharse:     yo.agacharse(); break;
    }
}

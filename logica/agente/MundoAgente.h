#ifndef MUNDOAGENTE_H
#define MUNDOAGENTE_H

#include "fisica/Vector2D.h"
#include "logica/Tipos.h"

class Enemigo;

// Acciones que puede elegir el agente (cada enemigo tiene su repertorio).
enum class Accion {
    Esperar, DispararDirecto, DispararAnticipado, LanzarMachete, Golpear, Reposicionarse,  // nivel 1
    DispararAlto, DispararMedio, DispararBajo, Agacharse                                    // nivel 2
};

// Reacciones de Octavio que el agente aprende a reconocer.
enum class Reaccion { Quieto, Izquierda, Derecha, Alta, Baja };

// Lo que el agente sabe del mundo en un instante (sale de la Percepcion).
struct Percepto
{
    double instante = 0;
    Vector2D yo, octavio;
    double distancia = 0;
    bool lineaLibre = true;       // no hay obstaculos entre el enemigo y Octavio
    bool armaLista = false;
    Postura postura = Postura::Alta;
    double tambaleo = 0;
    bool amenaza = false;         // una bala rebotada viene hacia mi
    bool turnoOcupado = false;    // un companero ya esta disparando
};

// Lo que sale del Razonamiento.
struct Decision
{
    Accion accion = Accion::Esperar;
    Vector2D objetivo;
    double utilidad = 0;
    bool explorando = false;
};

// Interfaz entre el agente y el nivel: SENSORES para percibir y EFECTORES
// para actuar. Cada nivel la implementa, asi el mismo agente sirve en los dos.
class MundoAgente
{
public:
    virtual ~MundoAgente() = default;

    // Sensores
    virtual double tiempo() const = 0;
    virtual Vector2D posicionOctavio() const = 0;
    virtual Postura posturaOctavio() const { return Postura::Alta; }
    virtual double tambaleoOctavio() const { return 0; }
    virtual bool lineaLibre(Vector2D, Vector2D) const { return true; }
    virtual bool amenaza(const Enemigo &) const { return false; }
    virtual bool turnoOcupado(const Enemigo &) const { return false; }

    // Efectores
    virtual void disparar(Enemigo &yo, Vector2D destino, Altura altura, Accion accion) = 0;
    virtual void lanzarMachete(Enemigo &, Vector2D, Accion) {}
    virtual void golpear(Enemigo &) {}
};

#endif

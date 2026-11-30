#ifndef NIVEL_H
#define NIVEL_H

#include <list>
#include <random>
#include <string>
#include <vector>

#include "logica/Dificultad.h"
#include "logica/Enemigos.h"
#include "logica/Objetos.h"
#include "logica/Octavio.h"
#include "logica/agente/MundoAgente.h"

class Aprendizaje;

// Clase base abstracta de los niveles. Implementa MundoAgente (los agentes
// perciben y actuan a traves del nivel) y es DUENA de todas sus entidades:
// las crea con new y las borra con delete.
// Contenedores:
//   enemigos_    vector: son pocos y se recorren completos.
//   proyectiles_ list:   se crean y se borran todo el tiempo en cualquier
//                        posicion; borrar en medio de una lista es O(1).
//   escenario_   vector: obstaculos y Andres, viven todo el nivel.
//   eventos_     vector: cola que la interfaz vacia en cada cuadro.
class Nivel : public MundoAgente
{
public:
    // Fabrica: crea el nivel pedido. Lanza ErrorJuego si no existe.
    static Nivel *crear(int numero, const Dificultad &d, Aprendizaje *memoria, double duracion = 300);

    Nivel(int numero, const Dificultad &d, Aprendizaje *memoria);
    ~Nivel() override;
    Nivel(const Nivel &) = delete;
    Nivel &operator=(const Nivel &) = delete;

    void actualizar(double dt);   // metodo plantilla: llama a paso() y limpia
    virtual std::string textoHud() const = 0;
    virtual std::vector<const Entidad *> entidades() const;   // todo lo que se dibuja

    int numero() const { return numero_; }
    Estado estado() const { return estado_; }
    EntradaJugador &entrada() { return entrada_; }
    const Octavio &octavio() const { return *octavio_; }
    const std::vector<Enemigo *> &enemigos() const { return enemigos_; }
    const Aprendizaje &memoria() const { return *memoria_; }
    std::vector<EventoJuego> tomarEventos();

    // MundoAgente: sensores comunes
    double tiempo() const override { return tiempo_; }
    Vector2D posicionOctavio() const override { return octavio_->posicion(); }

protected:
    virtual void paso(double dt) = 0;   // lo propio de cada nivel
    void emitir(Evento tipo, const std::string &texto = "") { eventos_.push_back({tipo, texto}); }
    double azar(double a, double b) { return std::uniform_real_distribution<double>(a, b)(rng_); }

    int numero_;
    Dificultad dif_;
    Aprendizaje *memoria_;   // no se borra: la guarda la ventana para los reintentos
    Estado estado_ = Estado::Jugando;
    double tiempo_ = 0;
    EntradaJugador entrada_;
    Octavio *octavio_ = nullptr;
    std::vector<Enemigo *> enemigos_;
    std::list<Proyectil *> proyectiles_;
    std::vector<Entidad *> escenario_;
    std::vector<EventoJuego> eventos_;
    std::mt19937 rng_;
};

#endif

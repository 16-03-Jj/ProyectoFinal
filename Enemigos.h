#ifndef ENEMIGOS_H
#define ENEMIGOS_H

#include <string>
#include <vector>

#include "logica/Entidad.h"
#include "logica/agente/MundoAgente.h"

class AgenteInteligente;
class Aprendizaje;
struct Dificultad;

// Enemigo: el CUERPO del agente inteligente. El agente decide y el enemigo
// ofrece las acciones basicas. Cada enemigo crea y borra su propio agente
// (composicion); la memoria (Aprendizaje) la comparte todo el nivel.
class Enemigo : public Personaje
{
public:
    Enemigo(Tipo tipo, Vector2D posicion, int vida, double velocidad, double cadencia, MundoAgente *mundo);
    ~Enemigo() override;

    void conectarAgente(Aprendizaje *memoria, const Dificultad &dificultad);
    void actualizar(double dt) override;
    virtual std::vector<Accion> repertorio() const = 0;
    virtual std::string nombre() const = 0;
    const AgenteInteligente *agente() const { return agente_; }

    // Acciones basicas que usa el Actuador
    void moverA(Vector2D destino);
    void recargar() { recarga_ = cadencia_; }
    virtual bool armaLista() const { return recarga_ <= 0; }
    virtual bool ocupado() const { return moviendo_ && !armaLista(); }
    virtual void apuntar(Altura, Accion) {}
    virtual void agacharse() {}

protected:
    virtual void comportamiento(double) {}   // lo propio de cada subclase

    MundoAgente *mundo_;                     // no se borra: es el nivel
    AgenteInteligente *agente_ = nullptr;    // se borra en el destructor
    Vector2D destino_;
    bool moviendo_ = false;
    double relojMovimiento_ = 0, velocidad_, cadencia_, recarga_ = 1.5;
};

// Narco del nivel 1. Los tres roles solo cambian estadisticas y repertorio.
class Narco : public Enemigo
{
public:
    enum class Rol { Pistolero, Machetero, Jefe };
    Narco(Rol rol, Vector2D posicion, double cadencia, MundoAgente *mundo);
    std::vector<Accion> repertorio() const override;
    std::string nombre() const override;
    Rol rol() const { return rol_; }

private:
    Rol rol_;
};

// Tirador del nivel 2: Libre -> Apuntando -> dispara -> Libre.
// Puede agacharse si ve volver una bala, quedar aturdido o flanquear.
class Tirador : public Enemigo
{
public:
    enum class Estado { Libre, Apuntando, Agachado, Aturdido, Flanqueando };
    Tirador(Vector2D posicion, double cadencia, double tiempoApuntado, MundoAgente *mundo);
    std::vector<Accion> repertorio() const override;
    std::string nombre() const override { return "Tirador"; }

    bool armaLista() const override { return estado_ == Estado::Libre && recarga_ <= 0; }
    bool ocupado() const override { return estado_ != Estado::Libre; }
    void apuntar(Altura altura, Accion accion) override;
    void agacharse() override;
    void aturdir();
    void flanquear();
    Estado estado() const { return estado_; }
    bool vulnerable() const { return estado_ != Estado::Agachado && estado_ != Estado::Flanqueando; }

protected:
    void comportamiento(double dt) override;

private:
    Estado estado_ = Estado::Libre;
    double reloj_ = 0, tiempoApuntado_;
    Altura altura_ = Altura::Media;
    Accion accion_ = Accion::DispararMedio;
    bool volviendo_ = false;   // segunda parte del flanqueo
};

#endif

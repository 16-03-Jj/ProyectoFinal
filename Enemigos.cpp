#include "logica/Enemigos.h"

#include "logica/agente/AgenteInteligente.h"

// ================================ Enemigo ==================================
Enemigo::Enemigo(Tipo tipo, Vector2D posicion, int vida, double velocidad, double cadencia,
                 MundoAgente *mundo)
    : Personaje(tipo, posicion, 17, vida), mundo_(mundo), destino_(posicion),
      velocidad_(velocidad), cadencia_(cadencia)
{
}

Enemigo::~Enemigo()
{
    delete agente_;
}

void Enemigo::conectarAgente(Aprendizaje *memoria, const Dificultad &dificultad)
{
    delete agente_;
    agente_ = new AgenteInteligente(this, mundo_, memoria, dificultad);
}

void Enemigo::actualizar(double dt)
{
    Personaje::actualizar(dt);
    if (!vivo())
        return;
    recarga_ -= dt;
    if (agente_)
        agente_->ciclo(dt);   // percibir -> aprender -> razonar -> actuar
    comportamiento(dt);
    if (moviendo_) {
        const Vector2D falta = destino_ - pos_;
        relojMovimiento_ -= dt;
        if (falta.norma() < velocidad_ * dt || relojMovimiento_ <= 0)
            moviendo_ = false;
        else
            pos_ = pos_ + falta.unitario() * (velocidad_ * dt);
    }
}

void Enemigo::moverA(Vector2D destino)
{
    destino_ = destino;
    moviendo_ = true;
    relojMovimiento_ = 2.5;   // si algo lo bloquea, a los 2.5 s se rinde
}

// ================================= Narco ===================================
Narco::Narco(Rol rol, Vector2D posicion, double cadencia, MundoAgente *mundo)
    : Enemigo(Tipo::Narco, posicion, rol == Rol::Jefe ? 12 : 8, rol == Rol::Jefe ? 95 : 125,
              rol == Rol::Pistolero ? cadencia : cadencia * 1.25, mundo),
      rol_(rol)
{
}

std::vector<Accion> Narco::repertorio() const
{
    switch (rol_) {
    case Rol::Pistolero:
        return {Accion::Esperar, Accion::DispararDirecto, Accion::DispararAnticipado, Accion::Reposicionarse};
    case Rol::Machetero:
        return {Accion::Esperar, Accion::LanzarMachete, Accion::Golpear, Accion::Reposicionarse};
    case Rol::Jefe:
        break;
    }
    return {Accion::Esperar, Accion::DispararDirecto, Accion::DispararAnticipado,
            Accion::LanzarMachete, Accion::Golpear, Accion::Reposicionarse};
}

std::string Narco::nombre() const
{
    switch (rol_) {
    case Rol::Pistolero: return "Pistolero";
    case Rol::Machetero: return "Machetero";
    case Rol::Jefe: break;
    }
    return "Jefe";
}

// ================================ Tirador ==================================
Tirador::Tirador(Vector2D posicion, double cadencia, double tiempoApuntado, MundoAgente *mundo)
    : Enemigo(Tipo::Tirador, posicion, 3, 160, cadencia, mundo), tiempoApuntado_(tiempoApuntado)
{
    lado_ = -1;      // empieza a la derecha, mirando (y disparando) hacia la izquierda
    recarga_ = 2.5;  // un respiro al aparecer
}

std::vector<Accion> Tirador::repertorio() const
{
    return {Accion::Esperar, Accion::DispararAlto, Accion::DispararMedio, Accion::DispararBajo,
            Accion::Agacharse};
}

void Tirador::apuntar(Altura altura, Accion accion)
{
    if (estado_ != Estado::Libre)
        return;
    estado_ = Estado::Apuntando;
    altura_ = altura;
    accion_ = accion;
    reloj_ = tiempoApuntado_;
}

void Tirador::agacharse()
{
    if (estado_ == Estado::Flanqueando || estado_ == Estado::Aturdido)
        return;
    estado_ = Estado::Agachado;   // cancela el apuntado
    reloj_ = 1.3;
}

void Tirador::aturdir()
{
    if (estado_ == Estado::Flanqueando)
        return;
    estado_ = Estado::Aturdido;
    reloj_ = 2.5;
}

void Tirador::flanquear()
{
    estado_ = Estado::Flanqueando;
    volviendo_ = false;
    moverA(Vector2D(1020, pos_.y));   // sale por la derecha...
}

void Tirador::comportamiento(double dt)
{
    reloj_ -= dt;
    switch (estado_) {
    case Estado::Libre:
        break;
    case Estado::Apuntando:
        if (reloj_ <= 0) {
            mundo_->disparar(*this, pos_, altura_, accion_);
            recargar();
            estado_ = Estado::Libre;
        }
        break;
    case Estado::Agachado:
    case Estado::Aturdido:
        if (reloj_ <= 0)
            estado_ = Estado::Libre;
        break;
    case Estado::Flanqueando:
        if (moviendo_)
            break;
        if (!volviendo_) {   // ...y reaparece por la izquierda mirando a la derecha
            pos_.x = -60;
            lado_ = 1;
            volviendo_ = true;
            moverA(Vector2D(65, pos_.y));
        } else {
            estado_ = Estado::Libre;
            recarga_ = 1;
        }
        break;
    }
}

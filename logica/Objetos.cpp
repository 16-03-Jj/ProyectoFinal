#include "logica/Objetos.h"

#include "fisica/Movimientos.h"
#include "logica/agente/Aprendizaje.h"

// =============================== Proyectil =================================
Proyectil::Proyectil(Tipo tipo, ModeloFisico *modelo, Aprendizaje *memoria, Accion accion)
    : Entidad(tipo, modelo->posicion(), 4), modelo_(modelo), memoria_(memoria), accion_(accion)
{
}

Proyectil::~Proyectil()
{
    delete modelo_;
}

void Proyectil::actualizar(double dt)
{
    modelo_->actualizar(dt);   // llamada polimorfica
    pos_ = modelo_->posicion();
}

Vector2D Proyectil::velocidad() const
{
    return modelo_->velocidad();
}

void Proyectil::resultado(bool acerto)
{
    if (informado_ || !memoria_)
        return;
    informado_ = true;
    memoria_->registrarResultado(accion_, acerto);
}

// ================================= Bala ====================================
Bala::Bala(Vector2D inicio, Vector2D velocidad, Altura altura, Aprendizaje *memoria, Accion accion)
    : Proyectil(Tipo::Bala, new MovimientoRectilineo(inicio, velocidad), memoria, accion), altura_(altura)
{
}

void Bala::rebotar(Vector2D normal, double restitucion, double gravedad)
{
    // Primero se crea el modelo nuevo y despues se borra el viejo: si el
    // constructor lanzara una excepcion, la bala quedaria como estaba.
    ModeloFisico *nuevo = new Reflexion(pos_, modelo_->velocidad(), normal, restitucion, gravedad);
    delete modelo_;
    modelo_ = nuevo;
    rebotada_ = true;
}

// ================================ Machete ==================================
Machete::Machete(Vector2D origen, Vector2D destino, double tiempoVuelo, Aprendizaje *memoria, Accion accion)
    : Proyectil(Tipo::Machete, new MovimientoParabolico(origen, destino, tiempoVuelo, 900, 24), memoria, accion)
{
    parabola_ = static_cast<MovimientoParabolico *>(modelo_);
}

double Machete::altura() const { return parabola_->altura(); }
bool Machete::cayo() const { return parabola_->terminado(); }
Vector2D Machete::destino() const { return parabola_->destino(); }
double Machete::giro() const { return parabola_->tiempo() * 720; }   // dos vueltas por segundo

// =============================== Obstaculo =================================
Obstaculo::Obstaculo(const std::string &clase, Rect rect)
    : Entidad(Tipo::Obstaculo, Vector2D(rect.x + rect.w / 2, rect.y + rect.h / 2), 0),
      clase_(clase), rect_(rect)
{
}

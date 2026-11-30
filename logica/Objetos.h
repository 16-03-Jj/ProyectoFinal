#ifndef OBJETOS_H
#define OBJETOS_H

#include <string>

#include "logica/Entidad.h"
#include "logica/agente/MundoAgente.h"

class ModeloFisico;
class MovimientoParabolico;
class Aprendizaje;

// Proyectil: se mueve segun un ModeloFisico (polimorfismo) que el mismo crea
// y borra. Recuerda que accion del agente lo disparo para avisarle a la
// memoria si acerto o fallo.
class Proyectil : public Entidad
{
public:
    Proyectil(Tipo tipo, ModeloFisico *modelo, Aprendizaje *memoria, Accion accion);
    ~Proyectil() override;
    void actualizar(double dt) override;
    Vector2D velocidad() const;
    void resultado(bool acerto);   // se informa una sola vez

protected:
    ModeloFisico *modelo_;

private:
    Aprendizaje *memoria_;   // no se borra: es compartida
    Accion accion_;
    bool informado_ = false;
};

// Bala: va en linea recta hasta que choca con el tridente; ahi cambia su
// modelo por una Reflexion (se cambia la fisica en tiempo de ejecucion).
class Bala : public Proyectil
{
public:
    Bala(Vector2D inicio, Vector2D velocidad, Altura altura, Aprendizaje *memoria, Accion accion);
    void rebotar(Vector2D normal, double restitucion, double gravedad);
    bool rebotada() const { return rebotada_; }
    Altura altura() const { return altura_; }
    bool observada = false;   // nivel 2: la memoria ya anoto la postura de Octavio

private:
    Altura altura_;
    bool rebotada_ = false;
};

// Machete: vuela en parabola (pasa por encima de los obstaculos) y solo hace
// dano al caer.
class Machete : public Proyectil
{
public:
    Machete(Vector2D origen, Vector2D destino, double tiempoVuelo, Aprendizaje *memoria, Accion accion);
    double altura() const;
    bool cayo() const;
    Vector2D destino() const;
    double giro() const;   // [grados] para el sprite

private:
    MovimientoParabolico *parabola_ = nullptr;   // el mismo objeto que modelo_, con su tipo real
};

struct Rect
{
    double x, y, w, h;
    bool contiene(Vector2D p, double margen = 0) const
    {
        return p.x > x - margen && p.x < x + w + margen && p.y > y - margen && p.y < y + h + margen;
    }
};

// Obstaculo de la finca (barril, paca o cerca): bloquea el paso y las balas.
class Obstaculo : public Entidad
{
public:
    Obstaculo(const std::string &clase, Rect rect);
    void actualizar(double) override {}
    const std::string &clase() const { return clase_; }
    const Rect &rect() const { return rect_; }

private:
    std::string clase_;
    Rect rect_;
};

// Botella de aguardiente: dura 8 s en el piso.
class Aguardiente : public Entidad
{
public:
    explicit Aguardiente(Vector2D posicion) : Entidad(Tipo::Aguardiente, posicion, 14) {}
    void actualizar(double dt) override
    {
        restante_ -= dt;
        if (restante_ <= 0)
            desactivar();
    }
    double restante() const { return restante_; }

private:
    double restante_ = 8;
};

#endif

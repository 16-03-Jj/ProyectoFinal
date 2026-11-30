#ifndef ENTIDAD_H
#define ENTIDAD_H

#include "fisica/Vector2D.h"
#include "logica/Tipos.h"

// Raiz de la jerarquia de objetos del juego. Cada entidad tiene un id unico
// que la interfaz usa para saber que sprite le corresponde.
class Entidad
{
public:
    Entidad(Tipo tipo, Vector2D posicion, double radio);
    virtual ~Entidad() = default;
    Entidad(const Entidad &) = delete;              // siempre se manejan por puntero
    Entidad &operator=(const Entidad &) = delete;

    virtual void actualizar(double dt) = 0;

    int id() const { return id_; }
    Tipo tipo() const { return tipo_; }
    Vector2D posicion() const { return pos_; }
    void setPosicion(Vector2D p) { pos_ = p; }
    double radio() const { return radio_; }
    bool activa() const { return activa_; }
    void desactivar() { activa_ = false; }

protected:
    Vector2D pos_;
    double radio_;
    bool activa_ = true;

private:
    int id_;
    Tipo tipo_;
    static int contador_;
};

// Entidad con vida. Andres es un Personaje sin nada extra.
class Personaje : public Entidad
{
public:
    Personaje(Tipo tipo, Vector2D posicion, double radio, int vida);
    void actualizar(double dt) override;
    virtual bool danar(int cantidad);   // true si el dano se aplico

    int vida() const { return vida_; }
    int vidaMaxima() const { return vidaMax_; }
    bool vivo() const { return vida_ > 0; }
    double tiempoDesdeGolpe() const { return relojGolpe_; }
    int lado() const { return lado_; }          // +1 mira a la derecha, -1 a la izquierda
    void setLado(int lado) { lado_ = lado; }

protected:
    int vida_, vidaMax_;
    double relojGolpe_ = 99;     // para el parpadeo y el susto
    double invulnerable_ = 0;    // [s] despues de recibir un golpe
    int lado_ = 1;
};

#endif

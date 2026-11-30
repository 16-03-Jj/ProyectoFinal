#ifndef OCTAVIO_H
#define OCTAVIO_H

#include "logica/Entidad.h"

class OscilacionArmonica;
class OscilacionAmortiguada;

// Octavio Mesa, el protagonista. Sus dos rasgos:
//  AGIL: es mas rapido que los enemigos y tiene un dash corto e invulnerable.
//  PARRANDERO: el aguardiente lo vuelve fortachon (dano x2) pero lo hace
//  tambalear (oscilacion armonica); en el nivel 2 el guayabo lo hace tambalear
//  con una oscilacion amortiguada que crece con cada impacto.
class Octavio : public Personaje
{
public:
    Octavio(Vector2D posicion, int vida, bool vistaLateral, double guayabo);
    ~Octavio() override;

    void actualizar(double dt) override;
    bool danar(int cantidad) override;
    void mover(Vector2D direccion) { dir_ = direccion.unitario(); }

    // Agil
    bool dash();
    bool enDash() const { return relojDash_ > 0; }
    bool dashListo() const { return recargaDash_ <= 0; }
    bool atacar();
    bool atacando() const { return relojAtaque_ < 0.15; }
    int danioAtaque() const { return fortachon_ ? 2 : 1; }

    // Parrandero
    void tomarAguardiente();
    bool fortachon() const { return fortachon_ != nullptr; }
    double tiempoFortachon() const { return tiempoFortachon_; }
    void golpeGuayabo(double extra);
    double tambaleo() const;                                  // desplazamiento [px]
    double intensidadTambaleo() const;                        // 0..1
    double inclinacion() const { return tambaleo() * 0.018; } // [rad] del tridente

    // Tridente (nivel 2)
    void setPostura(Postura p);
    Postura postura() const { return postura_; }
    bool cambiandoPostura() const { return relojCambio_ > 0; }

private:
    bool lateral_;
    Vector2D dir_, dirDash_;
    double relojDash_ = 0, recargaDash_ = 0, recargaAtaque_ = 0, relojAtaque_ = 99;
    OscilacionArmonica *fortachon_ = nullptr;    // existe solo mientras dura el efecto
    double tiempoFortachon_ = 0, ultimoDesplazamiento_ = 0;
    OscilacionAmortiguada *guayabo_ = nullptr;   // solo en el nivel 2
    Postura postura_ = Postura::Alta;
    double relojCambio_ = 0;
};

#endif

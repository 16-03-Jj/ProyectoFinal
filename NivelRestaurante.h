#ifndef NIVELRESTAURANTE_H
#define NIVELRESTAURANTE_H

#include "logica/Nivel.h"

// NIVEL 2 - "Cubriendo a Andres" (el restaurante), vista de lado.
// Nivel CONTROLADO POR TIEMPO: hay que aguantar hasta que llegue la policia.
// Fase 1: un tirador. Fase 2: llega otro. Fase 3: uno flanquea por la izquierda.
class NivelRestaurante : public Nivel
{
public:
    static constexpr double SUELO = 500, X_ANDRES = 480;

    NivelRestaurante(const Dificultad &d, Aprendizaje *memoria, double duracion);
    std::string textoHud() const override;
    const Personaje &andres() const { return *andres_; }
    int fase() const { return fase_; }
    double xTorso() const { return octavio_->posicion().x + octavio_->tambaleo(); }
    double xTridente() const { return xTorso() + 24 * octavio_->lado(); }
    void bandaTridente(double &arriba, double &abajo) const;

    // MundoAgente
    Postura posturaOctavio() const override { return octavio_->postura(); }
    double tambaleoOctavio() const override { return octavio_->intensidadTambaleo(); }
    bool amenaza(const Enemigo &yo) const override;
    bool turnoOcupado(const Enemigo &yo) const override;
    void disparar(Enemigo &yo, Vector2D, Altura altura, Accion accion) override;

protected:
    void paso(double dt) override;

private:
    void resolverBala(Bala *b);
    void crearTirador(double x);

    Personaje *andres_;   // tambien esta en escenario_
    double duracion_;
    int fase_ = 1;
};

#endif

#ifndef NIVELFINCA_H
#define NIVELFINCA_H

#include "logica/Nivel.h"

// NIVEL 1 - "El cuento de Octavio" (la finca), vista desde arriba.
// Octavio contra tres narcos que comparten un agente que aprende hacia donde
// esquiva. Los obstaculos frenan las balas pero no los machetes.
class NivelFinca : public Nivel
{
public:
    NivelFinca(const Dificultad &d, Aprendizaje *memoria);
    ~NivelFinca() override { delete botella_; }
    std::string textoHud() const override;
    std::vector<const Entidad *> entidades() const override;

    // MundoAgente
    bool lineaLibre(Vector2D a, Vector2D b) const override;
    void disparar(Enemigo &yo, Vector2D destino, Altura, Accion accion) override;
    void lanzarMachete(Enemigo &yo, Vector2D destino, Accion accion) override;
    void golpear(Enemigo &yo) override;

protected:
    void paso(double dt) override;

private:
    bool choca(Vector2D p, double radio) const;
    Vector2D mover(Vector2D antes, Vector2D despues, double radio) const;
    void resolverProyectiles();
    void gestionarBotella(double dt);
    int narcosVivos() const;

    std::vector<Obstaculo *> obstaculos_;   // tambien estan en escenario_ (ahi se borran)
    Aguardiente *botella_ = nullptr;
    double relojBotella_ = 6;
};

#endif

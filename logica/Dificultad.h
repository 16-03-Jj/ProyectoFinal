#ifndef DIFICULTAD_H
#define DIFICULTAD_H

#include <string>

// La dificultad cambia la "inteligencia" del agente (que tan rapido aprende,
// cuanto explora, con cuanto retardo reacciona y que tan bien apunta) y la
// presion del juego (cadencia, velocidad de las balas, tambaleo).
struct Dificultad
{
    std::string nombre;
    double aprendizaje;      // alfa: cuanto pesa lo mas reciente en la memoria (0..1]
    double exploracion;      // epsilon: probabilidad de probar una accion al azar
    double retardo;          // [s] retardo de la percepcion del agente
    double errorPunteria;    // [rad]
    double cadencia;         // [s] entre disparos de un enemigo
    double velocidadBala;    // [px/s]
    double tiempoApuntado;   // [s] que un tirador apunta antes de disparar (nivel 2)
    double tambaleo;         // [px] amplitud inicial del guayabo (nivel 2)
    int tiradores;           // tiradores en la fase final (nivel 2)

    static Dificultad crear(int indice);   // 0 Facil, 1 Normal, 2 Dificil. Lanza ErrorJuego.
};

#endif

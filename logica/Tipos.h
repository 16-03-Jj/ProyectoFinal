#ifndef TIPOS_H
#define TIPOS_H

#include <stdexcept>
#include <string>

enum class Tipo { Octavio, Andres, Narco, Tirador, Bala, Machete, Obstaculo, Aguardiente };
enum class Estado { Jugando, Victoria, Derrota };
enum class Postura { Alta, Baja };                  // tridente de Octavio (nivel 2)
enum class Altura { Ninguna, Alta, Media, Baja };   // altura de un disparo (nivel 2)

// Lo que la logica le avisa a la interfaz (para sonidos y mensajes).
enum class Evento { Disparo, Machete, Golpe, Rebote, Trago, Dash, Policia, Mensaje };
struct EventoJuego
{
    Evento tipo;
    std::string texto;
};

// El teclado traducido a intenciones: la GUI lo llena y el nivel lo lee.
struct EntradaJugador
{
    bool arriba = false, abajo = false, izquierda = false, derecha = false;
    bool dash = false, ataque = false, alta = false, baja = false;   // de un solo uso
};

// Excepcion propia del juego.
class ErrorJuego : public std::runtime_error
{
public:
    explicit ErrorJuego(const std::string &mensaje) : std::runtime_error(mensaje) {}
};

#endif

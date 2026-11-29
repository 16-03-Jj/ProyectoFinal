#include "logica/Dificultad.h"

#include "logica/Tipos.h"

Dificultad Dificultad::crear(int indice)
{
    //        nombre     alfa  epsilon retardo error cadencia vel  apuntar tambaleo tiradores
    switch (indice) {
    case 0: return {"Facil",   0.07, 0.25,  0.45,  0.17, 1.60,  320, 0.90,  16,  2};
    case 1: return {"Normal",  0.18, 0.15,  0.25,  0.09, 1.15,  380, 0.60,  26,  2};
    case 2: return {"Dificil", 0.32, 0.07,  0.10,  0.04, 0.85,  460, 0.42,  34,  3};
    }
    throw ErrorJuego("No existe la dificultad " + std::to_string(indice));
}

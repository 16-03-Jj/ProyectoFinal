# Octavio al Rescate - Proyecto final Informatica II (2026-2)
# Abrir este archivo con Qt Creator (Qt 6). Necesita el modulo Qt Multimedia.
#
# Capas (las dependencias van en un solo sentido):  gui/ --> logica/ --> fisica/
# fisica/ y logica/ son C++ puro: ningun archivo incluye Qt.

QT      += core gui widgets multimedia
CONFIG  += c++17
TARGET   = OctavioAlRescate
TEMPLATE = app

# Permite escribir  #include "fisica/Vector2D.h"  desde cualquier archivo.
INCLUDEPATH += $$PWD

SOURCES += main.cpp

# ---- Capa 1: fisica/ (modelos fisicos) ----
HEADERS += \
    fisica/Vector2D.h \
    fisica/ModeloFisico.h \
    fisica/Movimientos.h \
    fisica/Oscilaciones.h
SOURCES += \
    fisica/Movimientos.cpp \
    fisica/Oscilaciones.cpp

# ---- Capa 2: logica/ (reglas del juego) ----
HEADERS += \
    logica/Tipos.h \
    logica/Dificultad.h \
    logica/Entidad.h \
    logica/Octavio.h \
    logica/Enemigos.h \
    logica/Objetos.h \
    logica/Nivel.h \
    logica/NivelFinca.h \
    logica/NivelRestaurante.h
SOURCES += \
    logica/Dificultad.cpp \
    logica/Entidad.cpp \
    logica/Octavio.cpp \
    logica/Enemigos.cpp \
    logica/Objetos.cpp \
    logica/Nivel.cpp \
    logica/NivelFinca.cpp \
    logica/NivelRestaurante.cpp

# ---- Capa 2b: logica/agente/ (percepcion -> aprendizaje -> razonamiento -> accion) ----
HEADERS += \
    logica/agente/MundoAgente.h \
    logica/agente/Percepcion.h \
    logica/agente/Aprendizaje.h \
    logica/agente/Razonamiento.h \
    logica/agente/Actuador.h \
    logica/agente/AgenteInteligente.h
SOURCES += \
    logica/agente/Percepcion.cpp \
    logica/agente/Aprendizaje.cpp \
    logica/agente/Razonamiento.cpp \
    logica/agente/Actuador.cpp \
    logica/agente/AgenteInteligente.cpp

# ---- Capa 3: gui/ (interfaz con Qt) ----
HEADERS += \
    gui/VentanaPrincipal.h \
    gui/VistaJuego.h
SOURCES += \
    gui/VentanaPrincipal.cpp \
    gui/VistaJuego.cpp

# ---- Sprites y sonidos (quedan dentro del ejecutable) ----
RESOURCES += recursos.qrc

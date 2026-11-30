#include "logica/NivelFinca.h"

#include <algorithm>

#include "logica/agente/Aprendizaje.h"

namespace {
const double ANCHO = 960, ALTO = 600;
}

NivelFinca::NivelFinca(const Dificultad &d, Aprendizaje *memoria) : Nivel(1, d, memoria)
{
    const Rect rects[] = {{250, 190, 62, 62}, {600, 165, 112, 62}, {390, 395, 150, 36},
                          {735, 360, 62, 62}, {120, 410, 95, 58}};
    const char *clases[] = {"barril", "paca", "cerca", "barril", "paca"};
    for (int i = 0; i < 5; ++i) {
        obstaculos_.push_back(new Obstaculo(clases[i], rects[i]));
        escenario_.push_back(obstaculos_.back());
    }
    octavio_ = new Octavio(Vector2D(480, 300), 10, false, 0);
    enemigos_.push_back(new Narco(Narco::Rol::Pistolero, Vector2D(110, 150), d.cadencia, this));
    enemigos_.push_back(new Narco(Narco::Rol::Machetero, Vector2D(850, 95), d.cadencia, this));
    enemigos_.push_back(new Narco(Narco::Rol::Jefe, Vector2D(860, 530), d.cadencia, this));
    for (Enemigo *e : enemigos_)
        e->conectarAgente(memoria_, d);
}

void NivelFinca::paso(double dt)
{
    // 1. Octavio
    octavio_->mover(Vector2D(entrada_.derecha - entrada_.izquierda, entrada_.abajo - entrada_.arriba));
    if (entrada_.dash && octavio_->dash())
        emitir(Evento::Dash);
    const bool ataca = entrada_.ataque && octavio_->atacar();
    entrada_.dash = entrada_.ataque = false;
    Vector2D antes = octavio_->posicion();
    octavio_->actualizar(dt);
    octavio_->setPosicion(mover(antes, octavio_->posicion(), octavio_->radio()));

    // 2. Machetazo de Octavio a los narcos que esten cerca
    for (Enemigo *e : enemigos_) {
        if (ataca && e->vivo() && (e->posicion() - octavio_->posicion()).norma() < 70
            && e->danar(octavio_->danioAtaque())) {
            emitir(Evento::Golpe);
            if (!e->vivo())
                emitir(Evento::Mensaje, e->nombre() + " fuera de combate!");
        }
    }

    // 3. Narcos: cada uno ejecuta su agente inteligente
    for (Enemigo *e : enemigos_) {
        antes = e->posicion();
        e->actualizar(dt);
        e->setPosicion(mover(antes, e->posicion(), e->radio()));
        e->setLado(octavio_->posicion().x < e->posicion().x ? -1 : 1);   // miran a Octavio
    }

    // 4. Proyectiles y aguardiente
    for (Proyectil *p : proyectiles_)
        p->actualizar(dt);
    resolverProyectiles();
    gestionarBotella(dt);

    if (!octavio_->vivo())
        estado_ = Estado::Derrota;
    else if (narcosVivos() == 0)
        estado_ = Estado::Victoria;
}

bool NivelFinca::choca(Vector2D p, double radio) const
{
    if (p.x < radio || p.y < radio || p.x > ANCHO - radio || p.y > ALTO - radio)
        return true;
    for (const Obstaculo *o : obstaculos_)
        if (o->rect().contiene(p, radio))
            return true;
    return false;
}

// Mueve por ejes separados: si choca en x se queda en x pero sigue en y
// (asi un personaje se "desliza" por el borde de un obstaculo).
Vector2D NivelFinca::mover(Vector2D antes, Vector2D despues, double radio) const
{
    Vector2D p(despues.x, antes.y);
    if (choca(p, radio))
        p.x = antes.x;
    p.y = despues.y;
    if (choca(p, radio))
        p.y = antes.y;
    return p;
}

void NivelFinca::resolverProyectiles()
{
    const Vector2D o = octavio_->posicion();
    for (Proyectil *p : proyectiles_) {
        if (Bala *b = dynamic_cast<Bala *>(p)) {
            if (choca(b->posicion(), 0)) {   // obstaculo o fuera de la finca
                b->desactivar();
                b->resultado(false);
            } else if ((b->posicion() - o).norma() < 20 && octavio_->danar(1)) {
                b->desactivar();
                b->resultado(true);
                emitir(Evento::Golpe);
            }
        } else if (Machete *m = dynamic_cast<Machete *>(p)) {
            if (!m->cayo())
                continue;   // en el aire no hace dano
            const bool acerto = (m->destino() - o).norma() < 40 && octavio_->danar(2);
            m->desactivar();
            m->resultado(acerto);
            if (acerto)
                emitir(Evento::Golpe);
        }
    }
}

void NivelFinca::gestionarBotella(double dt)
{
    relojBotella_ -= dt;
    if (!botella_ && relojBotella_ <= 0) {
        Vector2D p;
        do
            p = Vector2D(azar(60, ANCHO - 60), azar(60, ALTO - 60));
        while (choca(p, 20));
        botella_ = new Aguardiente(p);
        relojBotella_ = 13;
        emitir(Evento::Mensaje, "¡Apareció aguardiente!");
    }
    if (!botella_)
        return;
    botella_->actualizar(dt);
    if ((botella_->posicion() - octavio_->posicion()).norma() < 30) {
        octavio_->tomarAguardiente();
        emitir(Evento::Trago, "¡Fortachón! Daño x2 por 10 s");
        botella_->desactivar();
    }
    if (!botella_->activa()) {
        delete botella_;
        botella_ = nullptr;
    }
}

int NivelFinca::narcosVivos() const
{
    return std::count_if(enemigos_.begin(), enemigos_.end(), [](const Enemigo *e) { return e->vivo(); });
}

std::string NivelFinca::textoHud() const
{
    std::string t = "Vida " + std::to_string(octavio_->vida()) + "/10    Narcos "
                    + std::to_string(narcosVivos()) + "/3    Dash " + (octavio_->dashListo() ? "listo" : "...");
    if (octavio_->fortachon())
        t += "    FORTACHÓN " + std::to_string(int(octavio_->tiempoFortachon()) + 1) + " s";
    return t;
}

std::vector<const Entidad *> NivelFinca::entidades() const
{
    std::vector<const Entidad *> v = Nivel::entidades();
    if (botella_)
        v.push_back(botella_);
    return v;
}

// ------------------------------ MundoAgente --------------------------------
bool NivelFinca::lineaLibre(Vector2D a, Vector2D b) const
{
    // Se revisan 20 puntos del segmento: si alguno cae en un obstaculo, no hay linea de tiro.
    for (int i = 1; i < 20; ++i)
        for (const Obstaculo *o : obstaculos_)
            if (o->rect().contiene(a + (b - a) * (i / 20.0)))
                return false;
    return true;
}

void NivelFinca::disparar(Enemigo &yo, Vector2D destino, Altura, Accion accion)
{
    const Vector2D dir = (destino - yo.posicion()).unitario();
    proyectiles_.push_back(new Bala(yo.posicion() + dir * 22, dir * dif_.velocidadBala, Altura::Ninguna,
                                    memoria_, accion));
    emitir(Evento::Disparo);
}

void NivelFinca::lanzarMachete(Enemigo &yo, Vector2D destino, Accion accion)
{
    const double t = std::clamp((destino - yo.posicion()).norma() / 380, 0.6, 1.25);
    proyectiles_.push_back(new Machete(yo.posicion(), destino, t, memoria_, accion));
    emitir(Evento::Machete);
}

void NivelFinca::golpear(Enemigo &yo)
{
    const bool acerto = (yo.posicion() - octavio_->posicion()).norma() < 60 && octavio_->danar(1);
    memoria_->registrarResultado(Accion::Golpear, acerto);
    if (acerto)
        emitir(Evento::Golpe);
}

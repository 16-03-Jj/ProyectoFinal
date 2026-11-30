#include "gui/VentanaPrincipal.h"

#include <QComboBox>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

#include "gui/VistaJuego.h"
#include "logica/Nivel.h"
#include "logica/agente/Aprendizaje.h"

namespace {
const char *HISTORIA[] = {
    "Antioquia, 1994. Octavio Mesa, el cuentero que le ganó una apuesta al diablo, cuenta que "
    "llegó solo a una finca donde tres narcos preparaban la orden contra Andrés Escobar... "
    "y los enfrentó a todos.\n\n"
    "WASD: mover   Espacio: machetazo   Shift: dash   Tab: mente del agente   P: pausa",

    "Bueno... no fue tan así. Octavio se emborrachó en la cantina de Santa Rosa y no llegó a la "
    "finca. Ahora debe ir al restaurante y, con el tridente que le quitó al diablo, cubrir a "
    "Andrés de las balas hasta que llegue la policía.\n\n"
    "A/D: mover   W: tridente arriba (cabeza)   S: tridente abajo (piernas)",

    "La policía llegó a tiempo. Esta vez, en la fantasía de un cuentero paisa, el Caballero "
    "del fútbol volvió a casa.\n\nEn memoria de Andrés Escobar (1967-1994)."};
}

VentanaPrincipal::VentanaPrincipal(bool demo) : demo_(demo)
{
    memoria_[0] = new Aprendizaje({Reaccion::Quieto, Reaccion::Izquierda, Reaccion::Derecha});
    memoria_[1] = new Aprendizaje({Reaccion::Alta, Reaccion::Baja});

    // Menu: widgets de Qt sobre el sprite del fondo de la finca.
    menu_ = new QWidget;
    menu_->setObjectName("menu");
    menu_->setAttribute(Qt::WA_StyledBackground);
    menu_->setStyleSheet("#menu { border-image: url(:/sprites/fondo_finca.png); }"
                         "QLabel { color: white; font-size: 44px; font-weight: bold; }"
                         "QPushButton { font-size: 18px; padding: 8px 30px; color: white;"
                         "              background: #b71c1c; border-radius: 8px; }"
                         "QComboBox { font-size: 16px; padding: 4px; }");
    QPushButton *historia = new QPushButton("Modo historia");
    QPushButton *nivel1 = new QPushButton("Nivel 1: la finca");
    QPushButton *nivel2 = new QPushButton("Nivel 2: el restaurante");
    QPushButton *salir = new QPushButton("Salir");
    dificultad_ = new QComboBox;
    dificultad_->addItems({"Fácil", "Normal", "Difícil"});
    dificultad_->setCurrentIndex(1);

    QVBoxLayout *columna = new QVBoxLayout(menu_);
    columna->addStretch();
    columna->addWidget(new QLabel("Octavio al Rescate"), 0, Qt::AlignCenter);
    for (QWidget *w : std::initializer_list<QWidget *>{historia, nivel1, nivel2, dificultad_, salir})
        columna->addWidget(w, 0, Qt::AlignCenter);
    columna->addStretch();

    vista_ = new VistaJuego;
    pantallas_ = new QStackedWidget;
    pantallas_->addWidget(menu_);
    pantallas_->addWidget(vista_);
    setCentralWidget(pantallas_);
    setWindowTitle("Octavio al Rescate");
    resize(1000, 650);

    // Senales y slots: connect(emisor, &Clase::senal, receptor, &Clase::slot o lambda)
    connect(historia, &QPushButton::clicked, this, [this] { historia_ = true; jugar(1); });
    connect(nivel1, &QPushButton::clicked, this, [this] { historia_ = false; jugar(1); });
    connect(nivel2, &QPushButton::clicked, this, [this] { historia_ = false; jugar(2); });
    connect(salir, &QPushButton::clicked, this, &QWidget::close);
    connect(vista_, &VistaJuego::nivelTerminado, this, &VentanaPrincipal::alTerminar);
}

VentanaPrincipal::~VentanaPrincipal()
{
    vista_->detener();   // la vista deja de usar el nivel antes de borrarlo
    delete nivel_;
    delete memoria_[0];
    delete memoria_[1];
}

void VentanaPrincipal::jugar(int numero)
{
    numero_ = numero;
    if (historia_)
        QMessageBox::information(this, "Octavio al Rescate", HISTORIA[numero - 1]);
    try {
        Aprendizaje *memoria = (numero == 2) ? memoria_[1] : memoria_[0];
        nivel_ = Nivel::crear(numero, Dificultad::crear(dificultad_->currentIndex()), memoria, demo_ ? 45 : 300);
        pantallas_->setCurrentWidget(vista_);
        vista_->iniciar(nivel_);
    } catch (const std::exception &e) {   // ErrorJuego o un sprite que falta
        QMessageBox::warning(this, "No se pudo iniciar el nivel", e.what());
        vista_->detener();
        delete nivel_;
        nivel_ = nullptr;
        pantallas_->setCurrentWidget(menu_);
    }
}

void VentanaPrincipal::alTerminar(bool victoria)
{
    vista_->detener();
    delete nivel_;
    nivel_ = nullptr;
    if (historia_ && victoria) {
        if (numero_ == 1) {
            jugar(2);
            return;
        }
        QMessageBox::information(this, "Fin", HISTORIA[2]);
    } else if (QMessageBox::question(this, victoria ? "¡Victoria!" : "Derrota",
                                     victoria ? "¡Lo lograste! ¿Jugar otra vez?" : "Perdiste. ¿Reintentar?")
               == QMessageBox::Yes) {
        jugar(numero_);
        return;
    }
    pantallas_->setCurrentWidget(menu_);
}

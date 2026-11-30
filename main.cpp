#include <QApplication>

#include "gui/VentanaPrincipal.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    // Con el argumento --demo el nivel 2 dura 45 s (sirve para probar o grabar el final).
    VentanaPrincipal ventana(app.arguments().contains("--demo"));
    ventana.show();
    return app.exec();
}

#ifndef VECTOR2D_H
#define VECTOR2D_H

#include <cmath>

// Vector del plano. Ojo: y crece hacia ABAJO, igual que en la escena de Qt.
struct Vector2D
{
    double x, y;
    Vector2D(double px = 0, double py = 0) : x(px), y(py) {}

    Vector2D operator+(const Vector2D &o) const { return Vector2D(x + o.x, y + o.y); }
    Vector2D operator-(const Vector2D &o) const { return Vector2D(x - o.x, y - o.y); }
    Vector2D operator*(double k) const { return Vector2D(x * k, y * k); }
    double punto(const Vector2D &o) const { return x * o.x + y * o.y; }
    double norma() const { return std::sqrt(x * x + y * y); }
    Vector2D unitario() const { double n = norma(); return n > 0 ? Vector2D(x / n, y / n) : Vector2D(); }
    Vector2D perpendicular() const { return Vector2D(-y, x); }
    Vector2D rotado(double a) const
    {
        return Vector2D(x * std::cos(a) - y * std::sin(a), x * std::sin(a) + y * std::cos(a));
    }
};

#endif

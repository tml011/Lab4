#ifndef SHAPES_H
#define SHAPES_H

#include "cshape.h"

#include <QPolygonF>

// Доступные в редакторе типы фигур.
enum class ShapeType
{
    Rectangle,
    Square,
    Ellipse,
    Circle,
    Triangle,
    Segment
};

// Прямоугольник.
class CRectangle : public CShape
{
public:
    CRectangle(const QRect &rect, const QColor &color);

    QString typeName() const override { return QStringLiteral("Прямоугольник"); }
    void draw(QPainter &painter) const override;
};

// Квадрат является частным случаем прямоугольника.
class CSquare : public CRectangle
{
public:
    CSquare(const QPoint &topLeft, int side, const QColor &color);

    QString typeName() const override { return QStringLiteral("Квадрат"); }
};

// Эллипс.
class CEllipse : public CShape
{
public:
    CEllipse(const QRect &rect, const QColor &color);

    QString typeName() const override { return QStringLiteral("Эллипс"); }
    void draw(QPainter &painter) const override;
    bool hitTest(const QPoint &point) const override;
};

// Круг является частным случаем эллипса.
class CCircle : public CEllipse
{
public:
    CCircle(const QPoint &center, int radius, const QColor &color);

    QString typeName() const override { return QStringLiteral("Круг"); }
};

// Треугольник.
class CTriangle : public CShape
{
public:
    CTriangle(const QRect &rect, const QColor &color);

    QString typeName() const override { return QStringLiteral("Треугольник"); }
    void draw(QPainter &painter) const override;
    bool hitTest(const QPoint &point) const override;

private:
    QPolygonF polygon() const;
};

// Отрезок.
class CSegment : public CShape
{
public:
    CSegment(const QRect &rect, const QColor &color);

    QString typeName() const override { return QStringLiteral("Отрезок"); }
    void draw(QPainter &painter) const override;
    bool hitTest(const QPoint &point) const override;
};

#endif // SHAPES_H

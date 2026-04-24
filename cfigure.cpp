#include "figure.h"
#include <QtMath>

Figure::Figure(const QRectF& r, FigureType t)
    : rect(r), type(t)
{
}

void Figure::setSelected(bool s) { selected = s; }
bool Figure::isSelected() const { return selected; }

void Figure::setColor(const QColor& c) { color = c; }
QColor Figure::getColor() const { return color; }

QRectF Figure::getRect() const { return rect; }
FigureType Figure::getType() const { return type; }

QRectF Figure::normalizedRect(const QRectF& r)
{
    return QRectF(r.topLeft(), r.bottomRight()).normalized();
}

void Figure::clampToBounds(const QRectF& bounds)
{
    rect = normalizedRect(rect);

    if (rect.width() > bounds.width()) {
        rect.setWidth(bounds.width());
    }
    if (rect.height() > bounds.height()) {
        rect.setHeight(bounds.height());
    }

    if (rect.left() < bounds.left()) {
        rect.moveLeft(bounds.left());
    }
    if (rect.top() < bounds.top()) {
        rect.moveTop(bounds.top());
    }
    if (rect.right() > bounds.right()) {
        rect.moveRight(bounds.right());
    }
    if (rect.bottom() > bounds.bottom()) {
        rect.moveBottom(bounds.bottom());
    }
}

void Figure::moveBy(qreal dx, qreal dy, const QRectF& bounds)
{
    QRectF next = rect.translated(dx, dy);
    if (bounds.contains(next)) {
        rect = next;
        return;
    }

    qreal allowedDx = dx;
    qreal allowedDy = dy;

    if (next.left() < bounds.left()) {
        allowedDx += bounds.left() - next.left();
    }
    if (next.right() > bounds.right()) {
        allowedDx -= next.right() - bounds.right();
    }
    if (next.top() < bounds.top()) {
        allowedDy += bounds.top() - next.top();
    }
    if (next.bottom() > bounds.bottom()) {
        allowedDy -= next.bottom() - bounds.bottom();
    }

    rect.translate(allowedDx, allowedDy);
    clampToBounds(bounds);
}

void Figure::resizeBy(qreal dw, qreal dh, const QRectF& bounds)
{
    QRectF next = rect.adjusted(0, 0, dw, dh);

    if (type == TYPE_CIRCLE || type == TYPE_SQUARE) {
        qreal side = std::max(next.width(), next.height());
        side = std::max<qreal>(20, side);
        QPointF center = rect.center();
        next = QRectF(center.x() - side / 2.0, center.y() - side / 2.0, side, side);
    } else if (type == TYPE_TRIANGLE) {
        qreal side = std::max(next.width(), next.height());
        side = std::max<qreal>(20, side);
        QPointF center = rect.center();
        next = QRectF(center.x() - side / 2.0, center.y() - side / 2.0, side, side);
    } else {
        if (next.width() < 20) next.setWidth(20);
        if (next.height() < 20) next.setHeight(20);
    }

    if (bounds.contains(next)) {
        rect = next;
        return;
    }

    if (next.left() < bounds.left()) next.moveLeft(bounds.left());
    if (next.top() < bounds.top()) next.moveTop(bounds.top());
    if (next.right() > bounds.right()) next.moveRight(bounds.right());
    if (next.bottom() > bounds.bottom()) next.moveBottom(bounds.bottom());

    if (bounds.contains(next)) {
        rect = next;
    }
}

QPolygonF Figure::trianglePolygon(const QRectF& r)
{
    return QPolygonF{
        QPointF(r.center().x(), r.top()),
        QPointF(r.left(), r.bottom()),
        QPointF(r.right(), r.bottom())
    };
}

bool Figure::hitTest(const QPointF& pos) const
{
    switch (type) {
    case TYPE_RECTANGLE:
    case TYPE_SQUARE:
        return rect.contains(pos);
    case TYPE_CIRCLE:
    case TYPE_ELLIPSE: {
        const qreal a = rect.width() / 2.0;
        const qreal b = rect.height() / 2.0;
        if (a <= 0.0 || b <= 0.0) return false;
        const qreal dx = pos.x() - rect.center().x();
        const qreal dy = pos.y() - rect.center().y();
        return (dx * dx) / (a * a) + (dy * dy) / (b * b) <= 1.0;
    }
    case TYPE_TRIANGLE: {
        return trianglePolygon(rect).containsPoint(pos, Qt::OddEvenFill);
    }
    }
    return false;
}

void Figure::draw(QPainter& painter) const
{
    painter.setPen(selected ? QPen(Qt::red, 3) : QPen(color, 2));
    painter.setBrush(Qt::NoBrush);

    switch (type) {
    case TYPE_CIRCLE:
    case TYPE_ELLIPSE:
        painter.drawEllipse(rect);
        break;
    case TYPE_SQUARE:
    case TYPE_RECTANGLE:
        painter.drawRect(rect);
        break;
    case TYPE_TRIANGLE:
        painter.drawPolygon(trianglePolygon(rect));
        break;
    }
}

CircleFigure::CircleFigure(const QPointF& center, qreal size)
    : Figure(QRectF(center.x() - size / 2.0, center.y() - size / 2.0, size, size), TYPE_CIRCLE)
{
}

SquareFigure::SquareFigure(const QPointF& center, qreal size)
    : Figure(QRectF(center.x() - size / 2.0, center.y() - size / 2.0, size, size), TYPE_SQUARE)
{
}

RectangleFigure::RectangleFigure(const QPointF& center, qreal w, qreal h)
    : Figure(QRectF(center.x() - w / 2.0, center.y() - h / 2.0, w, h), TYPE_RECTANGLE)
{
}

EllipseFigure::EllipseFigure(const QPointF& center, qreal w, qreal h)
    : Figure(QRectF(center.x() - w / 2.0, center.y() - h / 2.0, w, h), TYPE_ELLIPSE)
{
}

TriangleFigure::TriangleFigure(const QPointF& center, qreal size)
    : Figure(QRectF(center.x() - size / 2.0, center.y() - size / 2.0, size, size), TYPE_TRIANGLE)
{
}
#include "shapes.h"

#include <QLineF>

CRectangle::CRectangle(const QRect &rect, const QColor &color)
    : CShape(rect, color)
{
}

void CRectangle::draw(QPainter &painter) const
{
    applyStyle(painter, true);
    painter.drawRect(m_rect.adjusted(1, 1, -1, -1));
}

CSquare::CSquare(const QPoint &topLeft, int side, const QColor &color)
    : CRectangle(QRect(topLeft, QSize(side, side)), color)
{
    m_keepAspect = true;
}

CEllipse::CEllipse(const QRect &rect, const QColor &color)
    : CShape(rect, color)
{
}

void CEllipse::draw(QPainter &painter) const
{
    applyStyle(painter, true);
    painter.drawEllipse(m_rect.adjusted(1, 1, -1, -1));
}

bool CEllipse::hitTest(const QPoint &point) const
{
    const QRectF ellipse = QRectF(m_rect).adjusted(1, 1, -1, -1);
    if (ellipse.width() <= 0 || ellipse.height() <= 0)
        return false;

    const double radiusX = ellipse.width() / 2.0;
    const double radiusY = ellipse.height() / 2.0;
    const double dx = (point.x() - ellipse.center().x()) / radiusX;
    const double dy = (point.y() - ellipse.center().y()) / radiusY;

    return dx * dx + dy * dy <= 1.0;
}

CCircle::CCircle(const QPoint &center, int radius, const QColor &color)
    : CEllipse(QRect(center.x() - radius, center.y() - radius,
                     radius * 2, radius * 2), color)
{
    m_keepAspect = true;
}

CTriangle::CTriangle(const QRect &rect, const QColor &color)
    : CShape(rect, color)
{
}

QPolygonF CTriangle::polygon() const
{
    QPolygonF result;
    result << QPointF(m_rect.center().x(), m_rect.top())
           << QPointF(m_rect.left(), m_rect.bottom())
           << QPointF(m_rect.right(), m_rect.bottom());
    return result;
}

void CTriangle::draw(QPainter &painter) const
{
    applyStyle(painter, true);
    painter.drawPolygon(polygon());
}

bool CTriangle::hitTest(const QPoint &point) const
{
    return polygon().containsPoint(QPointF(point), Qt::OddEvenFill);
}

CSegment::CSegment(const QRect &rect, const QColor &color)
    : CShape(rect, color)
{
}

void CSegment::draw(QPainter &painter) const
{
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setPen(QPen(m_color, 4, Qt::SolidLine, Qt::RoundCap));
    painter.setBrush(Qt::NoBrush);
    painter.drawLine(m_rect.topLeft(), m_rect.bottomRight());
}

bool CSegment::hitTest(const QPoint &point) const
{
    const QPointF a = m_rect.topLeft();
    const QPointF b = m_rect.bottomRight();
    const QPointF direction = b - a;
    const double lengthSquared = QPointF::dotProduct(direction, direction);

    if (lengthSquared <= 0.0)
        return false;

    const QPointF toPoint = QPointF(point) - a;
    double t = QPointF::dotProduct(toPoint, direction) / lengthSquared;
    t = qBound(0.0, t, 1.0);

    const QPointF projection = a + t * direction;
    return QLineF(QPointF(point), projection).length() <= 6.0;
}

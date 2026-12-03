#include "cshape.h"

#include <QtGlobal>

CShape::CShape(const QRect &rect, const QColor &color)
    : m_rect(rect.normalized())
    , m_color(color)
{
}

// Общая проверка попадания: по рамке фигуры.
// Фигуры сложной формы перекрывают этот метод и проверяют точнее.
bool CShape::hitTest(const QPoint &point) const
{
    return m_rect.contains(point);
}

// Приводит прямоугольник к рабочей области, не меняя его размера,
// если фигура помещается. Если фигура больше области, размер уменьшается.
QRect CShape::clampRect(const QRect &rect, const QRect &bounds) const
{
    if (bounds.width() <= 0 || bounds.height() <= 0)
        return rect;

    QRect result = rect.normalized();

    const int maxWidth = qMax(1, bounds.width());
    const int maxHeight = qMax(1, bounds.height());

    int width = result.width();
    int height = result.height();

    if (maxWidth < MinSize)
        width = maxWidth;
    else
        width = qBound(MinSize, width, maxWidth);

    if (maxHeight < MinSize)
        height = maxHeight;
    else
        height = qBound(MinSize, height, maxHeight);

    int x = qBound(bounds.left(), result.left(), bounds.right() - width + 1);
    int y = qBound(bounds.top(), result.top(), bounds.bottom() - height + 1);

    return QRect(x, y, width, height);
}

// Перемещение фигуры. Вся проверка выхода за границы выполняется здесь,
// поэтому наследникам не нужно дублировать эту логику.
ChangeResult CShape::moveBy(int dx, int dy, const QRect &bounds)
{
    ChangeResult result;

    const QRect target = m_rect.translated(dx, dy);
    const QRect clamped = clampRect(target, bounds);

    result.limited = (target.topLeft() != clamped.topLeft())
                     || (target.size() != clamped.size());

    if (clamped != m_rect) {
        m_rect = clamped;
        result.changed = true;
    }

    return result;
}

// Изменение размера с сохранением левой верхней точки.
// Для круга и квадрата пропорции сохраняются, а размер ограничивается
// свободным местом до правой и нижней границы рабочей области.
ChangeResult CShape::resizeBy(int dw, int dh, const QRect &bounds)
{
    ChangeResult result;

    const int maxWidth = qMin(qMax(1, bounds.right() - m_rect.left() + 1),
                              qMax(1, bounds.width()));
    const int maxHeight = qMin(qMax(1, bounds.bottom() - m_rect.top() + 1),
                               qMax(1, bounds.height()));

    int newWidth = m_rect.width();
    int newHeight = m_rect.height();

    if (m_keepAspect) {
        const int delta = (qAbs(dw) >= qAbs(dh)) ? dw : dh;
        const int maxSide = qMin(maxWidth, maxHeight);
        const int minSide = qMin(MinSize, maxSide);
        const int requestedSide = m_rect.width() + delta;

        const int side = qBound(minSide, requestedSide, qMax(minSide, maxSide));
        newWidth = side;
        newHeight = side;

        if (side != requestedSide)
            result.limited = true;
    } else {
        const int minWidth = qMin(MinSize, maxWidth);
        const int minHeight = qMin(MinSize, maxHeight);

        const int requestedWidth = m_rect.width() + dw;
        const int requestedHeight = m_rect.height() + dh;

        newWidth = qBound(minWidth, requestedWidth, qMax(minWidth, maxWidth));
        newHeight = qBound(minHeight, requestedHeight, qMax(minHeight, maxHeight));

        if (newWidth != requestedWidth || newHeight != requestedHeight)
            result.limited = true;
    }

    const QRect target(m_rect.topLeft(), QSize(newWidth, newHeight));

    if (target != m_rect) {
        m_rect = target;
        result.changed = true;
    }

    return result;
}

// Единое оформление контура и заливки для всех замкнутых фигур.
void CShape::applyStyle(QPainter &painter, bool filled) const
{
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setPen(QPen(m_color.darker(165), 2));
    painter.setBrush(filled ? QBrush(m_color) : QBrush(Qt::NoBrush));
}

// Простая рамка выделения.
void CShape::drawSelection(QPainter &painter) const
{
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing, false);
    painter.setPen(QPen(QColor("#2d6cdf"), 1, Qt::DashLine));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(m_rect.adjusted(-2, -2, 2, 2));
    painter.restore();
}

QString CShape::statusText() const
{
    return QString("%1: x=%2, y=%3, %4x%5")
        .arg(typeName())
        .arg(m_rect.x())
        .arg(m_rect.y())
        .arg(m_rect.width())
        .arg(m_rect.height());
}

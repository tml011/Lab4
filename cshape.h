#ifndef CSHAPE_H
#define CSHAPE_H

#include <QColor>
#include <QPainter>
#include <QPoint>
#include <QRect>
#include <QString>

// Результат изменения геометрии фигуры.
// changed  - фигура действительно изменила положение или размер;
// limited  - сработало ограничение рабочей области.
struct ChangeResult
{
    bool changed = false;
    bool limited = false;
};

// Базовый класс всех графических объектов редактора.
// В нём собрана общая для всех фигур функциональность: хранение
// прямоугольника-рамки, цвета и признака выделения, проверка попадания,
// перемещение, изменение размера и контроль выхода за рабочую область.
class CShape
{
public:
    CShape(const QRect &rect, const QColor &color);
    virtual ~CShape() = default;

    virtual QString typeName() const = 0;
    virtual void draw(QPainter &painter) const = 0;
    virtual bool hitTest(const QPoint &point) const;

    // Перемещение и изменение размера с проверкой границ.
    ChangeResult moveBy(int dx, int dy, const QRect &bounds);
    ChangeResult resizeBy(int dw, int dh, const QRect &bounds);

    QRect rect() const { return m_rect; }
    QColor color() const { return m_color; }
    virtual void setColor(const QColor &color) { m_color = color; }

    bool isSelected() const { return m_selected; }
    void setSelected(bool selected) { m_selected = selected; }

    void drawSelection(QPainter &painter) const;
    QString statusText() const;

protected:
    static constexpr int MinSize = 12;

    QRect m_rect;
    QColor m_color;
    bool m_selected = false;
    bool m_keepAspect = false; // круг и квадрат сохраняют пропорции

    void applyStyle(QPainter &painter, bool filled) const;
    QRect clampRect(const QRect &rect, const QRect &bounds) const;
};

#endif // CSHAPE_H

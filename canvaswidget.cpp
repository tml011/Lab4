#include "canvaswidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QColorDialog>

CanvasWidget::CanvasWidget(QWidget *parent)
    : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    setAutoFillBackground(true);
    setMinimumSize(600, 400);
}

void CanvasWidget::setCurrentType(FigureType type)
{
    currentType = type;
}

QRectF CanvasWidget::workArea() const
{
    return rect();
}

MyStorage& CanvasWidget::storageRef()
{
    return storage;
}

const MyStorage& CanvasWidget::storageRef() const
{
    return storage;
}

void CanvasWidget::selectColorForSelected()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "Выберите цвет фигур");
    if (!color.isValid()) return;

    for (int i = 0; i < storage.getCount(); ++i) {
        Figure* obj = storage.getObject(i);
        if (obj->isSelected()) {
            obj->setColor(color);
        }
    }
    update();
}

Figure* CanvasWidget::createFigure(FigureType type, const QPointF& pos)
{
    switch (type) {
    case TYPE_CIRCLE:    return new CircleFigure(pos);
    case TYPE_SQUARE:    return new SquareFigure(pos);
    case TYPE_RECTANGLE: return new RectangleFigure(pos);
    case TYPE_ELLIPSE:   return new EllipseFigure(pos);
    case TYPE_TRIANGLE:  return new TriangleFigure(pos);
    }
    return nullptr;
}

void CanvasWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    for (int i = 0; i < storage.getCount(); ++i) {
        storage.getObject(i)->draw(painter);
    }
}

void CanvasWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) return;

    const QPointF pos = event->position();
    Figure* hit = storage.hitTestFromTop(pos);

    if (hit) {
        if (!(event->modifiers() & Qt::ControlModifier)) {
            storage.clearSelection();
        }
        hit->setSelected(true);
        update();
        return;
    }

    if (!(event->modifiers() & Qt::ControlModifier)) {
        storage.clearSelection();
    }

    Figure* obj = createFigure(currentType, pos);
    if (!obj) return;

    if (workArea().contains(obj->getRect())) {
        obj->setSelected(true);
        storage.add(obj);
        update();
    } else {
        delete obj;
    }
}

void CanvasWidget::applyMoveToSelected(qreal dx, qreal dy)
{
    const QRectF bounds = workArea();
    for (int i = 0; i < storage.getCount(); ++i) {
        Figure* obj = storage.getObject(i);
        if (obj->isSelected()) {
            obj->moveBy(dx, dy, bounds);
        }
    }
}

void CanvasWidget::applyResizeToSelected(qreal dw, qreal dh)
{
    const QRectF bounds = workArea();
    for (int i = 0; i < storage.getCount(); ++i) {
        Figure* obj = storage.getObject(i);
        if (obj->isSelected()) {
            obj->resizeBy(dw, dh, bounds);
        }
    }
}

void CanvasWidget::keyPressEvent(QKeyEvent *event)
{
    const int step = 5;

    if (event->key() == Qt::Key_Delete) {
        storage.deleteSelected();
        update();
        return;
    }

    if (event->key() == Qt::Key_C) {
        selectColorForSelected();
        return;
    }

    const bool shift = event->modifiers() & Qt::ShiftModifier;

    if (shift) {
        if (event->key() == Qt::Key_Plus || event->key() == Qt::Key_Equal) {
            applyResizeToSelected(step, step);
            update();
            return;
        }
        if (event->key() == Qt::Key_Minus) {
            applyResizeToSelected(-step, -step);
            update();
            return;
        }
    }

    if (event->key() == Qt::Key_Left) {
        applyMoveToSelected(-step, 0);
        update();
        return;
    }
    if (event->key() == Qt::Key_Right) {
        applyMoveToSelected(step, 0);
        update();
        return;
    }
    if (event->key() == Qt::Key_Up) {
        applyMoveToSelected(0, -step);
        update();
        return;
    }
    if (event->key() == Qt::Key_Down) {
        applyMoveToSelected(0, step);
        update();
        return;
    }
}

void CanvasWidget::focusInEvent(QFocusEvent *event)
{
    QWidget::focusInEvent(event);
}
#include "canvaswidget.h"

#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QResizeEvent>
#include <QtGlobal>

CanvasWidget::CanvasWidget(QWidget *parent)
    : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    setMinimumSize(760, 480);
    setCursor(Qt::ArrowCursor);
}

void CanvasWidget::setStorage(CShapeStorage *storage)
{
    m_storage = storage;
    notifyState();
    update();
}

void CanvasWidget::setDefaultColor(const QColor &color)
{
    if (color.isValid())
        m_defaultColor = color;
}

QRect CanvasWidget::workspaceRect() const
{
    return rect().adjusted(1, 1, -2, -2);
}

void CanvasWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.fillRect(rect(), Qt::white);

    if (m_storage) {
        for (int i = 0; i < m_storage->count(); ++i) {
            CShape *shape = m_storage->at(i);
            if (shape)
                shape->draw(painter);
        }

        for (int i = 0; i < m_storage->count(); ++i) {
            CShape *shape = m_storage->at(i);
            if (shape && shape->isSelected())
                shape->drawSelection(painter);
        }
    }

    if (m_rubberSelecting) {
        painter.setPen(QPen(QColor("#2d6cdf"), 1, Qt::DashLine));
        painter.setBrush(QColor(45, 108, 223, 35));
        painter.drawRect(m_rubberRect.normalized());
    }

    painter.setPen(QPen(QColor("#b8c2cc"), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(rect().adjusted(0, 0, -1, -1));
}

CShape *CanvasWidget::shapeAt(const QPoint &point) const
{
    if (!m_storage)
        return nullptr;

    for (int i = m_storage->count() - 1; i >= 0; --i) {
        CShape *shape = m_storage->at(i);
        if (shape && shape->hitTest(point))
            return shape;
    }

    return nullptr;
}

void CanvasWidget::mousePressEvent(QMouseEvent *event)
{
    setFocus();

    if (!m_storage || event->button() != Qt::LeftButton) {
        QWidget::mousePressEvent(event);
        return;
    }

    const QPoint position = event->position().toPoint();
    CShape *hit = shapeAt(position);

    if (hit) {
        if (event->modifiers() & Qt::ControlModifier) {
            // Ctrl+ЛКМ добавляет или убирает фигуру из выделения.
            hit->setSelected(!hit->isSelected());
            notifyState();
            update();

            emit statusMessage(hit->isSelected()
                                   ? QString("Фигура добавлена к выделению. Выбрано: %1.")
                                         .arg(m_storage->selectedCount())
                                   : QString("Фигура исключена из выделения. Выбрано: %1.")
                                         .arg(m_storage->selectedCount()));
            return;
        }

        if (!hit->isSelected()) {
            m_storage->clearSelection();
            hit->setSelected(true);
            notifyState();
            update();

            emit statusMessage(QString("Выбрана фигура: %1.").arg(hit->typeName()));
        }

        m_dragging = true;
        m_lastMousePos = position;
        setCursor(Qt::ClosedHandCursor);
        return;
    }

    // Клик по пустому месту начинает рамку выделения.
    if (!(event->modifiers() & Qt::ControlModifier))
        m_storage->clearSelection();

    m_rubberSelecting = true;
    m_rubberStart = position;
    m_rubberRect = QRect(position, QSize());
    setCursor(Qt::CrossCursor);
    notifyState();
    update();
}

void CanvasWidget::mouseMoveEvent(QMouseEvent *event)
{
    const QPoint position = event->position().toPoint();

    if (m_dragging) {
        const QPoint delta = position - m_lastMousePos;
        if (!delta.isNull()) {
            moveSelectedBy(delta.x(), delta.y());
            m_lastMousePos = position;
        }
        return;
    }

    if (m_rubberSelecting && m_storage) {
        m_rubberRect = QRect(m_rubberStart, position).normalized();

        if (!(event->modifiers() & Qt::ControlModifier))
            m_storage->clearSelection();

        for (int i = 0; i < m_storage->count(); ++i) {
            CShape *shape = m_storage->at(i);
            if (shape && m_rubberRect.intersects(shape->rect()))
                shape->setSelected(true);
        }

        notifyState();
        update();
        return;
    }

    setCursor(shapeAt(position) ? Qt::SizeAllCursor : Qt::ArrowCursor);
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) {
        QWidget::mouseReleaseEvent(event);
        return;
    }

    if (m_dragging) {
        m_dragging = false;
        setCursor(shapeAt(event->position().toPoint()) ? Qt::SizeAllCursor
                                                       : Qt::ArrowCursor);
    }

    if (m_rubberSelecting) {
        m_rubberSelecting = false;
        m_rubberRect = QRect();
        setCursor(Qt::ArrowCursor);
        notifyState();
        update();

        if (m_storage && m_storage->selectedCount() > 0) {
            emit statusMessage(QString("Выделено рамкой: %1.")
                                   .arg(m_storage->selectedCount()));
        } else {
            emit statusMessage(QStringLiteral("Выделение снято."));
        }
    }
}

void CanvasWidget::keyPressEvent(QKeyEvent *event)
{
    const bool control = event->modifiers() & Qt::ControlModifier;
    const bool shift = event->modifiers() & Qt::ShiftModifier;

    switch (event->key()) {
    case Qt::Key_Left:
    case Qt::Key_Right:
    case Qt::Key_Up:
    case Qt::Key_Down: {
        const int moveStep = shift ? 10 : 1;
        const int resizeStep = shift ? 15 : 5;

        int dx = 0;
        int dy = 0;

        if (event->key() == Qt::Key_Left)
            dx = -1;
        else if (event->key() == Qt::Key_Right)
            dx = 1;
        else if (event->key() == Qt::Key_Up)
            dy = -1;
        else if (event->key() == Qt::Key_Down)
            dy = 1;

        if (control)
            resizeSelectedBy(dx * resizeStep, dy * resizeStep);
        else
            moveSelectedBy(dx * moveStep, dy * moveStep);

        event->accept();
        return;
    }
    case Qt::Key_Delete:
        deleteSelected();
        event->accept();
        return;
    case Qt::Key_A:
        if (control) {
            selectAll();
            event->accept();
            return;
        }
        break;
    case Qt::Key_Escape:
        clearSelection();
        event->accept();
        return;
    default:
        break;
    }

    QWidget::keyPressEvent(event);
}

void CanvasWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    // При уменьшении окна все фигуры остаются внутри рабочей области.
    if (m_storage) {
        const QRect bounds = workspaceRect();
        for (int i = 0; i < m_storage->count(); ++i) {
            CShape *shape = m_storage->at(i);
            if (shape)
                shape->moveBy(0, 0, bounds);
        }
    }

    update();
}

void CanvasWidget::createShape(ShapeType type)
{
    if (!m_storage)
        return;

    QSize size;
    switch (type) {
    case ShapeType::Rectangle:
        size = QSize(150, 100);
        break;
    case ShapeType::Square:
        size = QSize(100, 100);
        break;
    case ShapeType::Ellipse:
        size = QSize(160, 100);
        break;
    case ShapeType::Circle:
        size = QSize(110, 110);
        break;
    case ShapeType::Triangle:
        size = QSize(110, 105);
        break;
    case ShapeType::Segment:
        size = QSize(150, 70);
        break;
    }

    const int offset = (m_spawnCounter % 7) * 22;
    const QRect desiredRect(width() / 2 - size.width() / 2 + offset,
                            height() / 2 - size.height() / 2 + offset,
                            size.width(), size.height());

    CShape *shape = nullptr;

    switch (type) {
    case ShapeType::Rectangle:
        shape = new CRectangle(desiredRect, m_defaultColor);
        break;
    case ShapeType::Square:
        shape = new CSquare(desiredRect.topLeft(),
                            qMin(desiredRect.width(), desiredRect.height()),
                            m_defaultColor);
        break;
    case ShapeType::Ellipse:
        shape = new CEllipse(desiredRect, m_defaultColor);
        break;
    case ShapeType::Circle:
        shape = new CCircle(desiredRect.center(),
                            qMin(desiredRect.width(), desiredRect.height()) / 2,
                            m_defaultColor);
        break;
    case ShapeType::Triangle:
        shape = new CTriangle(desiredRect, m_defaultColor);
        break;
    case ShapeType::Segment:
        shape = new CSegment(desiredRect, m_defaultColor);
        break;
    }

    if (!shape)
        return;

    // Нулевое перемещение зажимает фигуру внутри рабочей области.
    shape->moveBy(0, 0, workspaceRect());

    m_storage->add(shape);
    m_storage->clearSelection();
    shape->setSelected(true);
    ++m_spawnCounter;

    setFocus();
    notifyState();
    update();

    emit statusMessage(QString("Создана фигура: %1. Стрелки — перемещение, "
                               "Ctrl+стрелки — размер.")
                           .arg(shape->typeName()));
}

void CanvasWidget::clearScene()
{
    if (!m_storage)
        return;

    m_storage->clear();
    notifyState();
    update();
    emit statusMessage(QStringLiteral("Рабочая область очищена."));
}

void CanvasWidget::loadDemoScene()
{
    if (!m_storage)
        return;

    m_storage->clear();

    m_storage->add(new CRectangle(QRect(70, 70, 160, 105), QColor("#5dade2")));
    CCircle *circle = new CCircle(QPoint(305, 125), 55, QColor("#58d68d"));
    m_storage->add(circle);
    m_storage->add(new CTriangle(QRect(430, 60, 120, 115), QColor("#f5b041")));
    m_storage->add(new CEllipse(QRect(600, 70, 170, 100), QColor("#af7ac5")));
    m_storage->add(new CSquare(QPoint(105, 255), 115, QColor("#48c9b0")));
    m_storage->add(new CSegment(QRect(300, 265, 170, 90), QColor("#e74c3c")));
    m_storage->add(new CRectangle(QRect(540, 245, 155, 105), QColor("#f1948a")));

    m_storage->clearSelection();
    circle->setSelected(true);

    notifyState();
    update();

    emit statusMessage(QStringLiteral("Демонстрационная сцена: 7 фигур. "
                                      "Выделен круг."));
}

int CanvasWidget::selectedCount() const
{
    return m_storage ? m_storage->selectedCount() : 0;
}

void CanvasWidget::selectAll()
{
    if (!m_storage)
        return;

    m_storage->selectAll();
    notifyState();
    update();
    emit statusMessage(QStringLiteral("Выделены все фигуры."));
}

void CanvasWidget::clearSelection()
{
    if (!m_storage)
        return;

    m_storage->clearSelection();
    notifyState();
    update();
    emit statusMessage(QStringLiteral("Выделение снято."));
}

void CanvasWidget::deleteSelected()
{
    if (!m_storage)
        return;

    const int removed = m_storage->removeSelected();

    if (removed > 0) {
        emit statusMessage(QString("Удалено фигур: %1.").arg(removed));
    } else {
        emit statusMessage(QStringLiteral("Нет выделенных фигур для удаления."));
    }

    notifyState();
    update();
}

void CanvasWidget::setSelectedColor(const QColor &color)
{
    if (!m_storage || !color.isValid())
        return;

    if (m_storage->selectedCount() == 0) {
        emit statusMessage(QStringLiteral("Сначала выделите фигуру, затем выберите цвет."));
        return;
    }

    for (int i = 0; i < m_storage->count(); ++i) {
        CShape *shape = m_storage->at(i);
        if (shape && shape->isSelected())
            shape->setColor(color);
    }

    update();
    emit statusMessage(QString("Цвет выделенных фигур изменён: %1.")
                           .arg(color.name()));
}

void CanvasWidget::moveSelectedBy(int dx, int dy)
{
    if (!m_storage || m_storage->selectedCount() == 0) {
        emit statusMessage(QStringLiteral("Сначала выделите фигуру."));
        return;
    }

    const QRect bounds = workspaceRect();
    const QRect group = m_storage->selectedBounds();

    int minDx = bounds.left() - group.left();
    int maxDx = bounds.right() - group.right();
    int minDy = bounds.top() - group.top();
    int maxDy = bounds.bottom() - group.bottom();

    if (minDx > maxDx)
        minDx = maxDx = 0;
    if (minDy > maxDy)
        minDy = maxDy = 0;

    const int realDx = qBound(minDx, dx, maxDx);
    const int realDy = qBound(minDy, dy, maxDy);
    const bool limited = (realDx != dx || realDy != dy);

    for (int i = 0; i < m_storage->count(); ++i) {
        CShape *shape = m_storage->at(i);
        if (shape && shape->isSelected())
            shape->moveBy(realDx, realDy, bounds);
    }

    update();

    if (limited) {
        emit statusMessage(QStringLiteral("Достигнута граница рабочей области: "
                                          "фигура не может выйти за неё."));
    } else {
        CShape *first = nullptr;
        for (int i = 0; i < m_storage->count() && !first; ++i) {
            CShape *shape = m_storage->at(i);
            if (shape && shape->isSelected())
                first = shape;
        }

        QString message = QString("Перемещение: %1 px по X, %2 px по Y.")
                              .arg(realDx)
                              .arg(realDy);
        if (first)
            message += " " + first->statusText();

        emit statusMessage(message);
    }
}

void CanvasWidget::resizeSelectedBy(int dw, int dh)
{
    if (!m_storage || m_storage->selectedCount() == 0) {
        emit statusMessage(QStringLiteral("Сначала выделите фигуру."));
        return;
    }

    const QRect bounds = workspaceRect();
    bool limited = false;

    for (int i = 0; i < m_storage->count(); ++i) {
        CShape *shape = m_storage->at(i);
        if (shape && shape->isSelected()) {
            const ChangeResult result = shape->resizeBy(dw, dh, bounds);
            limited = limited || result.limited;
        }
    }

    update();

    if (limited) {
        emit statusMessage(QStringLiteral("Достигнут предел размера: фигура "
                                          "остаётся внутри рабочей области."));
    } else {
        CShape *first = nullptr;
        for (int i = 0; i < m_storage->count() && !first; ++i) {
            CShape *shape = m_storage->at(i);
            if (shape && shape->isSelected())
                first = shape;
        }

        QString message = QStringLiteral("Размер изменён.");
        if (first)
            message += " " + first->statusText();

        emit statusMessage(message);
    }
}

void CanvasWidget::notifyState()
{
    if (!m_storage)
        return;

    emit selectionChanged(m_storage->selectedCount(), m_storage->count());
    emit shapeCountChanged(m_storage->count());
}

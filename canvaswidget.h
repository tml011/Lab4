#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include "shapes.h"
#include "shapestorage.h"

#include <QColor>
#include <QWidget>

// Рабочая область редактора: отображение фигур и обработка
// пользовательских действий мышью и клавиатурой.
class CanvasWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CanvasWidget(QWidget *parent = nullptr);

    void setStorage(CShapeStorage *storage);
    void setDefaultColor(const QColor &color);

    void createShape(ShapeType type);
    void clearScene();
    void loadDemoScene();

    int selectedCount() const;
    void selectAll();
    void clearSelection();
    void deleteSelected();
    void setSelectedColor(const QColor &color);

signals:
    void selectionChanged(int selected, int total);
    void shapeCountChanged(int total);
    void statusMessage(const QString &message);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    CShapeStorage *m_storage = nullptr;
    QColor m_defaultColor = QColor("#5dade2");

    bool m_dragging = false;
    QPoint m_lastMousePos;

    bool m_rubberSelecting = false;
    QPoint m_rubberStart;
    QRect m_rubberRect;

    int m_spawnCounter = 0;

    QRect workspaceRect() const;
    CShape *shapeAt(const QPoint &point) const;

    void moveSelectedBy(int dx, int dy);
    void resizeSelectedBy(int dw, int dh);
    void notifyState();
};

#endif // CANVASWIDGET_H

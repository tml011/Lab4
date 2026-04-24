#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QWidget>
#include "mystorage.h"

class CanvasWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CanvasWidget(QWidget *parent = nullptr);

    void setCurrentType(FigureType type);
    QRectF workArea() const;

    MyStorage& storageRef();
    const MyStorage& storageRef() const;

    void selectColorForSelected();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void focusInEvent(QFocusEvent *event) override;

private:
    MyStorage storage;
    FigureType currentType = TYPE_CIRCLE;

    Figure* createFigure(FigureType type, const QPointF& pos);
    void applyMoveToSelected(qreal dx, qreal dy);
    void applyResizeToSelected(qreal dw, qreal dh);
};

#endif
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "mystorage.h"
#include "cfigure.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    // Слот для выбора цвета через стандартный диалог QColorDialog
    void selectColor();

private:
    Ui::MainWindow *ui;
    MyStorage storage; // Твой контейнер из Л.Р.3
    FigureType currentType = TYPE_CIRCLE; // Текущий тип выбранной фигуры

protected:
    // Переопределенные методы для отрисовки и взаимодействия
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
};

#endif // MAINWINDOW_H
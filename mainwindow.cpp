#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QToolBar>
#include <QAction>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QPainter>
#include <QColorDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    QToolBar *shapeToolbar = addToolBar("Фигуры");

    auto *actCircle = shapeToolbar->addAction("Круг");
    connect(actCircle, &QAction::triggered, this, [this]() { currentType = TYPE_CIRCLE; });

    auto *actSquare = shapeToolbar->addAction("Квадрат");
    connect(actSquare, &QAction::triggered, this, [this]() { currentType = TYPE_SQUARE; });

    auto *actRect = shapeToolbar->addAction("Прямоугольник");
    connect(actRect, &QAction::triggered, this, [this]() { currentType = TYPE_RECTANGLE; });

    auto *actEllipse = shapeToolbar->addAction("Эллипс");
    connect(actEllipse, &QAction::triggered, this, [this]() { currentType = TYPE_ELLIPSE; });

    auto *actTriangle = shapeToolbar->addAction("Треугольник");
    connect(actTriangle, &QAction::triggered, this, [this]() { currentType = TYPE_TRIANGLE; });

    shapeToolbar->addSeparator();
    auto *actColor = shapeToolbar->addAction("Цвет");
    connect(actColor, &QAction::triggered, this, &MainWindow::selectColor);
}

MainWindow::~MainWindow() { delete ui; }

// Реализация слота для выбора цвета
void MainWindow::selectColor() {
    QColor color = QColorDialog::getColor(Qt::black, this, "Выберите цвет фигур");
    if (color.isValid()) {
        for (int i = 0; i < storage.getCount(); ++i) {
            if (storage.getObject(i)->isSelected()) {
                storage.getObject(i)->setColor(color);
            }
        }
        update();
    }
}

void MainWindow::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Это "магическая" строка, которая говорит Painter-у:
    // "Рисуй только там, где нет панелей"
    painter.setClipRect(ui->centralwidget->geometry());

    for(int i = 0; i < storage.getCount(); i++){
        storage.getObject(i)->draw(painter);
    }
}

void MainWindow::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        bool hitFound = false;

        // ВАЖНО: используем CFigure*, а не CCircle*
        for (int i = storage.getCount() - 1; i >= 0; --i) {
            CFigure* obj = storage.getObject(i);
            if (obj->isHit(event->pos())) {
                hitFound = true;
                if (!(event->modifiers() & Qt::ControlModifier)) {
                    for (int j = 0; j < storage.getCount(); ++j)
                        storage.getObject(j)->setSelected(false);
                }
                obj->setSelected(true);
                break; // Нашли верхнюю фигуру — выходим
            }
        }

        if (!hitFound) {
            if (!(event->modifiers() & Qt::ControlModifier)) {
                for (int i = 0; i < storage.getCount(); ++i)
                    storage.getObject(i)->setSelected(false);
            }

            CFigure* newFigure = nullptr;
            switch (currentType) {
            case TYPE_CIRCLE:    newFigure = new CCircle(event->pos().x(), event->pos().y()); break;
            case TYPE_SQUARE:    newFigure = new CSquare(event->pos().x(), event->pos().y()); break;
            case TYPE_RECTANGLE: newFigure = new CRectangle(event->pos().x(), event->pos().y()); break;
            case TYPE_ELLIPSE:   newFigure = new CEllipse(event->pos().x(), event->pos().y()); break;
            case TYPE_TRIANGLE:  newFigure = new CTriangle(event->pos().x(), event->pos().y()); break;
            }

            if (newFigure) {
                // Проверяем, влезет ли фигура в разрешенную зону (с учетом toolbarHeight из cfigure.h)
                if (newFigure->isValidPosition(event->pos().x(), event->pos().y(), 60, 60, width(), height())) {
                    newFigure->setSelected(true);
                    storage.add(newFigure);
                } else {
                    delete newFigure; // Удаляем, если кликнули слишком высоко
                }
            }
        }
        update();
    }
} // Скорректированная закрывающая скобка здесь!

void MainWindow::keyPressEvent(QKeyEvent *event) {
    int dx = 0, dy = 0;
    int dw = 0, dh = 0;
    const int step = 5;

    // Смещение
    if (event->key() == Qt::Key_Left)  dx = -step;
    else if (event->key() == Qt::Key_Right) dx = step;
    else if (event->key() == Qt::Key_Up)    dy = -step;
    else if (event->key() == Qt::Key_Down)  dy = step;


    // Изменение размера (клавиши + и -)
    else if (event->key() == Qt::Key_Plus || event->key() == Qt::Key_Equal) {
        dw = step; dh = step;
    }
    else if (event->key() == Qt::Key_Minus) {
        dw = -step; dh = -step;
    }



    // Применяем изменения ко всем выбранным объектам
    for (int i = 0; i < storage.getCount(); ++i) {
        CFigure* obj = storage.getObject(i);
        if (obj->isSelected()) {
            if (dx != 0 || dy != 0)
                obj->move(dx, dy, width(), height());
            if (dw != 0 || dh != 0)
                obj->resize(dw, dh, width(), height());
        }
    }

    if (event->key() == Qt::Key_Delete) {
        storage.deleteSelected();
    }
    update();
}
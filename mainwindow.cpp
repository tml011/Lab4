#include "mainwindow.h"

#include "canvaswidget.h"

#include <QAction>
#include <QApplication>
#include <QColorDialog>
#include <QCoreApplication>
#include <QKeySequence>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QSizePolicy>
#include <QStatusBar>
#include <QToolBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("Визуальный редактор — лабораторная работа №4"));
    setMinimumSize(900, 600);
    resize(1160, 760);

    menuBar()->setNativeMenuBar(false);

    m_canvas = new CanvasWidget(this);
    setCentralWidget(m_canvas);
    m_canvas->setStorage(&m_storage);
    m_canvas->setDefaultColor(m_currentColor);

    createMenus();
    createToolBar();
    createStatusBar();

    connect(m_canvas, &CanvasWidget::selectionChanged,
            this, &MainWindow::onSelectionChanged);
    connect(m_canvas, &CanvasWidget::shapeCountChanged,
            this, &MainWindow::onShapeCountChanged);
    connect(m_canvas, &CanvasWidget::statusMessage,
            this, &MainWindow::onStatusMessage);

    m_canvas->setFocus();
    onStatusMessage(QStringLiteral("Готово. Выберите фигуру на панели "
                                   "инструментов или в меню «Фигура»."));

    if (QCoreApplication::arguments().contains(QStringLiteral("--demo")))
        m_canvas->loadDemoScene();
}

MainWindow::~MainWindow() = default;

void MainWindow::createMenus()
{
    QMenu *fileMenu = menuBar()->addMenu(QStringLiteral("Файл"));
    QAction *clearSceneAction = new QAction(QStringLiteral("Очистить сцену"), this);
    clearSceneAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+N")));
    clearSceneAction->setStatusTip(QStringLiteral("Удалить все фигуры"));
    connect(clearSceneAction, &QAction::triggered, this, &MainWindow::onClearScene);
    fileMenu->addAction(clearSceneAction);
    fileMenu->addSeparator();
    QAction *exitAction = new QAction(QStringLiteral("Выход"), this);
    exitAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+Q")));
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    fileMenu->addAction(exitAction);

    QMenu *shapeMenu = menuBar()->addMenu(QStringLiteral("Фигура"));

    m_shapeActions.append(createShapeAction(QStringLiteral("Прямоугольник"),
                                            ShapeType::Rectangle,
                                            QKeySequence(QStringLiteral("Ctrl+1"))));
    m_shapeActions.append(createShapeAction(QStringLiteral("Квадрат"),
                                            ShapeType::Square,
                                            QKeySequence(QStringLiteral("Ctrl+2"))));
    m_shapeActions.append(createShapeAction(QStringLiteral("Эллипс"),
                                            ShapeType::Ellipse,
                                            QKeySequence(QStringLiteral("Ctrl+3"))));
    m_shapeActions.append(createShapeAction(QStringLiteral("Круг"),
                                            ShapeType::Circle,
                                            QKeySequence(QStringLiteral("Ctrl+4"))));
    m_shapeActions.append(createShapeAction(QStringLiteral("Треугольник"),
                                            ShapeType::Triangle,
                                            QKeySequence(QStringLiteral("Ctrl+5"))));
    m_shapeActions.append(createShapeAction(QStringLiteral("Отрезок"),
                                            ShapeType::Segment,
                                            QKeySequence(QStringLiteral("Ctrl+6"))));

    for (QAction *action : m_shapeActions)
        shapeMenu->addAction(action);

    QMenu *editMenu = menuBar()->addMenu(QStringLiteral("Правка"));

    m_selectAllAction = new QAction(QStringLiteral("Выделить все"), this);
    m_selectAllAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+A")));
    connect(m_selectAllAction, &QAction::triggered, this, &MainWindow::onSelectAll);
    editMenu->addAction(m_selectAllAction);

    m_clearSelectionAction = new QAction(QStringLiteral("Снять выделение"), this);
    m_clearSelectionAction->setShortcut(QKeySequence(QStringLiteral("Esc")));
    connect(m_clearSelectionAction, &QAction::triggered,
            this, &MainWindow::onClearSelection);
    editMenu->addAction(m_clearSelectionAction);

    m_deleteAction = new QAction(QStringLiteral("Удалить"), this);
    m_deleteAction->setShortcut(QKeySequence(QStringLiteral("Del")));
    connect(m_deleteAction, &QAction::triggered, this, &MainWindow::onDeleteSelected);
    editMenu->addAction(m_deleteAction);

    editMenu->addSeparator();

    m_colorAction = new QAction(QStringLiteral("Цвет..."), this);
    m_colorAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+K")));
    connect(m_colorAction, &QAction::triggered, this, &MainWindow::onChooseColor);
    editMenu->addAction(m_colorAction);

    QMenu *helpMenu = menuBar()->addMenu(QStringLiteral("Справка"));

    QAction *hotkeysAction = new QAction(QStringLiteral("Горячие клавиши"), this);
    hotkeysAction->setShortcuts({QKeySequence(QStringLiteral("F1")),
                                 QKeySequence(QStringLiteral("Ctrl+H"))});
    connect(hotkeysAction, &QAction::triggered, this, &MainWindow::onShowHotkeys);
    helpMenu->addAction(hotkeysAction);

    QAction *aboutAction = new QAction(QStringLiteral("О программе"), this);
    connect(aboutAction, &QAction::triggered, this, &MainWindow::onAbout);
    helpMenu->addAction(aboutAction);
}

void MainWindow::createToolBar()
{
    QToolBar *toolBar = addToolBar(QStringLiteral("Инструменты"));
    toolBar->setObjectName(QStringLiteral("mainToolBar"));
    toolBar->setMovable(false);
    toolBar->setFloatable(false);
    toolBar->setToolButtonStyle(Qt::ToolButtonTextOnly);

    for (QAction *action : m_shapeActions)
        toolBar->addAction(action);

    toolBar->addSeparator();
    toolBar->addAction(m_colorAction);
    toolBar->addAction(m_deleteAction);
    toolBar->addAction(m_selectAllAction);
    toolBar->addAction(m_clearSelectionAction);
}

void MainWindow::createStatusBar()
{
    m_statusLabel = new QLabel(this);
    m_statusLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    statusBar()->addWidget(m_statusLabel, 1);

    m_selectionLabel = new QLabel(QStringLiteral("Выбрано: 0"), this);
    m_selectionLabel->setMinimumWidth(120);
    statusBar()->addPermanentWidget(m_selectionLabel);

    m_countLabel = new QLabel(QStringLiteral("Фигур: 0"), this);
    m_countLabel->setMinimumWidth(90);
    statusBar()->addPermanentWidget(m_countLabel);
}

QAction *MainWindow::createShapeAction(const QString &text, ShapeType type,
                                       const QKeySequence &shortcut)
{
    QAction *action = new QAction(text, this);
    action->setShortcut(shortcut);
    action->setStatusTip(QStringLiteral("Создать фигуру: %1").arg(text));
    action->setToolTip(QStringLiteral("%1 (%2)")
                           .arg(text, shortcut.toString(QKeySequence::NativeText)));

    connect(action, &QAction::triggered, this, [this, type]() {
        m_canvas->createShape(type);
    });

    return action;
}

void MainWindow::onChooseColor()
{
    QColorDialog dialog(m_currentColor, this);
    dialog.setWindowTitle(QStringLiteral("Цвет фигуры"));

    if (dialog.exec() != QDialog::Accepted)
        return;

    m_currentColor = dialog.currentColor();
    if (!m_currentColor.isValid())
        return;

    m_canvas->setDefaultColor(m_currentColor);

    if (m_canvas->selectedCount() > 0) {
        m_canvas->setSelectedColor(m_currentColor);
    } else {
        onStatusMessage(QStringLiteral("Цвет для новых фигур: %1.")
                            .arg(m_currentColor.name()));
    }
}

void MainWindow::onDeleteSelected()
{
    m_canvas->deleteSelected();
}

void MainWindow::onSelectAll()
{
    m_canvas->selectAll();
}

void MainWindow::onClearSelection()
{
    m_canvas->clearSelection();
}

void MainWindow::onClearScene()
{
    if (m_storage.count() == 0) {
        onStatusMessage(QStringLiteral("Рабочая область уже пуста."));
        return;
    }

    const QMessageBox::StandardButton answer = QMessageBox::question(
        this,
        QStringLiteral("Очистка сцены"),
        QStringLiteral("Удалить все фигуры из рабочей области?"),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (answer == QMessageBox::Yes)
        m_canvas->clearScene();
}

void MainWindow::onShowHotkeys()
{
    QMessageBox box(this);
    box.setWindowTitle(QStringLiteral("Горячие клавиши"));
    box.setTextFormat(Qt::RichText);
    box.setText(QStringLiteral(
        "<h3>Управление редактором</h3>"
        "<table cellspacing='6' cellpadding='2'>"
        "<tr><td><b>Стрелки</b></td><td>перемещение на 1 px</td></tr>"
        "<tr><td><b>Shift + стрелки</b></td><td>перемещение на 10 px</td></tr>"
        "<tr><td><b>Ctrl + стрелки</b></td><td>изменение размера</td></tr>"
        "<tr><td><b>Ctrl + A</b></td><td>выделить все фигуры</td></tr>"
        "<tr><td><b>Esc</b></td><td>снять выделение</td></tr>"
        "<tr><td><b>Delete</b></td><td>удалить выделенные фигуры</td></tr>"
        "<tr><td><b>Ctrl + K</b></td><td>выбрать цвет</td></tr>"
        "<tr><td><b>Ctrl + 1...6</b></td><td>создать фигуру</td></tr>"
        "</table>"
        "<p>Фигуру можно также перетаскивать мышью, а несколько фигур "
        "выделять рамкой или щелчками с зажатой клавишей Ctrl.</p>"));
    box.setStandardButtons(QMessageBox::Ok);
    box.exec();
}

void MainWindow::onAbout()
{
    QMessageBox::about(
        this,
        QStringLiteral("О программе"),
        QStringLiteral(
            "<h3>Визуальный редактор</h3>"
            "<p>Лабораторная работа №4 по объектно-ориентированному "
            "программированию.</p>"
            "<p>Редактор векторных фигур: прямоугольник, квадрат, эллипс, "
            "круг, треугольник и отрезок. Поддерживаются выделение, "
            "перемещение, изменение размера, выбор цвета и удаление.</p>"
            "<p>Технологии: C++17, Qt Widgets, CMake.</p>"));
}

void MainWindow::onSelectionChanged(int selected, int total)
{
    if (!m_selectionLabel)
        return;

    m_selectionLabel->setText(QStringLiteral("Выбрано: %1 из %2")
                                  .arg(selected)
                                  .arg(total));
}

void MainWindow::onShapeCountChanged(int total)
{
    if (m_countLabel)
        m_countLabel->setText(QStringLiteral("Фигур: %1").arg(total));
}

void MainWindow::onStatusMessage(const QString &message)
{
    if (m_statusLabel)
        m_statusLabel->setText(message);
}

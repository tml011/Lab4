#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "shapes.h"
#include "shapestorage.h"

#include <QColor>
#include <QKeySequence>
#include <QList>
#include <QMainWindow>

class CanvasWidget;
class QAction;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onChooseColor();
    void onDeleteSelected();
    void onSelectAll();
    void onClearSelection();
    void onClearScene();
    void onShowHotkeys();
    void onAbout();

    void onSelectionChanged(int selected, int total);
    void onShapeCountChanged(int total);
    void onStatusMessage(const QString &message);

private:
    void createMenus();
    void createToolBar();
    void createStatusBar();
    QAction *createShapeAction(const QString &text, ShapeType type,
                               const QKeySequence &shortcut);

    CShapeStorage m_storage;
    CanvasWidget *m_canvas = nullptr;

    QList<QAction *> m_shapeActions;
    QAction *m_colorAction = nullptr;
    QAction *m_deleteAction = nullptr;
    QAction *m_selectAllAction = nullptr;
    QAction *m_clearSelectionAction = nullptr;

    QLabel *m_statusLabel = nullptr;
    QLabel *m_selectionLabel = nullptr;
    QLabel *m_countLabel = nullptr;

    QColor m_currentColor = QColor("#e74c3c");
};

#endif // MAINWINDOW_H

#ifndef CFIGURE_H
#define CFIGURE_H

#include <QPainter>
#include <QPoint>
#include <QColor>
#include <QRect>

// Типы фигур для "ручного" полиморфизма (без virtual)
enum FigureType { TYPE_CIRCLE, TYPE_SQUARE, TYPE_RECTANGLE, TYPE_ELLIPSE, TYPE_TRIANGLE };

class CFigure {
protected:
    int x, y;           // Координаты центра
    int w, h;           // Габариты
    bool selected = false;
    QColor color = Qt::black;
    FigureType type;

public:
    CFigure(int x, int y, int w, int h, FigureType t)
        : x(x), y(y), w(w), h(h), type(t) {}

    void setSelected(bool s) { selected = s; }
    bool isSelected() const { return selected; }
    void setColor(const QColor &c) { color = c; }
    QColor getColor() const { return color; }

    bool isValidPosition(int nx, int ny, int nw, int nh, int canvasW, int canvasH) {
        int toolbarHeight = 50; // Высота панели инструментов

        if (nx - nw / 2 < 0) return false;
        if (nx + nw / 2 > canvasW) return false;

        // Ограничиваем сверху: ny - nh/2 не может быть меньше высоты панели
        if (ny - nh / 2 < toolbarHeight) return false;

        if (ny + nh / 2 > canvasH) return false;

        return true;
    }

    // Изменение размера с проверкой границ
    void resize(int dw, int dh, int canvasW, int canvasH) {
        int nextW = w + dw;
        int nextH = h + dh;
        if (nextW < 20 || nextH < 20) return; // Минимальный размер

        if (isValidPosition(x, y, nextW, nextH, canvasW, canvasH)) {
            w = nextW;
            h = nextH;
        }
    }

    // Отрисовка через switch, так как virtual запрещен
    void draw(QPainter &painter) {
        if (selected) painter.setPen(QPen(Qt::red, 3));
        else painter.setPen(QPen(color, 2));

        int x_left = x - w / 2;
        int y_top = y - h / 2;

        switch (type) {
        case TYPE_CIRCLE:
        case TYPE_ELLIPSE:
            painter.drawEllipse(x_left, y_top, w, h);
            break;
        case TYPE_SQUARE:
        case TYPE_RECTANGLE:
            painter.drawRect(x_left, y_top, w, h);
            break;
        case TYPE_TRIANGLE: {
            QPolygon poly;
            poly << QPoint(x, y_top) << QPoint(x_left, y_top + h) << QPoint(x_left + w, y_top + h);
            painter.drawPolygon(poly);
            break;
        }
        }
    }

    // Проверка попадания
    bool isHit(const QPoint &pos) {
        int x_left = x - w / 2;
        int y_top = y - h / 2;
        switch (type) {
        case TYPE_SQUARE:
        case TYPE_RECTANGLE:
            return QRect(x_left, y_top, w, h).contains(pos);
        case TYPE_CIRCLE:
        case TYPE_ELLIPSE: {
            double dx = pos.x() - x;
            double dy = pos.y() - y;
            double a = w / 2.0;
            double b = h / 2.0;
            return (dx * dx) / (a * a) + (dy * dy) / (b * b) <= 1.0;
        }
        case TYPE_TRIANGLE: {
            QPolygon poly;
            poly << QPoint(x, y_top) << QPoint(x_left, y_top + h) << QPoint(x_left + w, y_top + h);
            return poly.containsPoint(pos, Qt::OddEvenFill);
        }
        }
        return false;
    }

    // Контроль выхода за рабочую область (Требование Л.Р.4)
    bool canMoveTo(int nextX, int nextY, int canvasW, int canvasH) {
        return (nextX - w/2 >= 0 && nextY - h/2 >= 0 &&
                nextX + w/2 <= canvasW && nextY + h/2 <= canvasH);
    }

    void move(int dx, int dy, int canvasW, int canvasH) {
        if (canMoveTo(x + dx, y + dy, canvasW, canvasH)) {
            x += dx;
            y += dy;
        }
    }
};

// Простые классы-наследники
class CCircle : public CFigure { public: CCircle(int x, int y) : CFigure(x, y, 60, 60, TYPE_CIRCLE) {} };
class CSquare : public CFigure { public: CSquare(int x, int y) : CFigure(x, y, 60, 60, TYPE_SQUARE) {} };
class CRectangle : public CFigure { public: CRectangle(int x, int y) : CFigure(x, y, 100, 60, TYPE_RECTANGLE) {} };
class CEllipse : public CFigure { public: CEllipse(int x, int y) : CFigure(x, y, 100, 60, TYPE_ELLIPSE) {} };
class CTriangle : public CFigure { public: CTriangle(int x, int y) : CFigure(x, y, 70, 70, TYPE_TRIANGLE) {} };

#endif
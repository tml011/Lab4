#ifndef SHAPESTORAGE_H
#define SHAPESTORAGE_H

#include "cshape.h"

#include <QRect>
#include <vector>

// Собственный контейнер объектов из лабораторной работы №3.
// Снаружи и внутри ведёт себя как массив указателей на базовый класс CShape.
class CShapeStorage
{
public:
    CShapeStorage() = default;
    ~CShapeStorage();

    CShapeStorage(const CShapeStorage &) = delete;
    CShapeStorage &operator=(const CShapeStorage &) = delete;

    void add(CShape *shape);
    int count() const;
    CShape *at(int index) const;

    void clear();
    int removeSelected();
    void clearSelection();
    void selectAll();
    int selectedCount() const;
    QRect selectedBounds() const;

private:
    std::vector<CShape *> m_shapes;
};

#endif // SHAPESTORAGE_H

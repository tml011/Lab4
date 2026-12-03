#include "shapestorage.h"

CShapeStorage::~CShapeStorage()
{
    clear();
}

void CShapeStorage::add(CShape *shape)
{
    if (shape)
        m_shapes.push_back(shape);
}

int CShapeStorage::count() const
{
    return static_cast<int>(m_shapes.size());
}

CShape *CShapeStorage::at(int index) const
{
    if (index < 0 || index >= count())
        return nullptr;

    return m_shapes[static_cast<size_t>(index)];
}

void CShapeStorage::clear()
{
    for (CShape *shape : m_shapes)
        delete shape;

    m_shapes.clear();
}

int CShapeStorage::removeSelected()
{
    int removed = 0;

    for (int i = count() - 1; i >= 0; --i) {
        if (m_shapes[static_cast<size_t>(i)]->isSelected()) {
            delete m_shapes[static_cast<size_t>(i)];
            m_shapes.erase(m_shapes.begin() + i);
            ++removed;
        }
    }

    return removed;
}

void CShapeStorage::clearSelection()
{
    for (CShape *shape : m_shapes)
        shape->setSelected(false);
}

void CShapeStorage::selectAll()
{
    for (CShape *shape : m_shapes)
        shape->setSelected(true);
}

int CShapeStorage::selectedCount() const
{
    int selected = 0;

    for (CShape *shape : m_shapes) {
        if (shape->isSelected())
            ++selected;
    }

    return selected;
}

QRect CShapeStorage::selectedBounds() const
{
    QRect result;
    bool first = true;

    for (CShape *shape : m_shapes) {
        if (!shape->isSelected())
            continue;

        if (first) {
            result = shape->rect();
            first = false;
        } else {
            result = result.united(shape->rect());
        }
    }

    return result;
}

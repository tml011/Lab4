#ifndef MYSTORAGE_H
#define MYSTORAGE_H

#include "cfigure.h"
#include <vector>

class MyStorage {
private:
    // Храним указатели на базовый класс для реализации полиморфизма
    std::vector<CFigure*> objects;

public:
    MyStorage() {}

    // Деструктор: обязательно освобождаем память, так как храним указатели
    ~MyStorage() {
        for (CFigure* obj : objects) {
            delete obj;
        }
        objects.clear();
    }

    // Добавление новой фигуры в хранилище
    void add(CFigure* obj) {
        objects.push_back(obj);
    }

    // Получение количества объектов для циклов отрисовки
    int getCount() const {
        return (int)objects.size();
    }

    // Получение конкретного объекта по индексу
    CFigure* getObject(int index) {
        return objects[index];
    }

    // Удаление всех выделенных объектов (требование Л.Р.4)
    void deleteSelected() {
        for (int i = (int)objects.size() - 1; i >= 0; i--) {
            if (objects[i]->isSelected()) {
                delete objects[i]; // Сначала удаляем сам объект из памяти
                objects.erase(objects.begin() + i); // Затем удаляем указатель из вектора
            }
        }
    }
};

#endif // MYSTORAGE_H
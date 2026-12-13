#ifndef CATALOG_H
#define CATALOG_H

#include "Product.h"
#include <string>

// Класс-контейнер для хранения товаров в динамическом массиве
class Catalog
{
private:
    Product *items; // динамический массив
    int count;      // текущее число товаров
    int capacity;   // выделенная ёмкость
    int nextId;     // следующий свободный ID

    void resize(int newCap);          // расширение массива
    void appendRaw(const Product &p); // добавление без проверки ID

public:
    Catalog();
    ~Catalog();

    // Запрет копирования (чтобы не было двойного delete[])
    Catalog(const Catalog &) = delete;
    Catalog &operator=(const Catalog &) = delete;

    int add(const std::string &name, double price, int qty);
    bool removeById(int id);
    int indexById(int id) const;

    void searchByName(const std::string &query) const;
    void printAll() const;

    bool save(const std::string &path) const;
    bool load(const std::string &path);
    bool saveReport(const std::string &path) const;

    int getCount() const { return count; }
};

#endif
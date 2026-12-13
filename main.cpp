#include <iostream>
#include <fstream>
#include <string>
#include <limits>

// ---------- Структура товара ----------
struct Product
{
    std::string name;
    double price;
    int quantity;
};

// ---------- Класс каталога ----------
class Catalog
{
private:
    Product *items; // динамический массив
    int count;      // текущее число товаров
    int capacity;   // выделенная ёмкость

    void resize(int newCap)
    {
        Product *tmp = new Product[newCap];
        for (int i = 0; i < count; ++i)
            tmp[i] = items[i];
        delete[] items; // освобождаем старую память
        items = tmp;
        capacity = newCap;
    }

public:
    Catalog() : items(new Product[4]), count(0), capacity(4) {}

    ~Catalog()
    {
        delete[] items; // деструктор: без утечек
    }
}
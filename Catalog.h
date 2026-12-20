#ifndef CATALOG_H
#define CATALOG_H

#include "Product.h"
#include <string>

// Класс-контейнер для хранения товаров в динамическом массиве
class Catalog
{
private:
    Product *items; // динамический массив товаров
    int count;      // текущее число товаров в каталоге
    int capacity;   // выделенная ёмкость массива
    int nextId;     // следующий свободный идентификатор

    // Расширение массива до newCap элементов
    void resize(int newCap);

    // Добавление товара в конец массива без проверки/изменения ID
    void appendRaw(const Product &p);

public:
    // Конструктор: создаёт пустой каталог
    Catalog();

    // Деструктор: освобождает динамическую память
    ~Catalog();

    // Запрет копирования (чтобы избежать двойного delete[])
    Catalog(const Catalog &) = delete;
    Catalog &operator=(const Catalog &) = delete;

    // Добавление товара, возвращает присвоенный ID
    int add(const std::string &name, double price, int qty);

    // Удаление товара по ID (true — успешно)
    bool removeById(int id);

    // Поиск индекса товара по ID (-1, если не найден)
    int indexById(int id) const;

    // Получение копии товара по ID (true — найден)
    bool getById(int id, Product &out) const;

    // Частичное редактирование товара по ID:
    // changeName / changePrice / changeQty указывают, какие поля заменить
    bool editById(int id, const std::string &newName, double newPrice,
                  int newQty, bool changeName, bool changePrice, bool changeQty);

    // Поиск товаров по части названия (без учёта регистра)
    void searchByName(const std::string &query) const;

    // Вывод всех товаров в консоль в виде таблицы
    void printAll() const;

    // Сохранение каталога в CSV-файл
    bool save(const std::string &path) const;

    // Загрузка каталога из CSV-файла
    bool load(const std::string &path);

    // Формирование выровненного текстового отчёта с колонкой «Итого»
    bool saveReport(const std::string &path) const;

    // Геттер: текущее число товаров
    int getCount() const { return count; }
};

#endif
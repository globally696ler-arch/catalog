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

    void add(const Product &p)
    {
        if (count == capacity)
            resize(capacity * 2);
        items[count++] = p;
    }

    int find(const std::string &name) const
    {
        for (int i = 0; i < count; ++i)
            if (items[i].name == name)
                return i;
        return -1;
    }

    bool remove(const std::string &name)
    {
        int idx = find(name);
        if (idx == -1)
            return false;
        for (int i = idx; i < count - 1; ++i)
            items[i] = items[i + 1];
        --count;
        return true;
    }

    bool edit(const std::string &name)
    {
        int idx = find(name);
        if (idx == -1)
            return false;
        std::cout << "Новое название: ";
        std::getline(std::cin, items[idx].name);
        std::cout << "Новая цена: ";
        std::cin >> items[idx].price;
        std::cout << "Новое количество: ";
        std::cin >> items[idx].quantity;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return true;
    }

    void printAll() const
    {
        if (count == 0)
        {
            std::cout << "Каталог пуст.\n";
            return;
        }
        std::cout << "--- Товары ---\n";
        for (int i = 0; i < count; ++i)
            std::cout << i + 1 << ". " << items[i].name
                      << " | цена: " << items[i].price
                      << " | кол-во: " << items[i].quantity << "\n";
    }

    double totalValue() const
    {
        double sum = 0;
        for (int i = 0; i < count; ++i)
            sum += items[i].price * items[i].quantity;
        return sum;
    }

    bool saveToFile(const std::string &path) const
    {
        std::ofstream f(path);
        if (!f)
            return false;
        for (int i = 0; i < count; ++i)
            f << items[i].name << ';' << items[i].price << ';' << items[i].quantity << '\n';
        return true;
    }

    bool loadFromFile(const std::string &path)
    {
        std::ifstream f(path);
        if (!f)
            return false; // файла нет — не ошибка
        std::string line;
        while (std::getline(f, line))
        {
            if (line.empty())
                continue;
            size_t p1 = line.find(';');
            size_t p2 = line.find(';', p1 + 1);
            if (p1 == std::string::npos || p2 == std::string::npos)
            {
                std::cout << "Пропущена битая строка: " << line << "\n";
                continue;
            }
            Product p;
            p.name = line.substr(0, p1);
            try
            {
                p.price = std::stod(line.substr(p1 + 1, p2 - p1 - 1));
            }
            catch (...)
            {
                std::cout << "Битая цена, пропуск\n";
                continue;
            }
            try
            {
                p.quantity = std::stoi(line.substr(p2 + 1));
            }
            catch (...)
            {
                std::cout << "Битое кол-во, пропуск\n";
                continue;
            }
            add(p);
        }
        return true;
    }

    int getCount() const { return count; }
};

// ---------- Меню ----------
int main()
{
    Catalog catalog;
    catalog.loadFromFile("catalog.csv");

    int choice = -1;
    while (choice != 0)
    {
        std::cout << "\n=== КАТАЛОГ ТОВАРОВ ===\n"
                  << "1. Добавить\n2. Удалить\n3. Найти\n4. Показать все\n"
                  << "5. Редактировать\n6. Общая стоимость\n0. Выход\nВыбор: ";
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Неверный ввод!\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1)
        {
            Product p;
            std::cout << "Название: ";
            std::getline(std::cin, p.name);
            std::cout << "Цена: ";
            std::cin >> p.price;
            std::cout << "Количество: ";
            std::cin >> p.quantity;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            catalog.add(p);
            std::cout << "Добавлено.\n";
        }
        else if (choice == 2)
        {
            std::string n;
            std::cout << "Название: ";
            std::getline(std::cin, n);
            std::cout << (catalog.remove(n) ? "Удалено.\n" : "Не найдено.\n");
        }
        else if (choice == 3)
        {
            std::string n;
            std::cout << "Название: ";
            std::getline(std::cin, n);
            int i = catalog.find(n);
            std::cout << (i == -1 ? "Не найдено.\n" : "Найден.\n");
        }
        else if (choice == 4)
        {
            catalog.printAll();
        }
        else if (choice == 5)
        {
            std::string n;
            std::cout << "Название: ";
            std::getline(std::cin, n);
            std::cout << (catalog.edit(n) ? "Изменено.\n" : "Не найдено.\n");
        }
        else if (choice == 6)
        {
            std::cout << "Общая стоимость: " << catalog.totalValue() << "\n";
        }
    }
    catalog.saveToFile("catalog.csv");
    std::cout << "Данные сохранены. Выход.\n";
    return 0;
}
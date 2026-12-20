#include "Catalog.h"
#include <iostream>
#include <fstream>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <ostream>

// ---------- ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ----------

// Подсчёт реального числа символов в строке UTF-8 (русская буква = 1)
size_t utf8Length(const std::string &s)
{
    size_t len = 0;
    for (size_t i = 0; i < s.size(); ++i)
    {
        // Байты 10xxxxxx — продолжение многобайтового символа, их не считаем
        if ((static_cast<unsigned char>(s[i]) & 0xC0) != 0x80)
            ++len;
    }
    return len;
}

// Вывод строки и дополнение её пробелами до заданной ширины
void printPadded(std::ostream &f, const std::string &s, size_t width)
{
    f << s;
    size_t len = utf8Length(s);
    for (size_t i = len; i < width; ++i)
        f << ' ';
}

// ---------- СЛУЖЕБНЫЕ МЕТОДЫ КЛАССА ----------

// Расширение динамического массива до newCap элементов
void Catalog::resize(int newCap)
{
    Product *tmp = new Product[newCap]; // выделяем новый блок памяти
    for (int i = 0; i < count; ++i)
        tmp[i] = items[i]; // копируем старые элементы
    delete[] items;        // освобождаем старый массив
    items = tmp;           // обновляем указатель
    capacity = newCap;     // сохраняем новую ёмкость
}

// Добавление товара в конец массива без изменения id
void Catalog::appendRaw(const Product &p)
{
    if (count == capacity)
        resize(capacity * 2); // при заполнении — расширяем
    items[count++] = p;       // кладём элемент и увеличиваем счётчик
    if (p.id >= nextId)
        nextId = p.id + 1; // корректируем следующий свободный id
}

// ---------- КОНСТРУКТОР / ДЕСТРУКТОР ----------

// Начальное выделение массива на 4 элемента
Catalog::Catalog() : items(new Product[4]), count(0), capacity(4), nextId(1) {}

// Освобождение динамической памяти
Catalog::~Catalog()
{
    delete[] items;
}

// ---------- ОПЕРАЦИИ ----------

// Добавление нового товара с автоматическим присвоением id
int Catalog::add(const std::string &name, double price, int qty)
{
    Product p;
    p.id = nextId;
    p.name = name;
    p.price = price;
    p.quantity = qty;
    appendRaw(p);
    return p.id;
}

// Поиск индекса товара по id (-1, если не найден)
int Catalog::indexById(int id) const
{
    for (int i = 0; i < count; ++i)
        if (items[i].id == id)
            return i;
    return -1;
}

// Получение копии товара по id
bool Catalog::getById(int id, Product &out) const
{
    int idx = indexById(id);
    if (idx == -1)
        return false;
    out = items[idx];
    return true;
}

// Удаление товара по id со сдвигом оставшихся элементов
bool Catalog::removeById(int id)
{
    int idx = indexById(id);
    if (idx == -1)
        return false;
    for (int i = idx; i < count - 1; ++i)
        items[i] = items[i + 1]; // сдвигаем элементы влево
    --count;
    return true;
}

// Редактирование только выбранных полей товара
bool Catalog::editById(int id, const std::string &newName, double newPrice,
                       int newQty, bool changeName, bool changePrice, bool changeQty)
{
    int idx = indexById(id);
    if (idx == -1)
        return false;

    if (changeName)
        items[idx].name = newName;
    if (changePrice)
        items[idx].price = newPrice;
    if (changeQty)
        items[idx].quantity = newQty;

    return true;
}

// Поиск товаров по части названия без учёта регистра
void Catalog::searchByName(const std::string &query) const
{
    bool found = false;
    std::cout << "--- Результаты поиска ---\n";

    // Приводим запрос к нижнему регистру
    std::string q = query;
    for (size_t i = 0; i < q.size(); ++i)
        q[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(q[i])));

    for (int i = 0; i < count; ++i)
    {
        // Приводим название к нижнему регистру для сравнения
        std::string s = items[i].name;
        for (size_t j = 0; j < s.size(); ++j)
            s[j] = static_cast<char>(std::tolower(static_cast<unsigned char>(s[j])));

        if (s.find(q) != std::string::npos)
        {
            std::cout << "ID: " << items[i].id << " | " << items[i].name
                      << " | Цена: " << items[i].price
                      << " | Кол-во: " << items[i].quantity << "\n";
            found = true;
        }
    }
    if (!found)
        std::cout << "Ничего не найдено.\n";
}

// Выровненный вывод всех товаров в консоль
void Catalog::printAll() const
{
    if (count == 0)
    {
        std::cout << "Каталог пуст.\n";
        return;
    }

    const size_t W_ID = 5;
    const size_t W_NAME = 25;
    const size_t W_PRICE = 15;
    const size_t W_QTY = 15;

    std::cout << "--- Все товары ---\n";

    // Шапка таблицы
    printPadded(std::cout, "ID", W_ID);
    std::cout << " | ";
    printPadded(std::cout, "Название", W_NAME);
    std::cout << " | ";
    printPadded(std::cout, "Цена", W_PRICE);
    std::cout << " | ";
    printPadded(std::cout, "Кол-во", W_QTY);
    std::cout << "\n";

    // Разделительная линия
    std::cout << std::string(W_ID, '-') << "-+-"
              << std::string(W_NAME, '-') << "-+-"
              << std::string(W_PRICE, '-') << "-+-"
              << std::string(W_QTY, '-') << "\n";

    // Строки таблицы
    for (int i = 0; i < count; ++i)
    {
        printPadded(std::cout, std::to_string(items[i].id), W_ID);
        std::cout << " | ";
        printPadded(std::cout, items[i].name, W_NAME);
        std::cout << " | ";
        printPadded(std::cout, std::to_string(items[i].price), W_PRICE);
        std::cout << " | ";
        printPadded(std::cout, std::to_string(items[i].quantity), W_QTY);
        std::cout << "\n";
    }
}

// ---------- ФАЙЛЫ ----------

// Сохранение каталога в CSV-файл
bool Catalog::save(const std::string &path) const
{
    std::ofstream f(path.c_str());
    if (!f)
        return false;
    for (int i = 0; i < count; ++i)
        f << items[i].id << ';' << items[i].name << ';'
          << items[i].price << ';' << items[i].quantity << '\n';
    return true;
}

// Загрузка каталога из CSV-файла с проверкой строк
bool Catalog::load(const std::string &path)
{
    std::ifstream f(path.c_str());
    if (!f)
        return false;

    // Сбрасываем текущее состояние каталога
    delete[] items;
    items = new Product[4];
    count = 0;
    capacity = 4;
    nextId = 1;

    std::string line;
    int skipped = 0; // счётчик повреждённых строк

    while (std::getline(f, line))
    {
        if (line.empty())
            continue;

        // Ищем три разделителя ';' — должно быть 4 поля
        size_t p1 = line.find(';');
        size_t p2 = line.find(';', p1 + 1);
        size_t p3 = line.find(';', p2 + 1);
        if (p1 == std::string::npos || p2 == std::string::npos || p3 == std::string::npos)
        {
            ++skipped;
            continue;
        }

        std::string idStr = line.substr(0, p1);
        std::string nameStr = line.substr(p1 + 1, p2 - p1 - 1);
        std::string priceStr = line.substr(p2 + 1, p3 - p2 - 1);
        std::string qtyStr = line.substr(p3 + 1);

        int idVal = std::atoi(idStr.c_str());
        double priceVal = std::atof(priceStr.c_str());
        int qtyVal = std::atoi(qtyStr.c_str());

        // Проверка корректности данных
        if (idVal <= 0 || priceVal <= 0 || qtyVal <= 0 || nameStr.empty())
        {
            ++skipped;
            continue;
        }

        Product p;
        p.id = idVal;
        p.name = nameStr;
        p.price = priceVal;
        p.quantity = qtyVal;
        appendRaw(p);
    }

    if (skipped > 0)
        std::cout << "Предупреждение: пропущено повреждённых строк: " << skipped << "\n";

    return true;
}

// Выровненный отчёт в файл (с колонкой Итого, 3 знака после запятой)
bool Catalog::saveReport(const std::string &path) const
{
    std::ofstream f(path.c_str());
    if (!f)
        return false;

    const size_t W_ID = 5;
    const size_t W_NAME = 25;
    const size_t W_PRICE = 15;
    const size_t W_QTY = 15;
    const size_t W_TOTAL = 15;

    std::time_t t = std::time(0);
    std::tm *now = std::localtime(&t);

    size_t totalWidth = W_ID + W_NAME + W_PRICE + W_QTY + W_TOTAL + 12;

    f << std::string(totalWidth, '=') << "\n";
    f << "ОТЧЁТ ПО КАТАЛОГУ ТОВАРОВ\n";
    f << std::string(totalWidth, '=') << "\n";

    f << "Дата: ";
    if (now->tm_mday < 10)
        f << '0';
    f << now->tm_mday << ".";
    if (now->tm_mon + 1 < 10)
        f << '0';
    f << (now->tm_mon + 1) << ".";
    f << (now->tm_year + 1900) << "\n\n";

    // Шапка
    printPadded(f, "ID", W_ID);
    f << " | ";
    printPadded(f, "Название", W_NAME);
    f << " | ";
    printPadded(f, "Цена(рублей)", W_PRICE);
    f << " | ";
    printPadded(f, "Кол-во(штук)", W_QTY);
    f << " | ";
    printPadded(f, "Итого", W_TOTAL);
    f << "\n";

    // Разделитель
    f << std::string(W_ID, '-') << "-+-"
      << std::string(W_NAME, '-') << "-+-"
      << std::string(W_PRICE, '-') << "-+-"
      << std::string(W_QTY, '-') << "-+-"
      << std::string(W_TOTAL, '-') << "\n";

    double grandTotal = 0.0;

    for (int i = 0; i < count; ++i)
    {
        double rowTotal = items[i].price * items[i].quantity;
        grandTotal += rowTotal;

        // Форматируем числа с 3 знаками после запятой
        std::ostringstream priceStr, totalStr;
        priceStr << std::fixed << std::setprecision(3) << items[i].price;
        totalStr << std::fixed << std::setprecision(3) << rowTotal;

        printPadded(f, std::to_string(items[i].id), W_ID);
        f << " | ";
        printPadded(f, items[i].name, W_NAME);
        f << " | ";
        printPadded(f, priceStr.str(), W_PRICE);
        f << " | ";
        printPadded(f, std::to_string(items[i].quantity), W_QTY);
        f << " | ";
        printPadded(f, totalStr.str(), W_TOTAL);
        f << "\n";
    }

    f << "\nВсего товаров: " << count << "\n";

    // Итоговая сумма (тоже 3 знака)
    std::ostringstream grandStr;
    grandStr << std::fixed << std::setprecision(3) << grandTotal;
    f << "Общая стоимость каталога: " << grandStr.str() << " руб.\n";

    f << std::string(totalWidth, '=') << "\n";
    return true;
}
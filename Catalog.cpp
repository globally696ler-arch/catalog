#include "Catalog.h"
#include <iostream>
#include <fstream>
#include <cctype>
#include <cstdlib>
#include <ctime>

// ---------- служебные ----------

void Catalog::resize(int newCap)
{
    Product *tmp = new Product[newCap];
    for (int i = 0; i < count; ++i)
        tmp[i] = items[i];
    delete[] items;
    items = tmp;
    capacity = newCap;
}

void Catalog::appendRaw(const Product &p)
{
    if (count == capacity)
        resize(capacity * 2);
    items[count++] = p;
    if (p.id >= nextId)
        nextId = p.id + 1;
}

// ---------- конструктор / деструктор ----------

Catalog::Catalog() : items(new Product[4]), count(0), capacity(4), nextId(1) {}

Catalog::~Catalog()
{
    delete[] items;
}

// ---------- операции ----------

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

int Catalog::indexById(int id) const
{
    for (int i = 0; i < count; ++i)
        if (items[i].id == id)
            return i;
    return -1;
}

bool Catalog::removeById(int id)
{
    int idx = indexById(id);
    if (idx == -1)
        return false;
    for (int i = idx; i < count - 1; ++i)
        items[i] = items[i + 1];
    --count;
    return true;
}

// Поиск по части названия без учёта регистра
void Catalog::searchByName(const std::string &query) const
{
    bool found = false;
    std::cout << "--- Результаты поиска ---\n";

    std::string q = query;
    for (size_t i = 0; i < q.size(); ++i)
        q[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(q[i])));

    for (int i = 0; i < count; ++i)
    {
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

void Catalog::printAll() const
{
    if (count == 0)
    {
        std::cout << "Каталог пуст.\n";
        return;
    }
    std::cout << "--- Все товары ---\n";
    for (int i = 0; i < count; ++i)
    {
        std::cout << "ID: " << items[i].id << " | " << items[i].name
                  << " | Цена: " << items[i].price
                  << " | Кол-во: " << items[i].quantity << "\n";
    }
}

// ---------- файлы ----------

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

bool Catalog::load(const std::string &path)
{
    std::ifstream f(path.c_str());
    if (!f)
        return false;

    delete[] items;
    items = new Product[4];
    count = 0;
    capacity = 4;
    nextId = 1;

    std::string line;
    int skipped = 0;

    while (std::getline(f, line))
    {
        if (line.empty())
            continue;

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

// Красивый отчёт для печати
bool Catalog::saveReport(const std::string &path) const
{
    std::ofstream f(path.c_str());
    if (!f)
        return false;

    std::time_t t = std::time(0);
    std::tm *now = std::localtime(&t);

    f << "========================================\n";
    f << "       ОТЧЁТ ПО КАТАЛОГУ ТОВАРОВ\n";
    f << "========================================\n";
    f << "Дата: " << (now->tm_mday < 10 ? "0" : "") << now->tm_mday << "."
      << ((now->tm_mon + 1) < 10 ? "0" : "") << (now->tm_mon + 1) << "."
      << (now->tm_year + 1900) << "\n\n";

    f << "ID  | Название                | Цена    | Кол-во\n";
    f << "----+-------------------------+---------+-------\n";

    for (int i = 0; i < count; ++i)
    {
        f << items[i].id;
        for (int pad = 0; pad < (3 - (items[i].id >= 10 ? (items[i].id >= 100 ? 3 : 2) : 1)); ++pad)
            f << ' ';
        f << " | " << items[i].name;
        for (size_t pad = 0; pad < (24 - items[i].name.size()); ++pad)
            f << ' ';
        f << "| " << items[i].price;
        for (int pad = 0; pad < 8 - 5; ++pad)
            f << ' ';
        f << "| " << items[i].quantity << "\n";
    }

    f << "\nВсего товаров: " << count << "\n";
    f << "========================================\n";
    return true;
}
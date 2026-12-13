#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

// Структура товара: одно логическое целое
struct Product
{
    int id;           // уникальный идентификатор
    std::string name; // название (только буквы, пробел, дефис)
    double price;     // цена > 0
    int quantity;     // количество >= 1
};

#endif
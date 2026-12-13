#include "Catalog.h"
#include <iostream>
#include <string>
#include <cctype>
#include <windows.h>

// ---------- вспомогательные ----------

// Проверка названия: только буквы (лат/кир), пробел, дефис
bool isValidName(const std::string &str)
{
    if (str.empty())
        return false;

    for (size_t i = 0; i < str.length(); ++i)
    {
        unsigned char c = static_cast<unsigned char>(str[i]);

        if (c == ' ' || c == '-')
            continue;
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
            continue;
        // UTF-8 русские буквы: первый байт 0xD0/0xD1, второй 0x80..0xBF
        if ((c == 0xD0 || c == 0xD1) && i + 1 < str.length())
        {
            unsigned char n = static_cast<unsigned char>(str[i + 1]);
            if (n >= 0x80 && n <= 0xBF)
            {
                ++i; // пропускаем второй байт
                continue;
            }
        }
        return false;
    }
    return true;
}

bool isAllDigits(const std::string &s, bool allowMinus, bool allowDot)
{
    if (s.empty())
        return false;
    bool hasDigit = false;
    int dots = 0;
    for (size_t i = 0; i < s.size(); ++i)
    {
        char c = s[i];
        if (c == '-' && allowMinus && i == 0)
            continue;
        if (c == '.' && allowDot)
        {
            ++dots;
            if (dots > 1)
                return false;
            continue;
        }
        if (c >= '0' && c <= '9')
        {
            hasDigit = true;
            continue;
        }
        return false;
    }
    return hasDigit;
}

int parseDouble(const std::string &s, bool &ok)
{
    // заглушка, не используется — оставлено для единообразия
    (void)s;
    ok = false;
    return 0;
}

// Ручной парсинг int без try-catch
bool readInt(const std::string &prompt, int &out, int minVal)
{
    std::string input;
    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, input);

        if (input == "Esc" || input == "esc")
            return false;
        if (input == "F1" || input == "?")
        {
            std::cout << "[Справка] Введите целое число >= " << minVal
                      << ". Esc — отмена.\n";
            continue;
        }
        if (!isAllDigits(input, true, false))
        {
            std::cout << "Ошибка: введите целое число.\n";
            continue;
        }

        int val = 0;
        size_t start = (input[0] == '-') ? 1 : 0;
        for (size_t i = start; i < input.size(); ++i)
            val = val * 10 + (input[i] - '0');
        if (input[0] == '-')
            val = -val;

        if (val < minVal)
        {
            std::cout << "Ошибка: число должно быть >= " << minVal << ".\n";
            continue;
        }
        out = val;
        return true;
    }
}

// Ручной парсинг double без try-catch
bool readDouble(const std::string &prompt, double &out)
{
    std::string input;
    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, input);

        if (input == "Esc" || input == "esc")
            return false;
        if (input == "F1" || input == "?")
        {
            std::cout << "[Справка] Введите цену (число > 0). Esc — отмена.\n";
            continue;
        }

        // заменяем запятую на точку
        for (size_t i = 0; i < input.size(); ++i)
            if (input[i] == ',')
                input[i] = '.';

        if (!isAllDigits(input, false, true))
        {
            std::cout << "Ошибка: введите число (например 12.50).\n";
            continue;
        }

        // парсинг: целая и дробная часть
        size_t dotPos = input.find('.');
        std::string intPart = (dotPos == std::string::npos) ? input : input.substr(0, dotPos);
        std::string fracPart = (dotPos == std::string::npos) ? "" : input.substr(dotPos + 1);

        double val = 0.0;
        for (size_t i = 0; i < intPart.size(); ++i)
            val = val * 10.0 + (intPart[i] - '0');

        double frac = 0.0;
        double div = 1.0;
        for (size_t i = 0; i < fracPart.size(); ++i)
        {
            frac = frac * 10.0 + (fracPart[i] - '0');
            div *= 10.0;
        }
        val += frac / div;

        if (val <= 0)
        {
            std::cout << "Ошибка: цена должна быть больше нуля.\n";
            continue;
        }
        out = val;
        return true;
    }
}

bool readString(const std::string &prompt, std::string &out)
{
    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, out);

        if (out == "Esc" || out == "esc")
            return false;
        if (out == "F1" || out == "?")
        {
            std::cout << "[Справка] Введите название (только буквы). Esc — отмена.\n";
            continue;
        }
        if (out.empty())
        {
            std::cout << "Ошибка: поле не может быть пустым.\n";
            continue;
        }
        if (!isValidName(out))
        {
            std::cout << "Ошибка: только буквы, пробел и дефис (без цифр).\n";
            continue;
        }
        return true;
    }
}

// ---------- интерфейс ----------

void printSplash()
{
    std::cout << "========================================\n";
    std::cout << "        КАТАЛОГ ТОВАРОВ  v1.0\n";
    std::cout << "----------------------------------------\n";
    std::cout << "  Учёт товаров: добавление, удаление,\n";
    std::cout << "  поиск, сохранение в файл, отчёт.\n";
    std::cout << "  Автор: Бороздина В. С., группа 861-ТОП234\n";
    std::cout << "========================================\n\n";
}

void printHelp()
{
    std::cout << "\n=== СПРАВКА ===\n"
              << "1. Добавить   — создаёт новый товар.\n"
              << "2. Удалить    — удаляет товар по ID (с подтверждением).\n"
              << "3. Найти      — поиск по части названия.\n"
              << "4. Показать   — выводит весь каталог.\n"
              << "5. Сохранить  — сохраняет данные в catalog.csv.\n"
              << "6. Загрузить  — читает данные из catalog.csv.\n"
              << "7. Отчёт      — сохраняет читаемый отчёт report.txt.\n"
              << "8. Справка    — этот текст.\n"
              << "0. Выход      — сохраняет и завершает работу.\n\n";
}

void printHint()
{
    std::cout << "[F1] Справка  [Esc] Отмена  [Enter] Подтвердить\n";
}

// ---------- main ----------

int main()
{
    SetConsoleOutputCP(65001); // UTF-8 для вывода

    printSplash();

    Catalog catalog;
    catalog.load("catalog.csv");

    int choice = -1;
    while (choice != 0)
    {
        std::cout << "\n=== МЕНЮ ===\n"
                  << "1. Добавить\n2. Удалить\n3. Найти\n4. Показать все\n"
                  << "5. Сохранить\n6. Загрузить\n7. Отчёт\n8. Справка\n0. Выход\n";
        printHint();
        std::cout << "Выбор: ";

        std::string input;
        std::getline(std::cin, input);

        if (input == "Esc" || input == "esc")
        {
            std::cout << "Выйти из программы? (y/n): ";
            std::string ans;
            std::getline(std::cin, ans);
            if (ans == "y" || ans == "Y")
                break;
            continue;
        }
        if (input == "F1" || input == "?")
        {
            printHelp();
            continue;
        }
        if (!isAllDigits(input, true, false))
        {
            std::cout << "Неверный ввод. Введите число.\n";
            continue;
        }

        // парсинг choice вручную
        choice = 0;
        size_t st = (input[0] == '-') ? 1 : 0;
        for (size_t i = st; i < input.size(); ++i)
            choice = choice * 10 + (input[i] - '0');
        if (input[0] == '-')
            choice = -choice;

        if (choice == 1)
        {
            std::string name;
            double price;
            int qty;

            if (!readString("Название: ", name))
                continue;
            if (!readDouble("Цена: ", price))
                continue;
            if (!readInt("Количество: ", qty, 1))
                continue;

            int newId = catalog.add(name, price, qty);
            std::cout << "Добавлено. Присвоен ID: " << newId << "\n";
        }
        else if (choice == 2)
        {
            int id;
            if (!readInt("Введите ID для удаления: ", id, 1))
                continue;

            if (catalog.indexById(id) == -1)
            {
                std::cout << "Товар не найден.\n";
                continue;
            }

            std::cout << "Вы уверены, что хотите удалить товар ID " << id << "? (y/n): ";
            std::string ans;
            std::getline(std::cin, ans);
            if (ans != "y" && ans != "Y")
            {
                std::cout << "Отменено.\n";
                continue;
            }

            if (catalog.removeById(id))
                std::cout << "Удалено.\n";
            else
                std::cout << "Товар не найден.\n";
        }
        else if (choice == 3)
        {
            std::string query;
            if (!readString("Введите часть названия: ", query))
                continue;
            catalog.searchByName(query);
        }
        else if (choice == 4)
        {
            catalog.printAll();
        }
        else if (choice == 5)
        {
            if (catalog.save("catalog.csv"))
                std::cout << "Сохранено.\n";
            else
                std::cout << "Ошибка сохранения.\n";
        }
        else if (choice == 6)
        {
            if (catalog.load("catalog.csv"))
                std::cout << "Загружено.\n";
            else
                std::cout << "Файл не найден.\n";
        }
        else if (choice == 7)
        {
            if (catalog.saveReport("report.txt"))
                std::cout << "Отчёт сохранён в report.txt.\n";
            else
                std::cout << "Ошибка сохранения отчёта.\n";
        }
        else if (choice == 8)
        {
            printHelp();
        }
        else if (choice != 0)
        {
            std::cout << "Неизвестная команда.\n";
        }
    }

    if (catalog.save("catalog.csv"))
        std::cout << "Данные сохранены. Выход.\n";
    return 0;
}
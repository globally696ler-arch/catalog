#include "Catalog.h"
#include <iostream>
#include <string>
#include <cctype>
#include <windows.h>

// ---------- вспомогательные функции ----------

// Проверка названия: только русские буквы, пробел и дефис
bool isValidName(const std::string &str)
{
    if (str.empty())
        return false;

    for (size_t i = 0; i < str.length(); ++i)
    {
        unsigned char c = static_cast<unsigned char>(str[i]);

        if (c == ' ' || c == '-')
            continue;

        // Русские буквы в UTF-8: первый байт 0xD0 или 0xD1, второй 0x80..0xBF
        if ((c == 0xD0 || c == 0xD1) && i + 1 < str.length())
        {
            unsigned char n = static_cast<unsigned char>(str[i + 1]);
            if (n >= 0x80 && n <= 0xBF)
            {
                ++i; // пропускаем второй байт
                continue;
            }
        }

        // Русские буквы в CP866 / CP1251 (одиночные байты > 127)
        if (c >= 0x80)
            continue;

        // Латиница, цифры, знаки — запрещены
        return false;
    }
    return true;
}

// Проверка, что строка состоит только из цифр (с учётом минуса/точки)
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

// Ручной парсинг int без try-catch. Ввод 0 или Esc — отмена.
bool readInt(const std::string &prompt, int &out, int minVal)
{
    std::string input;
    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, input);

        if (input == "Esc" || input == "esc" || input == "0")
            return false; // отмена
        if (input == "F1" || input == "?")
        {
            std::cout << "[Справка] Введите целое число >= " << minVal
                      << ". Esc или 0 — отмена.\n";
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

// Ручной парсинг double без try-catch. Ввод 0 или Esc — отмена.
bool readDouble(const std::string &prompt, double &out)
{
    std::string input;
    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, input);

        if (input == "Esc" || input == "esc" || input == "0")
            return false; // отмена
        if (input == "F1" || input == "?")
        {
            std::cout << "[Справка] Введите цену (число > 0). Esc или 0 — отмена.\n";
            continue;
        }

        for (size_t i = 0; i < input.size(); ++i)
            if (input[i] == ',')
                input[i] = '.'; // запятая как десятичный разделитель

        if (!isAllDigits(input, false, true))
        {
            std::cout << "Ошибка: введите число (например 12.50).\n";
            continue;
        }

        size_t dotPos = input.find('.');
        std::string intPart = (dotPos == std::string::npos) ? input : input.substr(0, dotPos);
        std::string fracPart = (dotPos == std::string::npos) ? "" : input.substr(dotPos + 1);

        double val = 0.0;
        for (size_t i = 0; i < intPart.size(); ++i)
            val = val * 10.0 + (intPart[i] - '0');

        double frac = 0.0, div = 1.0;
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

// Ввод строки с проверкой. Ввод 0 или Esc — отмена.
bool readString(const std::string &prompt, std::string &out)
{
    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, out);

        if (out == "Esc" || out == "esc" || out == "0")
            return false; // отмена
        if (out == "F1" || out == "?")
        {
            std::cout << "[Справка] Введите название (только русские буквы). Esc или 0 — отмена.\n";
            continue;
        }
        if (out.empty())
        {
            std::cout << "Ошибка: поле не может быть пустым.\n";
            continue;
        }
        if (!isValidName(out))
        {
            std::cout << "Ошибка: только русские буквы, пробел и дефис.\n";
            continue;
        }
        return true;
    }
}

// ---------- интерфейс ----------

// Рекламная заставка при запуске
void printSplash()
{
    std::cout << "========================================\n";
    std::cout << "             КАТАЛОГ ТОВАРОВ\n";
    std::cout << "----------------------------------------\n";
    std::cout << "  Автор: Бороздина В. С., группа 861-ТОП234\n";
    std::cout << "========================================\n\n";
}

// Текст справки по командам меню
void printHelp()
{
    std::cout << "\n=== СПРАВКА ===\n"
              << "1. Добавить     — создаёт новый товар.\n"
              << "2. Удалить      — удаляет товар по ID (с подтверждением).\n"
              << "3. Найти        — поиск по части названия.\n"
              << "4. Показать     — выводит весь каталог.\n"
              << "5. Сохранить    — сохраняет данные в catalog.csv.\n"
              << "6. Загрузить    — читает данные из catalog.csv.\n"
              << "7. Отчёт        — сохраняет читаемый отчёт report.txt.\n"
              << "8. Справка      — этот текст.\n"
              << "9. Редактировать — изменение полей товара по ID.\n"
              << "0. Выход        — сохраняет и завершает работу.\n"
              << "   В любом поле: Esc или 0 — отмена, F1 — справка.\n\n";
}

// Строка подсказки с горячими клавишами
void printHint()
{
    std::cout << "[F1] Справка  [Esc/0] Отмена  [Enter] Подтвердить\n";
}

// ---------- main ----------

int main()
{
    SetConsoleCP(65001);       // UTF-8 для ввода
    SetConsoleOutputCP(65001); // UTF-8 для вывода

    printSplash(); // показываем заставку

    Catalog catalog;             // создаём каталог
    catalog.load("catalog.csv"); // загружаем данные при старте

    int choice = -1;
    while (choice != 0) // главный цикл меню
    {
        std::cout << "\n=== МЕНЮ ===\n"
                  << "1. Добавить\n2. Удалить\n3. Найти\n4. Показать все\n"
                  << "5. Сохранить\n6. Загрузить\n7. Отчёт\n8. Справка\n"
                  << "9. Редактировать\n0. Выход\n";
        printHint();
        std::cout << "Выбор: ";

        std::string input;
        std::getline(std::cin, input);

        // Esc в главном меню — выход с подтверждением
        if (input == "Esc" || input == "esc")
        {
            std::cout << "Выйти из программы? (y/n): ";
            std::string ans;
            std::getline(std::cin, ans);
            if (ans == "y" || ans == "Y")
                break;
            continue;
        }
        // F1 в главном меню — справка
        if (input == "F1" || input == "?")
        {
            printHelp();
            continue;
        }
        // Проверка, что введено число
        if (!isAllDigits(input, true, false))
        {
            std::cout << "Неверный ввод. Введите число.\n";
            continue;
        }

        // Ручной парсинг номера пункта меню
        choice = 0;
        size_t st = (input[0] == '-') ? 1 : 0;
        for (size_t i = st; i < input.size(); ++i)
            choice = choice * 10 + (input[i] - '0');
        if (input[0] == '-')
            choice = -choice;

        if (choice == 1)
        {
            // --- ДОБАВЛЕНИЕ ТОВАРА ---
            std::string name;
            double price;
            int qty;

            if (!readString("Название: ", name))
                continue;
            if (!readDouble("Цена(руб.): ", price))
                continue;
            if (!readInt("Количество(шт.): ", qty, 1))
                continue;

            int newId = catalog.add(name, price, qty);
            std::cout << "Добавлено. Присвоен ID: " << newId << "\n";
        }
        else if (choice == 2)
        {
            // --- УДАЛЕНИЕ ТОВАРА ---
            int id;
            if (!readInt("Введите ID для удаления: ", id, 1))
                continue;

            if (catalog.indexById(id) == -1)
            {
                std::cout << "Товар не найден.\n";
                continue;
            }

            // Подтверждение удаления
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
            // --- ПОИСК ТОВАРА ---
            std::string query;
            if (!readString("Введите часть названия: ", query))
                continue;
            catalog.searchByName(query);
        }
        else if (choice == 4)
        {
            // --- ВЫВОД ВСЕХ ТОВАРОВ ---
            catalog.printAll();
        }
        else if (choice == 5)
        {
            // --- СОХРАНЕНИЕ В ФАЙЛ ---
            if (catalog.save("catalog.csv"))
                std::cout << "Сохранено.\n";
            else
                std::cout << "Ошибка сохранения.\n";
        }
        else if (choice == 6)
        {
            // --- ЗАГРУЗКА ИЗ ФАЙЛА ---
            if (catalog.load("catalog.csv"))
                std::cout << "Загружено.\n";
            else
                std::cout << "Файл не найден.\n";
        }
        else if (choice == 7)
        {
            // --- ФОРМИРОВАНИЕ ОТЧЁТА ---
            if (catalog.saveReport("report.txt"))
                std::cout << "Отчёт сохранён в report.txt.\n";
            else
                std::cout << "Ошибка сохранения отчёта.\n";
        }
        else if (choice == 8)
        {
            // --- СПРАВКА ---
            printHelp();
        }
        else if (choice == 9)
        {
            // --- РЕДАКТИРОВАНИЕ ТОВАРА ---
            int id;
            while (true)
            {
                if (!readInt("Введите ID товара для редактирования: ", id, 1))
                    break; // отмена (Esc/0)

                Product current;
                if (!catalog.getById(id, current))
                {
                    std::cout << "Ошибка: товар с таким ID не найден. Попробуйте ещё раз.\n";
                    continue; // спросим ID заново
                }

                std::cout << "Редактирование товара ID " << id << ".\n";
                std::cout << "(Введите 'y' для замены, 'n' — оставить как есть)\n";

                // --- Замена названия ---
                std::string ans;
                std::string newName = current.name;
                bool changeName = false;
                while (true)
                {
                    std::cout << "Название (" << current.name << ") заменить? (y/n): ";
                    std::getline(std::cin, ans);
                    if (ans == "y" || ans == "Y" || ans == "да" || ans == "Да")
                    {
                        changeName = true;
                        break;
                    }
                    if (ans == "n" || ans == "N" || ans == "нет" || ans == "Нет")
                    {
                        changeName = false;
                        break;
                    }
                    std::cout << "Ошибка: введите 'y' или 'n'.\n";
                }
                if (changeName)
                {
                    if (!readString("Новое название: ", newName))
                        break; // отмена
                }

                // --- Замена цены ---
                double newPrice = current.price;
                bool changePrice = false;
                while (true)
                {
                    std::cout << "Цена (" << current.price << ") заменить? (y/n): ";
                    std::getline(std::cin, ans);
                    if (ans == "y" || ans == "Y" || ans == "да" || ans == "Да")
                    {
                        changePrice = true;
                        break;
                    }
                    if (ans == "n" || ans == "N" || ans == "нет" || ans == "Нет")
                    {
                        changePrice = false;
                        break;
                    }
                    std::cout << "Ошибка: введите 'y' или 'n'.\n";
                }
                if (changePrice)
                {
                    if (!readDouble("Новая цена: ", newPrice))
                        break;
                }

                // --- Замена количества ---
                int newQty = current.quantity;
                bool changeQty = false;
                while (true)
                {
                    std::cout << "Количество (" << current.quantity << ") заменить? (y/n): ";
                    std::getline(std::cin, ans);
                    if (ans == "y" || ans == "Y" || ans == "да" || ans == "Да")
                    {
                        changeQty = true;
                        break;
                    }
                    if (ans == "n" || ans == "N" || ans == "нет" || ans == "Нет")
                    {
                        changeQty = false;
                        break;
                    }
                    std::cout << "Ошибка: введите 'y' или 'n'.\n";
                }
                if (changeQty)
                {
                    if (!readInt("Новое количество: ", newQty, 1))
                        break;
                }

                // Применяем изменения
                if (catalog.editById(id, newName, newPrice, newQty,
                                     changeName, changePrice, changeQty))
                    std::cout << "Товар обновлён.\n";
                else
                    std::cout << "Ошибка обновления.\n";

                break; // успешно завершили редактирование
            }
        }
        else if (choice != 0)
        {
            std::cout << "Неизвестная команда.\n";
        }
    }

    // Автосохранение при выходе
    if (catalog.save("catalog.csv"))
        std::cout << "Данные сохранены. Выход.\n";
    return 0;
}
// ==================== ГЛАВНЫЙ ФАЙЛ ПРОГРАММЫ ====================
// Файл: main.cpp
// Проект: Система учета абонентов сотовой связи
// Назначение: Точка входа в программу
// ================================================================

#include <iostream>
#include <memory>
#include <cstdlib>
#include <clocale>
#include <string>
#include <stdexcept>
#include "../headers/ConsoleUI.h"
#include "../headers/DataManager.h"
#include "../headers/BillingManager.h"

using namespace std;

// Функция для настройки локализации (для Windows)
void setupLocale() {
#ifdef _WIN32
    // Для корректного отображения кириллицы в Windows
    system("chcp 65001 > nul");
    // Удаляем вызовы SetConsoleOutputCP и SetConsoleCP
    // Вместо этого используем стандартные средства C++
#endif

    // Настройка локали для корректной работы с русским языком
    setlocale(LC_ALL, "Russian");
    std::locale::global(std::locale(""));
}

// Функция для вывода информации о программе
void printProgramInfo() {
    cout << "=========================================" << endl;
    cout << "   СИСТЕМА УЧЕТА АБОНЕНТОВ СОТОВОЙ СВЯЗИ" << endl;
    cout << "=========================================" << endl;
    cout << "   Версия: 2.0" << endl;
    cout << "   Автор: Учебный проект" << endl;
    cout << "   Дата сборки: " << __DATE__ << " " << __TIME__ << endl;
    cout << "=========================================" << endl;
    cout << endl;
}

// Функция для обработки аргументов командной строки
bool handleCommandLineArgs(int argc, char* argv[]) {
    if (argc > 1) {
        string arg = argv[1];
        if (arg == "--help" || arg == "-h") {
            cout << "Использование: cellular_system [опции]" << endl;
            cout << "Опции:" << endl;
            cout << "  --help, -h     Показать эту справку" << endl;
            cout << "  --test, -t     Запустить тестовый режим" << endl;
            cout << "  --reset, -r    Сбросить все данные" << endl;
            cout << "  --billing, -b  Запустить месячный биллинг" << endl;
            return false;
        }
    }
    return true;
}

int main(int argc, char* argv[]) {
    // Настройка локализации
    setupLocale();

    // Вывод информации о программе
    printProgramInfo();

    // Обработка аргументов командной строки
    if (!handleCommandLineArgs(argc, argv)) {
        return 0;
    }

    // Проверяем аргументы командной строки
    bool testMode = false;
    bool resetData = false;
    bool runBilling = false;

    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--test" || arg == "-t") {
            testMode = true;
        }
        else if (arg == "--reset" || arg == "-r") {
            resetData = true;
        }
        else if (arg == "--billing" || arg == "-b") {
            runBilling = true;
        }
    }

    try {
        // Инициализация менеджеров данных
        cout << "Инициализация системы..." << endl;

        DataManager& dataManager = DataManager::getInstance();
        BillingManager billingManager(dataManager);
        ConsoleUI ui(dataManager, billingManager);

        // Инициализация данных
        if (!dataManager.initialize()) {
            cerr << "Ошибка инициализации данных!" << endl;
            return 1;
        }

        cout << "Система успешно инициализирована." << endl;

        // Обработка специальных режимов
        if (resetData) {
            cout << "\nСброс всех данных..." << endl;
            dataManager.clearAllData();
            cout << "Все данные успешно сброшены." << endl;
            return 0;
        }

        if (runBilling) {
            cout << "\nЗапуск месячного биллинга..." << endl;
            billingManager.processMonthlyBilling();
            cout << "Биллинг завершен." << endl;
            return 0;
        }

        if (testMode) {
            cout << "\nЗапуск в тестовом режиме..." << endl;
            ui.testAllFeatures();
            return 0;
        }

        // Запуск основного интерфейса
        ui.run();

        // Сохранение данных перед выходом
        cout << "\nСохранение данных..." << endl;
        if (dataManager.saveAll()) {
            cout << "Данные успешно сохранены." << endl;
        }
        else {
            cerr << "Ошибка сохранения данных!" << endl;
        }

    }
    catch (const exception& e) {
        cerr << "\nКРИТИЧЕСКАЯ ОШИБКА: " << e.what() << endl;
        cerr << "Программа будет завершена." << endl;
        return 1;
    }
    catch (...) {
        cerr << "\nНЕИЗВЕСТНАЯ КРИТИЧЕСКАЯ ОШИБКА" << endl;
        cerr << "Программа будет завершена." << endl;
        return 1;
    }

    cout << "\nСпасибо за использование нашей системы!" << endl;
    cout << "До свидания!" << endl;

    return 0;
}
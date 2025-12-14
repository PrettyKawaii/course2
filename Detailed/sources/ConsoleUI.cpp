// ==================== РЕАЛИЗАЦИЯ КОНСОЛЬНОГО ИНТЕРФЕЙСА ====================
// Файл: ConsoleUI.cpp
// Проект: Система учета абонентов сотовой связи
// Назначение: Пользовательский интерфейс для всех ролей
// ===========================================================================

#include "../headers/ConsoleUI.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <string>
#include <vector>
#include <algorithm>  // Добавлено для std::min

// Определяем NOMINMAX перед включением Windows.h чтобы отключить макросы min/max
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#define CLEAR_SCREEN() system("cls")
#else
#include <cstdlib>
#define CLEAR_SCREEN() system("clear")
#endif

using namespace std;

ConsoleUI::ConsoleUI(DataManager& dm, BillingManager& bm)
    : dataManager(dm), billingManager(bm), currentUser(nullptr) {
}

ConsoleUI::~ConsoleUI() {
    if (currentUser) {
        delete currentUser;
    }
}

void ConsoleUI::clearScreen() {
    CLEAR_SCREEN();
}

void ConsoleUI::pause() {
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    cin.get();
}

void ConsoleUI::printHeader(const string& title) {
    clearScreen();
    cout << "=========================================" << endl;
    cout << "   " << title << endl;
    cout << "=========================================" << endl;
}

void ConsoleUI::printMenu(const vector<string>& options) {
    cout << "\nМЕНЮ:" << endl;
    for (size_t i = 0; i < options.size(); i++) {
        cout << "  " << (i + 1) << ". " << options[i] << endl;
    }
    cout << "  0. Выход" << endl;
    cout << "\nВыберите действие: ";
}

string ConsoleUI::inputString(const string& prompt, size_t maxLength) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);

        input = InputValidator::trim(input);

        if (input.empty()) {
            cout << "Ошибка: ввод не может быть пустым. Попробуйте снова." << endl;
            continue;
        }

        if (input.length() > maxLength) {
            cout << "Ошибка: максимальная длина " << maxLength << " символов. Попробуйте снова." << endl;
            continue;
        }

        return input;
    }
}

int ConsoleUI::inputInt(const string& prompt, int min, int max) {
    string input;
    int value;

    while (true) {
        cout << prompt;
        getline(cin, input);

        if (!InputValidator::tryParseInt(input, value)) {
            cout << "Ошибка: введите целое число. Попробуйте снова." << endl;
            continue;
        }

        if (value < min || value > max) {
            cout << "Ошибка: число должно быть в диапазоне от " << min << " до " << max << ". Попробуйте снова." << endl;
            continue;
        }

        return value;
    }
}

double ConsoleUI::inputDouble(const string& prompt, double min, double max) {
    string input;
    double value;

    while (true) {
        cout << prompt;
        getline(cin, input);

        if (!InputValidator::tryParseDouble(input, value)) {
            cout << "Ошибка: введите число. Попробуйте снова." << endl;
            continue;
        }

        if (value < min || value > max) {
            cout << "Ошибка: число должно быть в диапазоне от " << min << " до " << max << ". Попробуйте снова." << endl;
            continue;
        }

        return value;
    }
}

string ConsoleUI::inputPhoneNumber(const string& prompt) {
    string phone;

    while (true) {
        cout << prompt;
        getline(cin, phone);

        phone = InputValidator::cleanPhoneNumber(phone);

        if (!InputValidator::isValidPhoneNumber(phone)) {
            cout << "Ошибка: номер телефона должен содержать 9 цифр. Попробуйте снова." << endl;
            continue;
        }

        return phone;
    }
}

string ConsoleUI::inputDate(const string& prompt) {
    string date;

    while (true) {
        cout << prompt << " (YYYY-MM-DD): ";
        getline(cin, date);

        date = InputValidator::trim(date);

        if (!InputValidator::isValidDateFormat(date)) {
            cout << "Ошибка: неверный формат даты. Используйте YYYY-MM-DD." << endl;
            continue;
        }

        if (!InputValidator::isDateNotInFuture(date)) {
            cout << "Ошибка: дата не может быть в будущем." << endl;
            continue;
        }

        if (!InputValidator::isAdult(date)) {
            cout << "Ошибка: абонент должен быть старше 18 лет." << endl;
            continue;
        }

        return date;
    }
}

string ConsoleUI::inputPassword(const string& prompt) {
    string password;

    while (true) {
        cout << prompt;
        getline(cin, password);

        if (!InputValidator::isValidPassword(password)) {
            cout << "Ошибка: пароль должен содержать минимум 6 символов." << endl;
            continue;
        }

        return password;
    }
}

bool ConsoleUI::authenticate() {
    printHeader("АВТОРИЗАЦИЯ");

    string login = inputString("Логин: ", 50);
    string password = inputPassword("Пароль: ");

    currentUser = dataManager.authenticateUser(login, password);

    if (currentUser) {
        cout << "\n✅ Успешная авторизация! Добро пожаловать, " << login << "!" << endl;
        pause();
        return true;
    }
    else {
        cout << "\n❌ Ошибка авторизации. Неверный логин или пароль." << endl;
        pause();
        return false;
    }
}

void ConsoleUI::logout() {
    if (currentUser) {
        cout << "\nДо свидания, " << currentUser->getLogin() << "!" << endl;
        delete currentUser;
        currentUser = nullptr;
    }
    pause();
}

void ConsoleUI::showWelcomeScreen() {
    clearScreen();
    cout << "=========================================" << endl;
    cout << "   СИСТЕМА УЧЕТА АБОНЕНТОВ СОТОВОЙ СВЯЗИ" << endl;
    cout << "=========================================" << endl;
    cout << "   Версия 1.0" << endl;
    cout << "   Разработано для учебного проекта" << endl;
    cout << "=========================================" << endl;
    cout << "\nОсновные функции:" << endl;
    cout << "  • Управление абонентами" << endl;
    cout << "  • Управление тарифами" << endl;
    cout << "  • Обработка платежей" << endl;
    cout << "  • Автоматический биллинг" << endl;
    cout << "  • Отчеты и аналитика" << endl;
    cout << "=========================================" << endl;
    pause();
}

void ConsoleUI::showLoginScreen() {
    while (true) {
        printHeader("ВХОД В СИСТЕМУ");

        cout << "1. Войти в систему" << endl;
        cout << "2. Выйти из программы" << endl;
        cout << "\nВыберите действие: ";

        int choice = inputInt("", 1, 2);

        if (choice == 1) {
            if (authenticate()) {
                showMainMenu();
            }
        }
        else {
            cout << "\nЗавершение работы программы..." << endl;
            break;
        }
    }
}

void ConsoleUI::showMainMenu() {
    while (currentUser) {
        switch (currentUser->getRole()) {
        case UserRole::ADMINISTRATOR:
            adminLoop();
            break;
        case UserRole::OPERATOR:
            operatorLoop();
            break;
        case UserRole::SUBSCRIBER_USER:
            subscriberLoop();
            break;
        default:
            logout();
            return;
        }
    }
}

void ConsoleUI::adminLoop() {
    while (currentUser) {
        printHeader("ПАНЕЛЬ АДМИНИСТРАТОРА");

        vector<string> options = {
            "Управление тарифами",
            "Управление пользователями",
            "Формирование отчетов",
            "Управление дополнительными услугами",
            "Системные настройки",
            "Запуск биллинга",
            "Просмотр статистики",
            "Выход из системы"
        };

        printMenu(options);

        int choice = inputInt("", 0, 8);

        switch (choice) {
        case 1: manageTariffs(); break;
        case 2: manageUsers(); break;
        case 3: generateReports(); break;
        case 4: manageServices(); break;
        case 5: systemSettings(); break;
        case 6:
            billingManager.processMonthlyBilling();
            pause();
            break;
        case 7: {
            auto stats = dataManager.getStatistics();
            printHeader("СТАТИСТИКА СИСТЕМЫ");
            cout << "Количество пользователей: " << stats.totalUsers << endl;
            cout << "Количество абонентов: " << stats.totalSubscribers << endl;
            cout << "Активных абонентов: " << stats.activeSubscribers << endl;
            cout << "Заблокированных: " << stats.blockedSubscribers << endl;
            cout << "Общий баланс: " << stats.totalBalance << " руб." << endl;
            cout << "Ежемесячная выручка: " << stats.totalMonthlyRevenue << " руб." << endl;
            pause();
            break;
        }
        case 0:
            logout();
            return;
        }
    }
}

void ConsoleUI::operatorLoop() {
    while (currentUser) {
        printHeader("ПАНЕЛЬ ОПЕРАТОРА");

        vector<string> options = {
            "Регистрация нового абонента",
            "Обработка платежей",
            "Управление услугами абонента",
            "Просмотр информации об абонентах",
            "Смена тарифа абонента",
            "Блокировка/разблокировка абонента",
            "Просмотр статистики",
            "Выход из системы"
        };

        printMenu(options);

        int choice = inputInt("", 0, 8);

        switch (choice) {
        case 1: registerSubscriber(); break;
        case 2: processPayment(); break;
        case 3: manageSubscriberServices(); break;
        case 4: viewSubscriberInfo(); break;
        case 5: changeSubscriberTariff(); break;
        case 6: blockUnblockSubscriber(); break;
        case 7: {
            auto stats = dataManager.getStatistics();
            printHeader("СТАТИСТИКА");
            cout << "Всего абонентов: " << stats.totalSubscribers << endl;
            cout << "Активных: " << stats.activeSubscribers << endl;
            cout << "Заблокированных: " << stats.blockedSubscribers << endl;
            cout << "Общий баланс: " << stats.totalBalance << " руб." << endl;
            pause();
            break;
        }
        case 0:
            logout();
            return;
        }
    }
}

void ConsoleUI::subscriberLoop() {
    SubscriberUser* subUser = dynamic_cast<SubscriberUser*>(currentUser);
    if (!subUser) {
        logout();
        return;
    }

    Subscriber* subscriber = dataManager.getSubscriberById(subUser->getSubscriberId());
    if (!subscriber) {
        cout << "Ошибка: абонент не найден!" << endl;
        logout();
        return;
    }

    while (currentUser) {
        printHeader("ЛИЧНЫЙ КАБИНЕТ АБОНЕНТА");

        cout << "Абонент: " << subscriber->getFullName() << endl;
        cout << "Телефон: " << subscriber->getPhoneNumber() << endl;
        cout << "Баланс: " << subscriber->getBalance() << " руб." << endl;
        cout << "Статус: " << (subscriber->isActive() ? "АКТИВЕН" : "ЗАБЛОКИРОВАН") << endl;

        vector<string> options = {
            "Просмотр баланса",
            "Просмотр тарифа",
            "История платежей",
            "Пополнить счет",
            "Просмотр использованных услуг",
            "Просмотр счетов",
            "Смена пароля",
            "Выход из системы"
        };

        printMenu(options);

        int choice = inputInt("", 0, 8);

        switch (choice) {
        case 1: viewBalance(); break;
        case 2: viewTariff(); break;
        case 3: viewPaymentHistory(); break;
        case 4: topUpBalance(); break;
        case 5: viewServiceUsage(); break;
        case 6: viewInvoices(); break;
        case 7: changePassword(); break;
        case 0:
            logout();
            return;
        }
    }
}

// Реализация методов администратора
void ConsoleUI::manageTariffs() {
    while (true) {
        printHeader("УПРАВЛЕНИЕ ТАРИФАМИ");

        vector<string> options = {
            "Просмотр всех тарифов",
            "Добавить новый тариф",
            "Редактировать тариф",
            "Активировать/деактивировать тариф",
            "Удалить тариф",
            "Назад"
        };

        printMenu(options);

        int choice = inputInt("", 0, 5);

        if (choice == 0 || choice == 5) break;

        switch (choice) {
        case 1: {
            printHeader("ВСЕ ТАРИФЫ");
            auto tariffs = dataManager.getAllTariffs();
            if (tariffs.empty()) {
                cout << "Тарифы не найдены." << endl;
            }
            else {
                for (const auto& tariff : tariffs) {
                    cout << "\nID: " << tariff->getId() << endl;
                    cout << "Название: " << tariff->getName() << endl;
                    cout << "Ежемесячная плата: " << tariff->getMonthlyFee() << " руб." << endl;
                    cout << "Статус: ";
                    switch (tariff->getState()) {
                    case TariffState::AVAILABLE: cout << "Доступен"; break;
                    case TariffState::DISCONTINUED: cout << "Снят с продажи"; break;
                    case TariffState::PROMOTIONAL: cout << "Акционный"; break;
                    }
                    cout << endl;
                }
            }
            pause();
            break;
        }

        case 2: {
            printHeader("ДОБАВЛЕНИЕ НОВОГО ТАРИФА");

            TariffData data;
            data.name = inputString("Название тарифа: ", 50);
            data.monthlyFee = inputDouble("Ежемесячная плата (руб.): ", 0, 10000);
            data.minutesIncluded = inputInt("Включено минут: ", 0, 10000);
            data.smsIncluded = inputInt("Включено SMS: ", 0, 10000);
            data.dataIncluded = inputDouble("Включено данных (ГБ): ", 0, 1000);
            data.overLimitMinuteCost = inputDouble("Стоимость минуты сверх лимита (руб.): ", 0, 100);
            data.overLimitSMSCost = inputDouble("Стоимость SMS сверх лимита (руб.): ", 0, 100);
            data.overLimitDataCost = inputDouble("Стоимость 1 МБ сверх лимита (руб.): ", 0, 10);

            cout << "\nСтатус тарифа:" << endl;
            cout << "1. Доступен" << endl;
            cout << "2. Снят с продажи" << endl;
            cout << "3. Акционный" << endl;
            int statusChoice = inputInt("Выберите статус: ", 1, 3);

            switch (statusChoice) {
            case 1: data.state = TariffState::AVAILABLE; break;
            case 2: data.state = TariffState::DISCONTINUED; break;
            case 3: data.state = TariffState::PROMOTIONAL; break;
            }

            Tariff* newTariff = dataManager.createTariff(data);
            if (newTariff) {
                cout << "\n✅ Тариф успешно создан!" << endl;
            }
            else {
                cout << "\n❌ Ошибка создания тарифа." << endl;
            }
            pause();
            break;
        }

        case 3: {
            printHeader("РЕДАКТИРОВАНИЕ ТАРИФА");
            int tariffId = inputInt("Введите ID тарифа для редактирования: ", 1, 10000);

            Tariff* tariff = dataManager.getTariffById(tariffId);
            if (!tariff) {
                cout << "Тариф с ID " << tariffId << " не найден." << endl;
                pause();
                break;
            }

            TariffData data;
            data.name = inputString("Новое название тарифа [" + tariff->getName() + "]: ", 50);
            if (data.name.empty()) data.name = tariff->getName();

            cout << "Новая ежемесячная плата [" << tariff->getMonthlyFee() << "]: ";
            string feeInput;
            getline(cin, feeInput);
            if (!feeInput.empty()) {
                data.monthlyFee = stod(feeInput);
            }
            else {
                data.monthlyFee = tariff->getMonthlyFee();
            }

            if (dataManager.updateTariff(tariffId, data)) {
                cout << "\n✅ Тариф успешно обновлен!" << endl;
            }
            else {
                cout << "\n❌ Ошибка обновления тарифа." << endl;
            }
            pause();
            break;
        }
        }
    }
}

void ConsoleUI::manageUsers() {
    printHeader("УПРАВЛЕНИЕ ПОЛЬЗОВАТЕЛЯМИ");
    cout << "Функция в разработке..." << endl;
    pause();
}

void ConsoleUI::generateReports() {
    printHeader("ФОРМИРОВАНИЕ ОТЧЕТОВ");

    vector<string> options = {
        "Отчет по абонентам",
        "Отчет по платежам",
        "Отчет по тарифам",
        "Отчет по должникам",
        "Финансовый отчет",
        "Назад"
    };

    printMenu(options);

    int choice = inputInt("", 0, 5);

    if (choice == 0 || choice == 5) return;

    switch (choice) {
    case 1: {
        printHeader("ОТЧЕТ ПО АБОНЕНТАМ");
        auto subscribers = dataManager.getAllSubscribers();

        cout << left << setw(5) << "ID"
            << setw(25) << "ФИО"
            << setw(15) << "Телефон"
            << setw(10) << "Баланс"
            << setw(15) << "Статус" << endl;
        cout << string(70, '-') << endl;

        for (const auto& subscriber : subscribers) {
            cout << left << setw(5) << subscriber->getId()
                << setw(25) << (subscriber->getLastName() + " " + subscriber->getFirstName()).substr(0, 24)
                << setw(15) << subscriber->getPhoneNumber()
                << setw(10) << fixed << setprecision(2) << subscriber->getBalance();

            switch (subscriber->getState()) {
            case SubscriberState::SUBSCRIBER_REGISTERED: cout << setw(15) << "Зарегистрирован"; break;
            case SubscriberState::SUBSCRIBER_VERIFIED: cout << setw(15) << "Верифицирован"; break;
            case SubscriberState::SUBSCRIBER_INACTIVE: cout << setw(15) << "Неактивен"; break;
            case SubscriberState::SUBSCRIBER_TERMINATED: cout << setw(15) << "Расторгнут"; break;
            }
            cout << endl;
        }
        break;
    }

    case 4: {
        printHeader("ОТЧЕТ ПО ДОЛЖНИКАМ");
        auto debtors = billingManager.getTopDebtors();

        if (debtors.empty()) {
            cout << "Должники не найдены." << endl;
        }
        else {
            cout << left << setw(5) << "ID"
                << setw(25) << "ФИО"
                << setw(15) << "Долг" << endl;
            cout << string(45, '-') << endl;

            for (const auto& [subscriberId, debt] : debtors) {
                Subscriber* sub = dataManager.getSubscriberById(subscriberId);
                if (sub) {
                    cout << left << setw(5) << subscriberId
                        << setw(25) << sub->getFullName().substr(0, 24)
                        << setw(15) << fixed << setprecision(2) << debt << endl;
                }
            }
        }
        break;
    }
    }

    pause();
}

void ConsoleUI::manageServices() {
    printHeader("УПРАВЛЕНИЕ ДОПОЛНИТЕЛЬНЫМИ УСЛУГАМИ");
    cout << "Функция в разработке..." << endl;
    pause();
}

void ConsoleUI::systemSettings() {
    printHeader("СИСТЕМНЫЕ НАСТРОЙКИ");
    cout << "Функция в разработке..." << endl;
    pause();
}

// Реализация методов оператора

void ConsoleUI::registerSubscriber() {
    printHeader("РЕГИСТРАЦИЯ НОВОГО АБОНЕНТА");

    SubscriberData data;
    data.firstName = inputString("Имя: ", 50);
    data.lastName = inputString("Фамилия: ", 50);
    data.phoneNumber = inputPhoneNumber("Номер телефона (9 цифр): ");
    data.passportNumber = inputString("Паспортные данные: ", 20);
    data.birthDate = inputDate("Дата рождения");

    // Выбор тарифа
    auto availableTariffs = dataManager.getAvailableTariffs();
    if (availableTariffs.empty()) {
        cout << "Нет доступных тарифов. Сначала создайте тариф." << endl;
        pause();
        return;
    }

    cout << "\nДОСТУПНЫЕ ТАРИФЫ:" << endl;
    for (const auto& tariff : availableTariffs) {
        cout << tariff->getId() << ". " << tariff->getName()
            << " (" << tariff->getMonthlyFee() << " руб./мес.)" << endl;
    }

    data.tariffId = inputInt("\nВыберите ID тарифа: ", 1, 10000);

    data.initialBalance = inputDouble("Начальный баланс (руб.): ", 0, 1000000);

    cout << "\nСтатус абонента:" << endl;
    cout << "1. Зарегистрирован" << endl;
    cout << "2. Верифицирован" << endl;
    int statusChoice = inputInt("Выберите статус: ", 1, 2);

    data.state = (statusChoice == 1) ? SubscriberState::SUBSCRIBER_REGISTERED : SubscriberState::SUBSCRIBER_VERIFIED;

    cout << "\nСоздать личный кабинет для абонента?" << endl;
    cout << "1. Да" << endl;
    cout << "2. Нет" << endl;
    int createAccountChoice = inputInt("Выберите: ", 1, 2);

    bool createAccount = (createAccountChoice == 1);

    Subscriber* newSubscriber = dataManager.createSubscriber(data, createAccount);
    if (newSubscriber) {
        cout << "\n✅ Абонент успешно зарегистрирован!" << endl;
        cout << "ID абонента: " << newSubscriber->getId() << endl;
        cout << "Номер телефона: " << newSubscriber->getPhoneNumber() << endl;

        if (createAccount) {
            cout << "Логин для личного кабинета: user" << data.phoneNumber << endl;
            cout << "Пароль: password123" << endl;
            cout << "Рекомендуем сменить пароль при первом входе!" << endl;
        }
    }
    else {
        cout << "\n❌ Ошибка регистрации абонента." << endl;
    }

    pause();
}

void ConsoleUI::processPayment() {
    printHeader("ОБРАБОТКА ПЛАТЕЖА");

    int subscriberId = inputInt("ID абонента: ", 1, 10000);

    Subscriber* subscriber = dataManager.getSubscriberById(subscriberId);
    if (!subscriber) {
        cout << "Абонент с ID " << subscriberId << " не найден." << endl;
        pause();
        return;
    }

    cout << "Абонент: " << subscriber->getFullName() << endl;
    cout << "Текущий баланс: " << subscriber->getBalance() << " руб." << endl;

    double amount = inputDouble("\nСумма платежа (руб.): ", 1, 1000000);

    cout << "\nТип оплаты:" << endl;
    cout << "1. Наличные" << endl;
    cout << "2. Банковская карта" << endl;
    cout << "3. Электронный кошелек" << endl;
    cout << "4. Прямое дебетование" << endl;
    int typeChoice = inputInt("Выберите тип: ", 1, 4);

    PaymentType type;
    switch (typeChoice) {
    case 1: type = PaymentType::CASH; break;
    case 2: type = PaymentType::BANK_CARD; break;
    case 3: type = PaymentType::E_WALLET; break;
    case 4: type = PaymentType::DIRECT_DEBIT; break;
    }

    PaymentData paymentData;
    paymentData.subscriberId = subscriberId;
    paymentData.amount = amount;
    paymentData.type = type;

    Payment* payment = dataManager.createPayment(paymentData);
    if (payment) {
        cout << "\n✅ Платеж успешно обработан!" << endl;
        cout << "Новый баланс: " << subscriber->getBalance() << " руб." << endl;

        // Если абонент был заблокирован и баланс стал положительным, разблокируем
        if (subscriber->isBlocked() && subscriber->getBalance() > 0) {
            dataManager.unblockSubscriber(subscriberId);
            cout << "Абонент разблокирован." << endl;
        }
    }
    else {
        cout << "\n❌ Ошибка обработки платежа." << endl;
    }

    pause();
}

void ConsoleUI::manageSubscriberServices() {
    printHeader("УПРАВЛЕНИЕ УСЛУГАМИ АБОНЕНТА");

    int subscriberId = inputInt("ID абонента: ", 1, 10000);

    Subscriber* subscriber = dataManager.getSubscriberById(subscriberId);
    if (!subscriber) {
        cout << "Абонент с ID " << subscriberId << " не найден." << endl;
        pause();
        return;
    }

    ServicePackage* package = dataManager.getServicePackage(subscriberId);
    if (!package) {
        cout << "У абонента нет пакета услуг." << endl;

        cout << "\nСоздать пакет услуг?" << endl;
        cout << "1. Да" << endl;
        cout << "2. Нет" << endl;
        int choice = inputInt("Выберите: ", 1, 2);

        if (choice == 1) {
            Tariff* tariff = dataManager.getTariffById(subscriber->getTariffId());
            if (tariff) {
                dataManager.updateServicePackage(
                    subscriberId,
                    tariff->getMinutesIncluded(),
                    tariff->getSmsIncluded(),
                    tariff->getDataIncluded()
                );
                cout << "Пакет услуг создан." << endl;
            }
        }
        pause();
        return;
    }

    cout << "\nТЕКУЩИЙ ПАКЕТ УСЛУГ:" << endl;
    cout << "Остаток минут: " << package->getRemainingMinutes() << endl;
    cout << "Остаток SMS: " << package->getRemainingSMS() << endl;
    cout << "Остаток данных: " << package->getRemainingData() << " ГБ" << endl;
    cout << "Последнее обновление: " << package->getLastUpdate() << endl;

    vector<string> options = {
        "Добавить минуты",
        "Добавить SMS",
        "Добавить данные",
        "Обновить весь пакет",
        "Назад"
    };

    printMenu(options);

    int choice = inputInt("", 0, 4);

    if (choice == 0 || choice == 4) return;

    switch (choice) {
    case 1: {
        int minutes = inputInt("Количество минут для добавления: ", 1, 10000);
        int newMinutes = package->getRemainingMinutes() + minutes;
        dataManager.updateServicePackage(
            subscriberId,
            newMinutes,
            package->getRemainingSMS(),
            package->getRemainingData()
        );
        cout << "Минуты добавлены. Новый остаток: " << newMinutes << endl;
        break;
    }
    case 2: {
        int sms = inputInt("Количество SMS для добавления: ", 1, 10000);
        int newSMS = package->getRemainingSMS() + sms;
        dataManager.updateServicePackage(
            subscriberId,
            package->getRemainingMinutes(),
            newSMS,
            package->getRemainingData()
        );
        cout << "SMS добавлены. Новый остаток: " << newSMS << endl;
        break;
    }
    case 3: {
        double data = inputDouble("Количество данных для добавления (ГБ): ", 0.1, 1000);
        double newData = package->getRemainingData() + data;
        dataManager.updateServicePackage(
            subscriberId,
            package->getRemainingMinutes(),
            package->getRemainingSMS(),
            newData
        );
        cout << "Данные добавлены. Новый остаток: " << newData << " ГБ" << endl;
        break;
    }
    case 4: {
        Tariff* tariff = dataManager.getTariffById(subscriber->getTariffId());
        if (tariff) {
            dataManager.updateServicePackage(
                subscriberId,
                tariff->getMinutesIncluded(),
                tariff->getSmsIncluded(),
                tariff->getDataIncluded()
            );
            cout << "Пакет услуг обновлен до базового тарифа." << endl;
        }
        break;
    }
    }

    pause();
}

void ConsoleUI::viewSubscriberInfo() {
    printHeader("ПРОСМОТР ИНФОРМАЦИИ ОБ АБОНЕНТЕ");

    cout << "1. Поиск по ID" << endl;
    cout << "2. Поиск по телефону" << endl;
    cout << "3. Поиск по имени" << endl;
    cout << "4. Назад" << endl;

    int choice = inputInt("\nВыберите способ поиска: ", 1, 4);

    if (choice == 4) return;

    Subscriber* subscriber = nullptr;

    switch (choice) {
    case 1: {
        int subscriberId = inputInt("Введите ID абонента: ", 1, 10000);
        subscriber = dataManager.getSubscriberById(subscriberId);
        break;
    }
    case 2: {
        string phone = inputPhoneNumber("Введите номер телефона: ");
        subscriber = dataManager.getSubscriberByPhone(phone);
        break;
    }
    case 3: {
        string name = inputString("Введите имя или фамилию: ", 50);
        auto results = dataManager.searchSubscribersByName(name);

        if (results.empty()) {
            cout << "Абоненты не найдены." << endl;
            pause();
            return;
        }

        cout << "\nНАЙДЕННЫЕ АБОНЕНТЫ:" << endl;
        for (size_t i = 0; i < results.size(); i++) {
            cout << (i + 1) << ". " << results[i]->getFullName()
                << " (" << results[i]->getPhoneNumber() << ")" << endl;
        }

        int maxSelection = static_cast<int>(results.size());
        int selection = inputInt("\nВыберите абонента: ", 1, maxSelection);
        subscriber = results[selection - 1];
        break;
    }
    }

    if (subscriber) {
        displaySubscriberInfo(subscriber->getId());
    }
    else {
        cout << "Абонент не найден." << endl;
    }

    pause();
}

void ConsoleUI::changeSubscriberTariff() {
    printHeader("СМЕНА ТАРИФА АБОНЕНТА");

    int subscriberId = inputInt("ID абонента: ", 1, 10000);

    Subscriber* subscriber = dataManager.getSubscriberById(subscriberId);
    if (!subscriber) {
        cout << "Абонент с ID " << subscriberId << " не найден." << endl;
        pause();
        return;
    }

    if (subscriber->isBlocked()) {
        cout << "Абонент заблокирован. Сначала разблокируйте его." << endl;
        pause();
        return;
    }

    cout << "\nТЕКУЩИЙ ТАРИФ:" << endl;
    Tariff* currentTariff = dataManager.getTariffById(subscriber->getTariffId());
    if (currentTariff) {
        cout << "ID: " << currentTariff->getId() << endl;
        cout << "Название: " << currentTariff->getName() << endl;
        cout << "Ежемесячная плата: " << currentTariff->getMonthlyFee() << " руб." << endl;
    }

    cout << "\nДОСТУПНЫЕ ТАРИФЫ:" << endl;
    auto availableTariffs = dataManager.getAvailableTariffs();
    for (const auto& tariff : availableTariffs) {
        if (tariff->getId() != subscriber->getTariffId()) {
            cout << tariff->getId() << ". " << tariff->getName()
                << " (" << tariff->getMonthlyFee() << " руб./мес.)" << endl;
        }
    }

    if (availableTariffs.size() <= 1) {
        cout << "Нет других доступных тарифов." << endl;
        pause();
        return;
    }

    int newTariffId = inputInt("\nВведите ID нового тарифа: ", 1, 10000);

    // Проверяем, что выбран другой тариф
    if (newTariffId == subscriber->getTariffId()) {
        cout << "Выбран текущий тариф." << endl;
        pause();
        return;
    }

    cout << "\nВы уверены, что хотите сменить тариф?" << endl;
    cout << "1. Да" << endl;
    cout << "2. Нет" << endl;
    int confirm = inputInt("Выберите: ", 1, 2);

    if (confirm == 1) {
        if (dataManager.changeTariff(subscriberId, newTariffId)) {
            cout << "\n✅ Тариф успешно изменен!" << endl;

            // Обновляем информацию
            subscriber = dataManager.getSubscriberById(subscriberId);
            Tariff* newTariff = dataManager.getTariffById(newTariffId);

            if (subscriber && newTariff) {
                cout << "Новый тариф: " << newTariff->getName() << endl;
                cout << "Новая ежемесячная плата: " << newTariff->getMonthlyFee() << " руб." << endl;
            }
        }
        else {
            cout << "\n❌ Ошибка смены тарифа." << endl;
        }
    }

    pause();
}

void ConsoleUI::blockUnblockSubscriber() {
    printHeader("БЛОКИРОВКА/РАЗБЛОКИРОВКА АБОНЕНТА");

    int subscriberId = inputInt("ID абонента: ", 1, 10000);

    Subscriber* subscriber = dataManager.getSubscriberById(subscriberId);
    if (!subscriber) {
        cout << "Абонент с ID " << subscriberId << " не найден." << endl;
        pause();
        return;
    }

    cout << "Абонент: " << subscriber->getFullName() << endl;
    cout << "Текущий статус: ";
    if (subscriber->isBlocked()) {
        cout << "ЗАБЛОКИРОВАН" << endl;
    }
    else {
        cout << "АКТИВЕН" << endl;
    }
    cout << "Баланс: " << subscriber->getBalance() << " руб." << endl;

    cout << "\nВыберите действие:" << endl;
    if (subscriber->isBlocked()) {
        cout << "1. Разблокировать абонента" << endl;
    }
    else {
        cout << "1. Заблокировать абонента" << endl;
        cout << "2. Расторгнуть договор" << endl;
    }
    cout << "0. Отмена" << endl;

    int choice = inputInt("\nВыберите действие: ", 0, 2);

    if (choice == 0) return;

    bool success = false;
    string action;

    switch (choice) {
    case 1:
        if (subscriber->isBlocked()) {
            success = dataManager.unblockSubscriber(subscriberId);
            action = "разблокирован";
        }
        else {
            success = dataManager.blockSubscriber(subscriberId);
            action = "заблокирован";
        }
        break;
    case 2:
        success = dataManager.terminateSubscriber(subscriberId);
        action = "расторгнут";
        break;
    }

    if (success) {
        cout << "\n✅ Абонент успешно " << action << "!" << endl;
    }
    else {
        cout << "\n❌ Ошибка выполнения операции." << endl;
    }

    pause();
}

// Реализация методов абонента
void ConsoleUI::viewBalance() {
    SubscriberUser* subUser = dynamic_cast<SubscriberUser*>(currentUser);
    if (!subUser) return;

    Subscriber* subscriber = dataManager.getSubscriberById(subUser->getSubscriberId());
    if (!subscriber) return;

    printHeader("БАЛАНС");

    cout << "Текущий баланс: " << subscriber->getBalance() << " руб." << endl;

    // Показываем последние платежи
    auto payments = dataManager.getPaymentsBySubscriber(subscriber->getId());
    if (!payments.empty()) {
        cout << "\nПОСЛЕДНИЕ ПЛАТЕЖИ:" << endl;
        cout << left << setw(20) << "Дата"
            << setw(15) << "Сумма"
            << setw(15) << "Тип оплаты" << endl;
        cout << string(50, '-') << endl;

        // Используем прямое сравнение вместо min для избежания конфликта с макросом
        size_t count = payments.size();
        if (count > 5) {
            count = 5;
        }

        for (size_t i = 0; i < count; i++) {
            cout << left << setw(20) << payments[i]->getDateTime().substr(0, 16)
                << setw(15) << fixed << setprecision(2) << payments[i]->getAmount();

            switch (payments[i]->getType()) {
            case PaymentType::CASH: cout << setw(15) << "Наличные"; break;
            case PaymentType::BANK_CARD: cout << setw(15) << "Банковская карта"; break;
            case PaymentType::E_WALLET: cout << setw(15) << "Электронный кошелек"; break;
            case PaymentType::DIRECT_DEBIT: cout << setw(15) << "Прямое дебетование"; break;
            }
            cout << endl;
        }
    }

    pause();
}

void ConsoleUI::viewTariff() {
    SubscriberUser* subUser = dynamic_cast<SubscriberUser*>(currentUser);
    if (!subUser) return;

    Subscriber* subscriber = dataManager.getSubscriberById(subUser->getSubscriberId());
    if (!subscriber) return;

    Tariff* tariff = dataManager.getTariffById(subscriber->getTariffId());
    if (!tariff) {
        cout << "Информация о тарифе недоступна." << endl;
        pause();
        return;
    }

    printHeader("ТАРИФ");

    tariff->display();
    pause();
}

void ConsoleUI::viewPaymentHistory() {
    SubscriberUser* subUser = dynamic_cast<SubscriberUser*>(currentUser);
    if (!subUser) return;

    Subscriber* subscriber = dataManager.getSubscriberById(subUser->getSubscriberId());
    if (!subscriber) return;

    auto payments = dataManager.getPaymentsBySubscriber(subscriber->getId());

    printHeader("ИСТОРИЯ ПЛАТЕЖЕЙ");

    if (payments.empty()) {
        cout << "История платежей пуста." << endl;
    }
    else {
        cout << left << setw(5) << "ID"
            << setw(20) << "Дата/время"
            << setw(15) << "Сумма"
            << setw(20) << "Тип оплаты" << endl;
        cout << string(60, '-') << endl;

        for (const auto& payment : payments) {
            cout << left << setw(5) << payment->getId()
                << setw(20) << payment->getDateTime()
                << setw(15) << fixed << setprecision(2) << payment->getAmount();

            switch (payment->getType()) {
            case PaymentType::CASH: cout << setw(20) << "Наличные"; break;
            case PaymentType::BANK_CARD: cout << setw(20) << "Банковская карта"; break;
            case PaymentType::E_WALLET: cout << setw(20) << "Электронный кошелек"; break;
            case PaymentType::DIRECT_DEBIT: cout << setw(20) << "Прямое дебетование"; break;
            }
            cout << endl;
        }

        double total = dataManager.getTotalPaymentsBySubscriber(subscriber->getId());
        cout << "\nВсего пополнено: " << total << " руб." << endl;
    }

    pause();
}

void ConsoleUI::topUpBalance() {
    SubscriberUser* subUser = dynamic_cast<SubscriberUser*>(currentUser);
    if (!subUser) return;

    Subscriber* subscriber = dataManager.getSubscriberById(subUser->getSubscriberId());
    if (!subscriber) return;

    printHeader("ПОПОЛНЕНИЕ СЧЕТА");

    cout << "Текущий баланс: " << subscriber->getBalance() << " руб." << endl;

    double amount = inputDouble("\nСумма пополнения (руб.): ", 10, 100000);

    cout << "\nТип оплаты:" << endl;
    cout << "1. Банковская карта" << endl;
    cout << "2. Электронный кошелек" << endl;
    int typeChoice = inputInt("Выберите тип: ", 1, 2);

    PaymentType type = (typeChoice == 1) ? PaymentType::BANK_CARD : PaymentType::E_WALLET;

    PaymentData paymentData;
    paymentData.subscriberId = subscriber->getId();
    paymentData.amount = amount;
    paymentData.type = type;

    Payment* payment = dataManager.createPayment(paymentData);
    if (payment) {
        cout << "\n✅ Счет успешно пополнен!" << endl;
        cout << "Новый баланс: " << subscriber->getBalance() << " руб." << endl;

        // Если абонент был заблокирован и баланс стал положительным, разблокируем
        if (subscriber->isBlocked() && subscriber->getBalance() > 0) {
            dataManager.unblockSubscriber(subscriber->getId());
            cout << "Ваш номер разблокирован." << endl;
        }
    }
    else {
        cout << "\n❌ Ошибка пополнения счета." << endl;
    }

    pause();
}

void ConsoleUI::viewServiceUsage() {
    SubscriberUser* subUser = dynamic_cast<SubscriberUser*>(currentUser);
    if (!subUser) return;

    Subscriber* subscriber = dataManager.getSubscriberById(subUser->getSubscriberId());
    if (!subscriber) return;

    ServicePackage* package = dataManager.getServicePackage(subscriber->getId());
    Tariff* tariff = dataManager.getTariffById(subscriber->getTariffId());

    printHeader("ИСПОЛЬЗОВАННЫЕ УСЛУГИ");

    if (package && tariff) {
        cout << "ТАРИФ: " << tariff->getName() << endl;
        cout << "\nВКЛЮЧЕНО В ПАКЕТ:" << endl;
        cout << "Минуты: " << tariff->getMinutesIncluded() << " мин." << endl;
        cout << "SMS: " << tariff->getSmsIncluded() << " шт." << endl;
        cout << "Интернет: " << tariff->getDataIncluded() << " ГБ" << endl;

        cout << "\nОСТАТОК В ПАКЕТЕ:" << endl;
        cout << "Минуты: " << package->getRemainingMinutes() << " мин." << endl;
        cout << "SMS: " << package->getRemainingSMS() << " шт." << endl;
        cout << "Интернет: " << package->getRemainingData() << " ГБ" << endl;

        cout << "\nИСПОЛЬЗОВАНО:" << endl;
        cout << "Минуты: " << (tariff->getMinutesIncluded() - package->getRemainingMinutes()) << " мин." << endl;
        cout << "SMS: " << (tariff->getSmsIncluded() - package->getRemainingSMS()) << " шт." << endl;
        cout << "Интернет: " << (tariff->getDataIncluded() - package->getRemainingData()) << " ГБ" << endl;

        cout << "\nСТОИМОСТЬ СВЕРХ ПАКЕТА:" << endl;
        cout << "Минута: " << tariff->getOverLimitMinuteCost() << " руб." << endl;
        cout << "SMS: " << tariff->getOverLimitSMSCost() << " руб." << endl;
        cout << "Интернет (за 1 МБ): " << tariff->getOverLimitDataCost() << " руб." << endl;
    }
    else {
        cout << "Информация об услугах недоступна." << endl;
    }

    pause();
}

void ConsoleUI::viewInvoices() {
    SubscriberUser* subUser = dynamic_cast<SubscriberUser*>(currentUser);
    if (!subUser) return;

    printHeader("МОИ СЧЕТА");

    // В реальной системе здесь бы использовался BillingManager
    // Для демонстрации просто покажем информацию

    cout << "Функция просмотра счетов в разработке..." << endl;
    cout << "В ближайшее время вы сможете просматривать и оплачивать счета онлайн." << endl;

    pause();
}

void ConsoleUI::changePassword() {
    printHeader("СМЕНА ПАРОЛЯ");

    cout << "Функция смены пароля в разработке..." << endl;
    cout << "Обратитесь к оператору для сменя пароля." << endl;

    pause();
}

// Вспомогательные методы
void ConsoleUI::displaySubscriberInfo(int subscriberId) {
    Subscriber* subscriber = dataManager.getSubscriberById(subscriberId);
    if (!subscriber) {
        cout << "Абонент не найден." << endl;
        return;
    }

    subscriber->display();

    // Дополнительная информация
    Tariff* tariff = dataManager.getTariffById(subscriber->getTariffId());
    if (tariff) {
        cout << "\nТАРИФ: " << tariff->getName() << endl;
    }

    auto payments = dataManager.getPaymentsBySubscriber(subscriberId);
    if (!payments.empty()) {
        cout << "\nПОСЛЕДНИЕ 3 ПЛАТЕЖА:" << endl;
        // Используем прямое сравнение вместо min
        size_t count = payments.size();
        if (count > 3) {
            count = 3;
        }

        for (size_t i = 0; i < count; i++) {
            cout << "  " << payments[i]->getDateTime() << " - "
                << payments[i]->getAmount() << " руб." << endl;
        }
    }
}

void ConsoleUI::displayTariffInfo(int tariffId) {
    Tariff* tariff = dataManager.getTariffById(tariffId);
    if (tariff) {
        tariff->display();
    }
}

void ConsoleUI::displayUserInfo(int userId) {
    User* user = dataManager.getUserById(userId);
    if (user) {
        cout << "ID: " << user->getId() << endl;
        cout << "Логин: " << user->getLogin() << endl;
        cout << "Роль: ";
        switch (user->getRole()) {
        case UserRole::ADMINISTRATOR: cout << "Администратор"; break;
        case UserRole::OPERATOR: cout << "Оператор"; break;
        case UserRole::SUBSCRIBER_USER: cout << "Абонент"; break;
        }
        cout << endl;
    }
}

void ConsoleUI::run() {
    showWelcomeScreen();
    showLoginScreen();
}

void ConsoleUI::testAllFeatures() {
    printHeader("ТЕСТИРОВАНИЕ ВСЕХ ФУНКЦИЙ");

    cout << "Этот режим предназначен для тестирования всех функций системы." << endl;
    cout << "Будет создано несколько тестовых пользователей и абонентов." << endl;

    cout << "\nВыберите действие:" << endl;
    cout << "1. Создать тестовые данные" << endl;
    cout << "2. Запустить тест биллинга" << endl;
    cout << "3. Протестировать все модули" << endl;
    cout << "0. Назад" << endl;

    int choice = inputInt("\nВыберите: ", 0, 3);

    switch (choice) {
    case 1:
        dataManager.populateTestData();
        cout << "Тестовые данные созданы." << endl;
        break;
    case 2:
        billingManager.runBillingCycleTest();
        break;
    case 3:
        cout << "Полное тестирование системы..." << endl;
        // Здесь можно добавить более комплексное тестирование
        break;
    }

    pause();
}
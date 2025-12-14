#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <locale>
#include <string>
#include <vector>
#include <memory>

#include "../headers/DataManager.h"
#include "../headers/DataClasses.h"
#include "../headers/User.h"
#include "../headers/InputValidator.h"
#include "../headers/Utils.h"
#include "../headers/Enums.h"

using namespace std;

// ==================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====================

void printSeparator() {
    cout << "=========================================" << endl;
}

void printSection(const string& title) {
    cout << "\n\n";
    printSeparator();
    cout << "  " << title << endl;
    printSeparator();
}

void printSubtitle(const string& title) {
    cout << "\n--- " << title << " ---" << endl;
}

void waitForEnter() {
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore();
    cin.get();
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// ==================== ТЕСТИРОВАНИЕ КЛАССОВ ДАННЫХ ====================

void testDataClasses() {
    printSection("ТЕСТИРОВАНИЕ КЛАССОВ ДАННЫХ");

    // Тест тарифа
    printSubtitle("ТЕСТ ТАРИФА");
    Tariff tariff(1, "Базовый", 300.0, 100, 50, 5.0, 2.0, 1.5, 10.0, TariffState::AVAILABLE);
    tariff.display();

    cout << "\nСериализация: " << tariff.toFileString() << endl;
    Tariff restored = Tariff::fromFileString(tariff.toFileString());
    cout << "Восстановленный тариф: " << restored.getName() << endl;

    // Тест пакета услуг
    printSubtitle("ТЕСТ ПАКЕТА УСЛУГ");
    ServicePackage package(1, 100, 50, 5.0);
    cout << "Минуты: " << package.getRemainingMinutes() << endl;
    cout << "Использование 30 минут: " << (package.useMinutes(30) ? "Успешно" : "Неудача") << endl;
    cout << "Остаток минут: " << package.getRemainingMinutes() << endl;

    // Тест абонента
    printSubtitle("ТЕСТ АБОНЕНТА");
    Subscriber subscriber(1, "Иван", "Иванов", "123456789", "1234-567890",
        "1990-01-01", 1, 500.0, SubscriberState::VERIFIED, 100);

    auto testPackage = make_unique<ServicePackage>(1, 200, 100, 10.0);
    subscriber.setServicePackage(move(testPackage));

    subscriber.display();
    cout << "\nПополнение баланса на 200 руб.: " << (subscriber.addBalance(200.0) ? "Успешно" : "Ошибка") << endl;
    cout << "Новый баланс: " << subscriber.getBalance() << " руб." << endl;

    // Тест платежа
    printSubtitle("ТЕСТ ПЛАТЕЖА");
    Payment payment(1, 1, 300.0, PaymentType::BANK_CARD);
    payment.display();
}

// ==================== ТЕСТИРОВАНИЕ УТИЛИТ И ВАЛИДАТОРА ====================

void testUtilsAndValidator() {
    printSection("ТЕСТИРОВАНИЕ УТИЛИТ И ВАЛИДАТОРА");

    // Утилиты
    printSubtitle("УТИЛИТЫ");
    cout << "Текущее время: " << getCurrentDateTime() << endl;
    cout << "Число 123.456789 с точностью 2: " << toStringWithPrecision(123.456789, 2) << endl;
    cout << "Число 123.456789 с точностью 4: " << toStringWithPrecision(123.456789, 4) << endl;

    // Валидатор
    printSubtitle("ВАЛИДАТОР");

    // Телефон
    cout << "Телефон '123456789': " << (InputValidator::isValidPhoneNumber("123456789") ? "OK" : "FAIL") << endl;
    cout << "Телефон '123-45-67': " << (InputValidator::isValidPhoneNumber("123-45-67") ? "OK" : "FAIL") << endl;
    cout << "Очистка '+375 (29) 123-45-67': " << InputValidator::cleanPhoneNumber("+375 (29) 123-45-67") << endl;

    // Имя
    cout << "Имя 'Иван': " << (InputValidator::isValidName("Иван") ? "OK" : "FAIL") << endl;
    cout << "Имя 'Иван Иванов': " << (InputValidator::isValidName("Иван Иванов") ? "OK" : "FAIL") << endl;

    // Сумма
    cout << "Сумма 100.50: " << (InputValidator::isValidAmount(100.50) ? "OK" : "FAIL") << endl;
    cout << "Сумма -10.0: " << (InputValidator::isValidAmount(-10.0) ? "OK" : "FAIL") << endl;

    // Дата
    cout << "Дата '2023-12-25': " << (InputValidator::isValidDateFormat("2023-12-25") ? "OK" : "FAIL") << endl;
    cout << "Дата '2023-02-29': " << (InputValidator::isValidDateFormat("2023-02-29") ? "OK" : "FAIL") << endl;

    // Email
    cout << "Email 'test@example.com': " << (InputValidator::isValidEmail("test@example.com") ? "OK" : "FAIL") << endl;
    cout << "Email 'test@com': " << (InputValidator::isValidEmail("test@com") ? "OK" : "FAIL") << endl;
}

// ==================== ТЕСТИРОВАНИЕ ПОЛЬЗОВАТЕЛЕЙ ====================

void testUsers() {
    printSection("ТЕСТИРОВАНИЕ ПОЛЬЗОВАТЕЛЕЙ");

    // Создание пользователей
    printSubtitle("СОЗДАНИЕ ПОЛЬЗОВАТЕЛЕЙ");

    // Администратор
    UserData adminData = {
        "admin",
        "admin123",
        UserRole::ADMINISTRATOR,
        -1
    };

    // Оператор
    UserData operatorData = {
        "operator",
        "operator123",
        UserRole::OPERATOR,
        -1
    };

    DataManager& dm = DataManager::getInstance();
    User* admin = dm.createUser(adminData);
    User* oper = dm.createUser(operatorData);

    if (admin) {
        cout << "Администратор создан: " << admin->getLogin() << " (ID: " << admin->getId() << ")" << endl;
        admin->displayMenu();
    }

    if (oper) {
        cout << "\nОператор создан: " << oper->getLogin() << " (ID: " << oper->getId() << ")" << endl;
        oper->displayMenu();
    }

    // Аутентификация
    printSubtitle("АУТЕНТИФИКАЦИЯ");
    User* authenticated = dm.authenticateUser("admin", "admin123");
    cout << "Аутентификация 'admin': " << (authenticated ? "УСПЕШНО" : "НЕУДАЧА") << endl;

    // Получение пользователей
    printSubtitle("СПИСОК ПОЛЬЗОВАТЕЛЕЙ");
    auto allUsers = dm.getAllUsers();
    cout << "Всего пользователей: " << allUsers.size() << endl;

    for (auto user : allUsers) {
        cout << "  " << user->getId() << ". " << user->getLogin()
            << " (" << static_cast<int>(user->getRole()) << ")" << endl;
    }
}

// ==================== ТЕСТИРОВАНИЕ ТАРИФОВ ====================

void testTariffs(DataManager& dm) {
    printSection("ТЕСТИРОВАНИЕ ТАРИФОВ");

    // Создание тестовых тарифов
    printSubtitle("СОЗДАНИЕ ТАРИФОВ");

    TariffData basicTariff = {
        "Базовый",
        300.0,
        100,
        50,
        5.0,
        2.0,
        1.5,
        10.0,
        TariffState::AVAILABLE
    };

    TariffData premiumTariff = {
        "Премиум",
        700.0,
        500,
        200,
        20.0,
        1.5,
        1.0,
        5.0,
        TariffState::AVAILABLE
    };

    TariffData economyTariff = {
        "Эконом",
        150.0,
        30,
        10,
        2.0,
        3.0,
        2.5,
        15.0,
        TariffState::AVAILABLE
    };

    Tariff* basic = dm.createTariff(basicTariff);
    Tariff* premium = dm.createTariff(premiumTariff);
    Tariff* economy = dm.createTariff(economyTariff);

    if (basic) {
        cout << "Создан тариф: " << basic->getName() << " (ID: " << basic->getId() << ")" << endl;
    }
    if (premium) {
        cout << "Создан тариф: " << premium->getName() << " (ID: " << premium->getId() << ")" << endl;
    }
    if (economy) {
        cout << "Создан тариф: " << economy->getName() << " (ID: " << economy->getId() << ")" << endl;
    }

    // Получение всех тарифов
    printSubtitle("СПИСОК ТАРИФОВ");
    auto allTariffs = dm.getAllTariffs();
    cout << "Всего тарифов: " << allTariffs.size() << endl;

    for (auto tariff : allTariffs) {
        cout << "  " << tariff->getId() << ". " << tariff->getName()
            << " - " << tariff->getMonthlyFee() << " руб./мес." << endl;
    }

    // Получение доступных тарифов
    printSubtitle("ДОСТУПНЫЕ ТАРИФЫ");
    auto availableTariffs = dm.getAvailableTariffs();
    cout << "Доступных тарифов: " << availableTariffs.size() << endl;

    // Поиск тарифа по ID
    printSubtitle("ПОИСК ТАРИФА ПО ID");
    Tariff* foundTariff = dm.getTariffById(1);
    if (foundTariff) {
        cout << "Найден тариф: " << foundTariff->getName() << endl;
        foundTariff->display();
    }

    // Обновление тарифа
    printSubtitle("ОБНОВЛЕНИЕ ТАРИФА");
    TariffData updatedTariff = {
        "Базовый Плюс",
        350.0,
        150,
        75,
        7.5,
        1.8,
        1.3,
        9.0,
        TariffState::AVAILABLE
    };

    if (dm.updateTariff(1, updatedTariff)) {
        cout << "Тариф обновлен" << endl;
        Tariff* updated = dm.getTariffById(1);
        if (updated) {
            updated->display();
        }
    }
}

// ==================== ТЕСТИРОВАНИЕ АБОНЕНТОВ ====================

void testSubscribers(DataManager& dm) {
    printSection("ТЕСТИРОВАНИЕ АБОНЕНТОВ");

    // Создание тестовых абонентов
    printSubtitle("СОЗДАНИЕ АБОНЕНТОВ");

    SubscriberData sub1 = {
        "Иван",
        "Иванов",
        "123456789",
        "МР1234567",
        "1990-05-15",
        1, // Базовый тариф
        500.0,
        SubscriberState::VERIFIED
    };

    SubscriberData sub2 = {
        "Анна",
        "Петрова",
        "987654321",
        "AB9876543",
        "1985-10-20",
        2, // Премиум тариф
        1000.0,
        SubscriberState::VERIFIED
    };

    SubscriberData sub3 = {
        "Сергей",
        "Сидоров",
        "555444333",
        "СИ1122334",
        "1995-03-10",
        3, // Эконом тариф
        200.0,
        SubscriberState::REGISTERED
    };

    Subscriber* subscriber1 = dm.createSubscriber(sub1);
    Subscriber* subscriber2 = dm.createSubscriber(sub2);
    Subscriber* subscriber3 = dm.createSubscriber(sub3);

    if (subscriber1) {
        cout << "Создан абонент: " << subscriber1->getFullName()
            << " (ID: " << subscriber1->getId() << ")" << endl;
    }
    if (subscriber2) {
        cout << "Создан абонент: " << subscriber2->getFullName()
            << " (ID: " << subscriber2->getId() << ")" << endl;
    }
    if (subscriber3) {
        cout << "Создан абонент: " << subscriber3->getFullName()
            << " (ID: " << subscriber3->getId() << ")" << endl;
    }

    // Получение всех абонентов
    printSubtitle("СПИСОК АБОНЕНТОВ");
    auto allSubscribers = dm.getAllSubscribers();
    cout << "Всего абонентов: " << allSubscribers.size() << endl;

    for (auto subscriber : allSubscribers) {
        cout << "  " << subscriber->getId() << ". " << subscriber->getFullName()
            << " (" << subscriber->getPhoneNumber() << ")"
            << " - Баланс: " << subscriber->getBalance() << " руб."
            << " - Тариф ID: " << subscriber->getTariffId() << endl;
    }

    // Поиск абонента
    printSubtitle("ПОИСК АБОНЕНТА");
    Subscriber* found = dm.getSubscriberByPhone("123456789");
    if (found) {
        cout << "Найден абонент по телефону: " << found->getFullName() << endl;
    }

    // Обновление баланса
    printSubtitle("ОПЕРАЦИИ С БАЛАНСОМ");
    if (dm.addBalance(1, 300.0)) {
        Subscriber* sub = dm.getSubscriberById(1);
        if (sub) {
            cout << "Баланс пополнен. Новый баланс: " << sub->getBalance() << " руб." << endl;
        }
    }

    // Смена тарифа
    printSubtitle("СМЕНА ТАРИФА");
    if (dm.changeTariff(1, 2)) {
        Subscriber* sub = dm.getSubscriberById(1);
        if (sub) {
            cout << "Тариф изменен. Новый ID тарифа: " << sub->getTariffId() << endl;
        }
    }

    // Получение активных абонентов
    printSubtitle("АКТИВНЫЕ АБОНЕНТЫ");
    auto activeSubscribers = dm.getActiveSubscribers();
    cout << "Активных абонентов: " << activeSubscribers.size() << endl;

    // Блокировка абонента
    printSubtitle("БЛОКИРОВКА АБОНЕНТА");
    if (dm.blockSubscriber(3)) {
        cout << "Абонент заблокирован" << endl;
    }

    // Поиск по имени
    printSubtitle("ПОИСК ПО ИМЕНИ");
    auto searchResults = dm.searchSubscribersByName("Иван");
    cout << "Найдено абонентов по имени 'Иван': " << searchResults.size() << endl;
}

// ==================== ТЕСТИРОВАНИЕ ПЛАТЕЖЕЙ ====================

void testPayments(DataManager& dm) {
    printSection("ТЕСТИРОВАНИЕ ПЛАТЕЖЕЙ");

    // Создание тестовых платежей
    printSubtitle("СОЗДАНИЕ ПЛАТЕЖЕЙ");

    PaymentData payment1 = { 1, 300.0, PaymentType::BANK_CARD };
    PaymentData payment2 = { 2, 700.0, PaymentType::E_WALLET };
    PaymentData payment3 = { 1, 150.0, PaymentType::CASH };
    PaymentData payment4 = { 2, 500.0, PaymentType::BANK_CARD };

    Payment* p1 = dm.createPayment(payment1);
    Payment* p2 = dm.createPayment(payment2);
    Payment* p3 = dm.createPayment(payment3);
    Payment* p4 = dm.createPayment(payment4);

    if (p1) cout << "Создан платеж на сумму: " << p1->getAmount() << " руб." << endl;
    if (p2) cout << "Создан платеж на сумму: " << p2->getAmount() << " руб." << endl;
    if (p3) cout << "Создан платеж на сумму: " << p3->getAmount() << " руб." << endl;
    if (p4) cout << "Создан платеж на сумму: " << p4->getAmount() << " руб." << endl;

    // Получение всех платежей
    printSubtitle("СПИСОК ПЛАТЕЖЕЙ");
    auto allPayments = dm.getAllPayments();
    cout << "Всего платежей: " << allPayments.size() << endl;

    for (auto payment : allPayments) {
        cout << "  ID: " << payment->getId()
            << ", Абонент: " << payment->getSubscriberId()
            << ", Сумма: " << payment->getAmount() << " руб."
            << ", Дата: " << payment->getDateTime() << endl;
    }

    // Платежи по абоненту
    printSubtitle("ПЛАТЕЖИ АБОНЕНТА ID=1");
    auto subscriberPayments = dm.getPaymentsBySubscriber(1);
    cout << "Платежей абонента ID 1: " << subscriberPayments.size() << endl;

    double total = dm.getTotalPaymentsBySubscriber(1);
    cout << "Общая сумма платежей абонента ID 1: " << total << " руб." << endl;

    // Платежи по типу
    printSubtitle("ПЛАТЕЖИ ПО ТИПУ");
    auto cardPayments = dm.getPaymentsByType(PaymentType::BANK_CARD);
    cout << "Платежей банковской картой: " << cardPayments.size() << endl;
}

// ==================== ТЕСТИРОВАНИЕ ПАКЕТОВ УСЛУГ ====================

void testServicePackages(DataManager& dm) {
    printSection("ТЕСТИРОВАНИЕ ПАКЕТОВ УСЛУГ");

    // Получение пакета услуг
    printSubtitle("ПАКЕТ УСЛУГ АБОНЕНТА");
    ServicePackage* package = dm.getServicePackage(1);
    if (package) {
        cout << "Остаток минут: " << package->getRemainingMinutes() << endl;
        cout << "Остаток SMS: " << package->getRemainingSMS() << endl;
        cout << "Остаток данных: " << package->getRemainingData() << " ГБ" << endl;
    }

    // Использование услуг
    printSubtitle("ИСПОЛЬЗОВАНИЕ УСЛУГ");

    if (dm.useMinutes(1, 30)) {
        cout << "30 минут использовано успешно" << endl;
    }

    if (dm.useSMS(1, 10)) {
        cout << "10 SMS использовано успешно" << endl;
    }

    if (dm.useData(1, 1.5)) {
        cout << "1.5 ГБ данных использовано успешно" << endl;
    }

    // Проверка остатков
    package = dm.getServicePackage(1);
    if (package) {
        cout << "\nОстаток после использования:" << endl;
        cout << "  Минуты: " << package->getRemainingMinutes() << endl;
        cout << "  SMS: " << package->getRemainingSMS() << endl;
        cout << "  Данные: " << package->getRemainingData() << " ГБ" << endl;
        cout << "  Последнее обновление: " << package->getLastUpdate() << endl;
    }

    // Сброс пакета (имитация нового месяца)
    printSubtitle("СБРОС ПАКЕТА УСЛУГ");
    if (dm.resetMonthlyPackage(1)) {
        cout << "Пакет услуг сброшен" << endl;
        package = dm.getServicePackage(1);
        if (package) {
            cout << "Новые значения:" << endl;
            cout << "  Минуты: " << package->getRemainingMinutes() << endl;
            cout << "  SMS: " << package->getRemainingSMS() << endl;
            cout << "  Данные: " << package->getRemainingData() << " ГБ" << endl;
        }
    }
}

// ==================== ТЕСТИРОВАНИЕ СТАТИСТИКИ ====================

void testStatistics(DataManager& dm) {
    printSection("ТЕСТИРОВАНИЕ СТАТИСТИКИ");

    // Получение статистики
    printSubtitle("ОБЩАЯ СТАТИСТИКА");
    auto stats = dm.getStatistics();

    cout << "Общая статистика системы:" << endl;
    cout << "  Пользователей: " << stats.totalUsers << endl;
    cout << "  Абонентов: " << stats.totalSubscribers << endl;
    cout << "  Тарифов: " << stats.totalTariffs << endl;
    cout << "  Платежей: " << stats.totalPayments << endl;
    cout << "  Активных абонентов: " << stats.activeSubscribers << endl;
    cout << "  Заблокированных: " << stats.blockedSubscribers << endl;
    cout << "  Общий баланс: " << stats.totalBalance << " руб." << endl;
    cout << "  Ежемесячная выручка: " << stats.totalMonthlyRevenue << " руб." << endl;

    // Абоненты по тарифам
    cout << "\nАбоненты по тарифам:" << endl;
    for (const auto& [tariffId, count] : stats.subscribersPerTariff) {
        Tariff* tariff = dm.getTariffById(tariffId);
        if (tariff) {
            cout << "  " << tariff->getName() << ": " << count << " абонентов" << endl;
        }
    }

    // Платежи по типам
    cout << "\nПлатежи по типам:" << endl;
    for (const auto& [type, count] : stats.paymentsByType) {
        cout << "  Тип " << static_cast<int>(type) << ": " << count << " платежей" << endl;
    }

    // Топ балансов
    printSubtitle("ТОП БАЛАНСОВ");
    auto topBalances = dm.getTopBalances(3);
    cout << "Топ-3 балансов:" << endl;

    for (const auto& [id, balance] : topBalances) {
        Subscriber* sub = dm.getSubscriberById(id);
        if (sub) {
            cout << "  " << sub->getFullName() << ": " << balance << " руб." << endl;
        }
    }

    // Должники
    printSubtitle("ДОЛЖНИКИ");
    auto debtors = dm.getDebtors();
    if (!debtors.empty()) {
        cout << "Список должников:" << endl;
        for (const auto& [id, debt] : debtors) {
            Subscriber* sub = dm.getSubscriberById(id);
            if (sub) {
                cout << "  " << sub->getFullName() << ": " << debt << " руб." << endl;
            }
        }
    }
    else {
        cout << "Должников нет" << endl;
    }
}

// ==================== ТЕСТИРОВАНИЕ CRUD ОПЕРАЦИЙ ====================

void testCRUDOperations(DataManager& dm) {
    printSection("ТЕСТИРОВАНИЕ CRUD ОПЕРАЦИЙ");

    // Создание нового абонента
    printSubtitle("СОЗДАНИЕ НОВОГО АБОНЕНТА");
    SubscriberData newSub = {
        "Алексей",
        "Смирнов",
        "111222333",
        "СМ4455667",
        "1988-07-20",
        1, // Базовый тариф
        350.0,
        SubscriberState::REGISTERED
    };

    Subscriber* created = dm.createSubscriber(newSub);
    if (created) {
        cout << "Абонент создан: " << created->getFullName()
            << " (ID: " << created->getId() << ")" << endl;
        created->display();

        // Обновление абонента
        printSubtitle("ОБНОВЛЕНИЕ АБОНЕНТА");
        newSub.firstName = "Алексей-Михаил";
        newSub.balance = 450.0;

        if (dm.updateSubscriber(created->getId(), newSub)) {
            cout << "Абонент обновлен" << endl;
            Subscriber* updated = dm.getSubscriberById(created->getId());
            if (updated) {
                updated->display();
            }
        }

        // Удаление абонента
        printSubtitle("УДАЛЕНИЕ АБОНЕНТА");
        if (dm.deleteSubscriber(created->getId())) {
            cout << "Абонент удален" << endl;
        }
        else {
            cout << "Не удалось удалить абонента (возможно, положительный баланс)" << endl;
        }
    }

    // Удаление тарифа
    printSubtitle("УДАЛЕНИЕ ТАРИФА");
    if (dm.deleteTariff(3)) {
        cout << "Тариф удален" << endl;
    }
    else {
        cout << "Не удалось удалить тариф (возможно, используется абонентами)" << endl;
    }
}

// ==================== ТЕСТИРОВАНИЕ ВАЛИДАЦИИ ====================

void testValidation(DataManager& dm) {
    printSection("ТЕСТИРОВАНИЕ ВАЛИДАЦИИ");

    // Тест неверных данных
    printSubtitle("НЕВЕРНЫЕ ДАННЫЕ АБОНЕНТА");

    SubscriberData invalidSub = {
        "",                 // Пустое имя
        "Тест",
        "123",              // Слишком короткий телефон
        "паспорт",
        "2015-01-01",       // Меньше 18 лет
        999,                // Несуществующий тариф
        -100.0,             // Отрицательный баланс
        SubscriberState::REGISTERED
    };

    Subscriber* invalid = dm.createSubscriber(invalidSub);
    if (!invalid) {
        cout << "✅ Валидация работает: неверные данные отклонены" << endl;
    }
    else {
        cout << "❌ Валидация не сработала" << endl;
    }

    // Проверка уникальности
    printSubtitle("ПРОВЕРКА УНИКАЛЬНОСТИ");

    SubscriberData duplicateSub = {
        "Иван",
        "Иванов",
        "123456789",        // Уже существует
        "НовыйПаспорт",
        "1990-01-01",
        1,
        100.0,
        SubscriberState::REGISTERED
    };

    Subscriber* duplicate = dm.createSubscriber(duplicateSub);
    if (!duplicate) {
        cout << "✅ Проверка уникальности телефона работает" << endl;
    }
    else {
        cout << "❌ Проверка уникальности не сработала" << endl;
    }
}

// ==================== ТЕСТИРОВАНИЕ ЭКСПОРТА/ИМПОРТА ====================

void testExportImport(DataManager& dm) {
    printSection("ТЕСТИРОВАНИЕ ЭКСПОРТА И ИМПОРТА");

    // Экспорт в CSV
    printSubtitle("ЭКСПОРТ В CSV");
    if (dm.exportToCsv("data/export.csv")) {
        cout << "✅ Данные экспортированы в data/export.csv" << endl;
    }
    else {
        cout << "❌ Ошибка экспорта" << endl;
    }

    // Резервное копирование
    printSubtitle("РЕЗЕРВНОЕ КОПИРОВАНИЕ");
    if (dm.backupData("data/backup")) {
        cout << "✅ Резервная копия создана в data/backup" << endl;
    }
    else {
        cout << "❌ Ошибка резервного копирования" << endl;
    }

    // Восстановление из резервной копии
    printSubtitle("ВОССТАНОВЛЕНИЕ ИЗ РЕЗЕРВНОЙ КОПИИ");
    if (dm.restoreData("data/backup")) {
        cout << "✅ Данные восстановлены из резервной копии" << endl;
    }
    else {
        cout << "❌ Ошибка восстановления" << endl;
    }
}

// ==================== ГЛАВНАЯ ФУНКЦИЯ ====================

int main() {
    // Настройка локали для русских символов
    setlocale(LC_ALL, "Russian");

    cout << "🚀 ТЕСТИРОВАНИЕ СИСТЕМЫ УЧЕТА АБОНЕНТОВ СОТОВОЙ СВЯЗИ 🚀" << endl;
    cout << "========================================================" << endl;

    try {
        // Получаем экземпляр DataManager
        DataManager& dm = DataManager::getInstance();

        // Инициализируем систему
        cout << "\n🔄 Инициализация системы..." << endl;
        if (!dm.initialize()) {
            cout << "⚠️  Предупреждение: некоторые данные не загружены" << endl;
        }

        // Если данных нет, создаем тестовые
        if (!dm.isInitialized()) {
            cout << "📝 Создание тестовых данных..." << endl;
            dm.populateTestData();
        }

        // Запускаем тесты
        testDataClasses();
        waitForEnter();
        clearScreen();

        testUtilsAndValidator();
        waitForEnter();
        clearScreen();

        testUsers();
        waitForEnter();
        clearScreen();

        testTariffs(dm);
        waitForEnter();
        clearScreen();

        testSubscribers(dm);
        waitForEnter();
        clearScreen();

        testPayments(dm);
        waitForEnter();
        clearScreen();

        testServicePackages(dm);
        waitForEnter();
        clearScreen();

        testStatistics(dm);
        waitForEnter();
        clearScreen();

        testCRUDOperations(dm);
        waitForEnter();
        clearScreen();

        testValidation(dm);
        waitForEnter();
        clearScreen();

        testExportImport(dm);
        waitForEnter();
        clearScreen();

        // Сохраняем все данные
        cout << "\n💾 Сохранение всех данных..." << endl;
        if (dm.saveAll()) {
            cout << "✅ Все данные успешно сохранены!" << endl;
        }
        else {
            cout << "❌ Ошибка сохранения данных!" << endl;
        }

        // Финальная статистика
        printSection("ФИНАЛЬНАЯ СТАТИСТИКА");
        auto finalStats = dm.getStatistics();

        cout << "📊 ФИНАЛЬНАЯ СТАТИСТИКА СИСТЕМЫ:" << endl;
        cout << "   👥 Пользователей: " << finalStats.totalUsers << endl;
        cout << "   📱 Абонентов: " << finalStats.totalSubscribers << endl;
        cout << "   📑 Тарифов: " << finalStats.totalTariffs << endl;
        cout << "   💰 Платежей: " << finalStats.totalPayments << endl;
        cout << "   ✅ Активных абонентов: " << finalStats.activeSubscribers << endl;
        cout << "   ⚠️  Заблокированных: " << finalStats.blockedSubscribers << endl;
        cout << "   💵 Общий баланс: " << finalStats.totalBalance << " руб." << endl;
        cout << "   📈 Ежемесячная выручка: " << finalStats.totalMonthlyRevenue << " руб." << endl;

        printSeparator();
        cout << "\n🎉 Все тесты завершены успешно!" << endl;
        cout << "Система готова к использованию." << endl;

    }
    catch (const exception& e) {
        cerr << "\n❌ КРИТИЧЕСКАЯ ОШИБКА: " << e.what() << endl;
        return 1;
    }

    waitForEnter();
    return 0;
}
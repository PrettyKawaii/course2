// ==================== РЕАЛИЗАЦИЯ МЕНЕДЖЕРА БИЛЛИНГА ====================
// Файл: BillingManager.cpp
// Проект: Система учета абонентов сотовой связи
// Назначение: Логика начислений, списаний и биллинга
// =======================================================================

#include "../headers/BillingManager.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <ctime>
#include <string>
#include <vector>
#include <map>

using namespace std;

#ifdef _WIN32
#define _CRT_SECURE_NO_WARNINGS
#endif

BillingManager::BillingManager(DataManager& dm) : dataManager(dm) {
    // Инициализация менеджера биллинга
}

int BillingManager::generateBillingRecordId() {
    static int nextId = 1;
    if (!billingRecords.empty()) {
        int maxId = 0;
        for (const auto& record : billingRecords) {
            if (record.id > maxId) maxId = record.id;
        }
        nextId = maxId + 1;
    }
    return nextId++;
}

int BillingManager::generateInvoiceId() {
    static int nextId = 1;
    if (!invoices.empty()) {
        int maxId = 0;
        for (const auto& invoice : invoices) {
            if (invoice.id > maxId) maxId = invoice.id;
        }
        nextId = maxId + 1;
    }
    return nextId++;
}

string BillingManager::getCurrentBillingPeriod() {
    time_t now = time(0);
    tm ltm;

#ifdef _WIN32
    localtime_s(&ltm, &now);
#else
    localtime_r(&now, &ltm);
#endif

    int year = 1900 + ltm.tm_year;
    int month = 1 + ltm.tm_mon;

    ostringstream oss;
    oss << year << "-" << setw(2) << setfill('0') << month;
    return oss.str();
}

string BillingManager::getNextBillingPeriod(const string& currentPeriod) {
    istringstream iss(currentPeriod);
    int year, month;
    char dash;

    if (!(iss >> year >> dash >> month)) {
        return "";
    }

    month++;
    if (month > 12) {
        month = 1;
        year++;
    }

    ostringstream oss;
    oss << year << "-" << setw(2) << setfill('0') << month;
    return oss.str();
}

bool BillingManager::isValidBillingPeriod(const string& period) {
    if (period.length() != 7) return false;
    if (period[4] != '-') return false;

    try {
        int year = stoi(period.substr(0, 4));
        int month = stoi(period.substr(5, 2));

        return (year >= 2020 && year <= 2100 && month >= 1 && month <= 12);
    }
    catch (...) {
        return false;
    }
}

int BillingManager::daysBetween(const string& date1, const string& date2) {
    // Упрощенная реализация (в реальной системе использовать библиотеку дат)
    // Формат даты: YYYY-MM-DD
    try {
        int year1 = stoi(date1.substr(0, 4));
        int month1 = stoi(date1.substr(5, 2));
        int day1 = stoi(date1.substr(8, 2));

        int year2 = stoi(date2.substr(0, 4));
        int month2 = stoi(date2.substr(5, 2));
        int day2 = stoi(date2.substr(8, 2));

        // Простой расчет дней (только для демонстрации)
        int days = (year2 - year1) * 365 + (month2 - month1) * 30 + (day2 - day1);
        return abs(days);
    }
    catch (...) {
        return 0;
    }
}

bool BillingManager::processMonthlyBilling(const string& period) {
    string billingPeriod = period.empty() ? getCurrentBillingPeriod() : period;

    if (!isValidBillingPeriod(billingPeriod)) {
        cerr << "Неверный формат периода биллинга: " << billingPeriod << endl;
        return false;
    }

    cout << "Запуск месячного биллинга за период: " << billingPeriod << endl;

    auto activeSubscribers = dataManager.getActiveSubscribers();
    int successCount = 0;
    int totalCount = activeSubscribers.size();

    for (auto subscriber : activeSubscribers) {
        if (processSingleSubscriberBilling(subscriber->getId(), billingPeriod)) {
            successCount++;
        }
    }

    cout << "Биллинг завершен. Обработано: " << successCount << " из " << totalCount << " абонентов" << endl;

    // Автоматические действия после биллинга
    checkAndBlockDebtors();
    sendPaymentReminders();

    return successCount > 0;
}

bool BillingManager::processSingleSubscriberBilling(int subscriberId, const string& period) {
    Subscriber* subscriber = dataManager.getSubscriberById(subscriberId);
    if (!subscriber || subscriber->isBlocked()) {
        return false;
    }

    string billingPeriod = period.empty() ? getCurrentBillingPeriod() : period;

    // 1. Списание ежемесячной платы
    if (!applyMonthlyFee(subscriberId)) {
        cerr << "Ошибка списания ежемесячной платы для абонента " << subscriberId << endl;

        // Создаем запись о неудачном списании
        BillingRecord record;
        record.id = generateBillingRecordId();
        record.subscriberId = subscriberId;
        record.eventType = BillingEvent::RENEWAL;
        record.amount = 0;
        record.description = "Не удалось списать ежемесячную плату - недостаточно средств";
        record.dateTime = getCurrentDateTime();
        record.processed = false;
        billingRecords.push_back(record);

        return false;
    }

    // 2. Начисление за превышение лимитов
    if (!applyOverlimitCharges(subscriberId)) {
        cerr << "Ошибка начисления за превышение лимитов для абонента " << subscriberId << endl;
    }

    // 3. Создание счета
    createInvoiceForSubscriber(subscriberId, billingPeriod);

    // 4. Обновление пакета услуг
    dataManager.resetMonthlyPackage(subscriberId);

    return true;
}

bool BillingManager::applyMonthlyFee(int subscriberId) {
    Subscriber* subscriber = dataManager.getSubscriberById(subscriberId);
    if (!subscriber) return false;

    Tariff* tariff = dataManager.getTariffById(subscriber->getTariffId());
    if (!tariff) return false;

    double monthlyFee = tariff->getMonthlyFee();

    // Проверяем, достаточно ли средств
    if (subscriber->getBalance() >= monthlyFee) {
        // Списание средств
        if (dataManager.deductBalance(subscriberId, monthlyFee)) {
            // Создаем запись о списании
            BillingRecord record;
            record.id = generateBillingRecordId();
            record.subscriberId = subscriberId;
            record.eventType = BillingEvent::RENEWAL;
            record.amount = monthlyFee;
            record.description = "Ежемесячная плата за тариф: " + tariff->getName();
            record.dateTime = getCurrentDateTime();
            record.processed = true;
            billingRecords.push_back(record);

            return true;
        }
    }
    else {
        // Недостаточно средств, начисляем штраф
        double penaltyAmount = monthlyFee * PENALTY_RATE;
        applyPenalty(subscriberId, penaltyAmount, "Неудачная попытка списания ежемесячной платы");

        // Блокируем абонента, если баланс ниже порога
        if (subscriber->getBalance() < BLOCK_THRESHOLD) {
            dataManager.blockSubscriber(subscriberId);
        }
    }

    return false;
}

double BillingManager::calculateOverlimitCharge(int subscriberId, int usedMinutes, int usedSMS, double usedData) {
    Subscriber* subscriber = dataManager.getSubscriberById(subscriberId);
    if (!subscriber) return 0.0;

    Tariff* tariff = dataManager.getTariffById(subscriber->getTariffId());
    if (!tariff) return 0.0;

    ServicePackage* package = dataManager.getServicePackage(subscriberId);
    if (!package) return 0.0;

    double totalCharge = 0.0;

    // Расчет превышения минут
    if (usedMinutes > tariff->getMinutesIncluded()) {
        int overMinutes = usedMinutes - tariff->getMinutesIncluded();
        totalCharge += overMinutes * tariff->getOverLimitMinuteCost();
    }

    // Расчет превышения SMS
    if (usedSMS > tariff->getSmsIncluded()) {
        int overSMS = usedSMS - tariff->getSmsIncluded();
        totalCharge += overSMS * tariff->getOverLimitSMSCost();
    }

    // Расчет превышения данных (конвертируем ГБ в МБ)
    if (usedData > tariff->getDataIncluded()) {
        double overDataGB = usedData - tariff->getDataIncluded();
        double overDataMB = overDataGB * 1024;
        totalCharge += overDataMB * tariff->getOverLimitDataCost();
    }

    return totalCharge;
}

bool BillingManager::applyOverlimitCharges(int subscriberId) {
    // В реальной системе здесь была бы логика подсчета фактического использования
    // Для демонстрации используем фиктивные значения

    int usedMinutes = 120;  // Пример: использовано 120 минут
    int usedSMS = 60;       // Пример: использовано 60 SMS
    double usedData = 6.5;  // Пример: использовано 6.5 ГБ

    double overlimitCharge = calculateOverlimitCharge(subscriberId, usedMinutes, usedSMS, usedData);

    if (overlimitCharge > 0) {
        if (dataManager.deductBalance(subscriberId, overlimitCharge)) {
            BillingRecord record;
            record.id = generateBillingRecordId();
            record.subscriberId = subscriberId;
            record.eventType = BillingEvent::OVERLIMIT;
            record.amount = overlimitCharge;

            ostringstream oss;
            oss << "Списание за превышение лимитов: ";
            oss << "минуты (" << usedMinutes << "), ";
            oss << "SMS (" << usedSMS << "), ";
            oss << "данные (" << usedData << " ГБ)";

            record.description = oss.str();
            record.dateTime = getCurrentDateTime();
            record.processed = true;
            billingRecords.push_back(record);

            return true;
        }
    }

    return true; // Нет превышений - тоже успех
}

bool BillingManager::applyPenalty(int subscriberId, double amount, const string& reason) {
    if (amount <= 0) return false;

    Subscriber* subscriber = dataManager.getSubscriberById(subscriberId);
    if (!subscriber) return false;

    // Списание штрафа
    if (dataManager.deductBalance(subscriberId, amount)) {
        BillingRecord record;
        record.id = generateBillingRecordId();
        record.subscriberId = subscriberId;
        record.eventType = BillingEvent::PENALTY;
        record.amount = amount;
        record.description = "Штраф: " + reason;
        record.dateTime = getCurrentDateTime();
        record.processed = true;
        billingRecords.push_back(record);

        // Уведомление
        ostringstream msg;
        msg << "Начислен штраф " << amount << " руб. Причина: " << reason;
        generateBillingNotification(subscriberId, msg.str());

        return true;
    }

    return false;
}

bool BillingManager::applyAdjustment(int subscriberId, double amount, const string& reason) {
    if (amount == 0) return false;

    Subscriber* subscriber = dataManager.getSubscriberById(subscriberId);
    if (!subscriber) return false;

    bool success = false;

    if (amount > 0) {
        // Положительная корректировка (начисление)
        success = dataManager.addBalance(subscriberId, amount);
    }
    else {
        // Отрицательная корректировка (списание)
        success = dataManager.deductBalance(subscriberId, -amount);
    }

    if (success) {
        BillingRecord record;
        record.id = generateBillingRecordId();
        record.subscriberId = subscriberId;
        record.eventType = BillingEvent::ADJUSTMENT;
        record.amount = amount;
        record.description = "Корректировка: " + reason;
        record.dateTime = getCurrentDateTime();
        record.processed = true;
        billingRecords.push_back(record);

        return true;
    }

    return false;
}

bool BillingManager::createInvoiceForSubscriber(int subscriberId, const string& period) {
    Subscriber* subscriber = dataManager.getSubscriberById(subscriberId);
    if (!subscriber) return false;

    Tariff* tariff = dataManager.getTariffById(subscriber->getTariffId());
    if (!tariff) return false;

    // Проверяем, не существует ли уже счет за этот период
    for (const auto& invoice : invoices) {
        if (invoice.subscriberId == subscriberId && invoice.period == period) {
            return true; // Счет уже существует
        }
    }

    // Создаем новый счет
    Invoice invoice;
    invoice.id = generateInvoiceId();
    invoice.subscriberId = subscriberId;
    invoice.period = period;
    invoice.totalAmount = tariff->getMonthlyFee();
    invoice.paidAmount = 0.0;

    // Устанавливаем дату оплаты (последний день месяца + льготный период)
    string dueDate = period + "-28"; // Просто для примера
    invoice.dueDate = dueDate;

    invoice.status = "PENDING";

    // Добавляем основную плату в список начислений
    BillingRecord monthlyFee;
    monthlyFee.id = generateBillingRecordId();
    monthlyFee.subscriberId = subscriberId;
    monthlyFee.eventType = BillingEvent::RENEWAL;
    monthlyFee.amount = tariff->getMonthlyFee();
    monthlyFee.description = "Ежемесячная плата за " + period;
    monthlyFee.dateTime = getCurrentDateTime();
    monthlyFee.processed = true;

    invoice.charges.push_back(monthlyFee);
    billingRecords.push_back(monthlyFee);

    invoices.push_back(invoice);

    // Генерируем уведомление
    ostringstream msg;
    msg << "Сформирован счет №" << invoice.id << " на сумму "
        << invoice.totalAmount << " руб. за период " << period
        << ". Срок оплаты до " << dueDate;
    generateBillingNotification(subscriberId, msg.str());

    return true;
}

Invoice* BillingManager::getInvoice(int invoiceId) {
    for (auto& invoice : invoices) {
        if (invoice.id == invoiceId) {
            return &invoice;
        }
    }
    return nullptr;
}

Invoice* BillingManager::getInvoiceBySubscriberAndPeriod(int subscriberId, const string& period) {
    for (auto& invoice : invoices) {
        if (invoice.subscriberId == subscriberId && invoice.period == period) {
            return &invoice;
        }
    }
    return nullptr;
}

vector<Invoice*> BillingManager::getInvoicesBySubscriber(int subscriberId) {
    vector<Invoice*> result;
    for (auto& invoice : invoices) {
        if (invoice.subscriberId == subscriberId) {
            result.push_back(&invoice);
        }
    }
    return result;
}

vector<Invoice*> BillingManager::getPendingInvoices() {
    vector<Invoice*> result;
    for (auto& invoice : invoices) {
        if (invoice.status == "PENDING") {
            result.push_back(&invoice);
        }
    }
    return result;
}

vector<Invoice*> BillingManager::getOverdueInvoices() {
    vector<Invoice*> result;
    string today = getCurrentDateTime().substr(0, 10); // YYYY-MM-DD

    for (auto& invoice : invoices) {
        if (invoice.status == "PENDING" && invoice.dueDate < today) {
            result.push_back(&invoice);
        }
    }
    return result;
}

bool BillingManager::payInvoice(int invoiceId, double amount, PaymentType paymentType) {
    Invoice* invoice = getInvoice(invoiceId);
    if (!invoice || amount <= 0) {
        return false;
    }

    Subscriber* subscriber = dataManager.getSubscriberById(invoice->subscriberId);
    if (!subscriber) {
        return false;
    }

    // Пополняем баланс абонента
    if (dataManager.addBalance(subscriber->getId(), amount)) {
        // Создаем платеж
        PaymentData paymentData;
        paymentData.subscriberId = subscriber->getId();
        paymentData.amount = amount;
        paymentData.type = paymentType;

        dataManager.createPayment(paymentData);

        // Обновляем счет
        invoice->paidAmount += amount;

        if (invoice->paidAmount >= invoice->totalAmount) {
            invoice->status = "PAID";

            // Если абонент был заблокирован из-за долга, разблокируем
            if (subscriber->isBlocked()) {
                dataManager.unblockSubscriber(subscriber->getId());
            }
        }

        return true;
    }

    return false;
}

bool BillingManager::markInvoiceAsPaid(int invoiceId) {
    Invoice* invoice = getInvoice(invoiceId);
    if (!invoice) {
        return false;
    }

    invoice->paidAmount = invoice->totalAmount;
    invoice->status = "PAID";

    return true;
}

map<string, double> BillingManager::getRevenueByPeriod(const string& startPeriod, const string& endPeriod) {
    map<string, double> revenue;

    for (const auto& invoice : invoices) {
        if (invoice.period >= startPeriod && invoice.period <= endPeriod && invoice.status == "PAID") {
            revenue[invoice.period] += invoice.totalAmount;
        }
    }

    return revenue;
}

vector<pair<int, double>> BillingManager::getTopDebtors(int limit) {
    vector<pair<int, double>> debtors;

    // Получаем всех абонентов с просроченными счетами
    auto overdueInvoices = getOverdueInvoices();

    map<int, double> debtorMap;
    for (const auto& invoice : overdueInvoices) {
        double debt = invoice->totalAmount - invoice->paidAmount;
        debtorMap[invoice->subscriberId] += debt;
    }

    // Конвертируем map в vector и сортируем
    for (const auto& [subscriberId, debt] : debtorMap) {
        debtors.emplace_back(subscriberId, debt);
    }

    sort(debtors.begin(), debtors.end(),
        [](const pair<int, double>& a, const pair<int, double>& b) {
            return a.second > b.second;
        });

    // Ограничиваем количество
    if (limit > 0 && debtors.size() > static_cast<size_t>(limit)) {
        debtors.resize(limit);
    }

    return debtors;
}

double BillingManager::getTotalOutstanding() {
    double total = 0.0;

    for (const auto& invoice : invoices) {
        if (invoice.status == "PENDING") {
            total += (invoice.totalAmount - invoice.paidAmount);
        }
    }

    return total;
}

double BillingManager::getTotalRevenueForPeriod(const string& period) {
    double total = 0.0;

    for (const auto& invoice : invoices) {
        if (invoice.period == period && invoice.status == "PAID") {
            total += invoice.totalAmount;
        }
    }

    return total;
}

bool BillingManager::checkAndBlockDebtors() {
    auto overdueInvoices = getOverdueInvoices();
    int blockedCount = 0;

    for (const auto& invoice : overdueInvoices) {
        Subscriber* subscriber = dataManager.getSubscriberById(invoice->subscriberId);
        if (!subscriber || subscriber->isBlocked()) {
            continue;
        }

        double debt = invoice->totalAmount - invoice->paidAmount;

        // Проверяем, насколько просрочен счет
        string today = getCurrentDateTime().substr(0, 10);
        int daysOverdue = daysBetween(invoice->dueDate, today);

        // Блокируем, если просрочка больше 30 дней
        if (daysOverdue > 30) {
            dataManager.blockSubscriber(invoice->subscriberId);
            blockedCount++;

            // Уведомление
            ostringstream msg;
            msg << "Ваш номер заблокирован из-за просроченной задолженности в размере "
                << debt << " руб. Пожалуйста, оплатите счет №" << invoice->id;
            generateBillingNotification(invoice->subscriberId, msg.str());
        }
    }

    if (blockedCount > 0) {
        cout << "Заблокировано " << blockedCount << " абонентов за долги" << endl;
    }

    return blockedCount > 0;
}

bool BillingManager::sendPaymentReminders() {
    auto overdueInvoices = getOverdueInvoices();
    int sentCount = 0;

    for (const auto& invoice : overdueInvoices) {
        double debt = invoice->totalAmount - invoice->paidAmount;

        if (debt > 0) {
            string today = getCurrentDateTime().substr(0, 10);
            int daysOverdue = daysBetween(invoice->dueDate, today);

            if (daysOverdue > 0) {
                // Отправляем напоминание
                ostringstream msg;
                msg << "Напоминание: у вас есть просроченный счет №" << invoice->id
                    << " на сумму " << debt << " руб. Просрочка: " << daysOverdue << " дней.";
                generateBillingNotification(invoice->subscriberId, msg.str());
                sentCount++;
            }
        }
    }

    if (sentCount > 0) {
        cout << "Отправлено " << sentCount << " напоминаний об оплате" << endl;
    }

    return sentCount > 0;
}

bool BillingManager::applyLateFees() {
    auto overdueInvoices = getOverdueInvoices();
    int appliedCount = 0;

    for (const auto& invoice : overdueInvoices) {
        string today = getCurrentDateTime().substr(0, 10);
        int daysOverdue = daysBetween(invoice->dueDate, today);

        // Начисляем штраф за просрочку более 10 дней
        if (daysOverdue > 10) {
            double penalty = invoice->totalAmount * 0.01 * (daysOverdue - 10); // 1% за каждый день просрочки
            if (penalty > 0) {
                applyPenalty(invoice->subscriberId, penalty, "Штраф за просрочку оплаты");
                appliedCount++;
            }
        }
    }

    if (appliedCount > 0) {
        cout << "Начислено " << appliedCount << " штрафов за просрочку" << endl;
    }

    return appliedCount > 0;
}

void BillingManager::generateBillingNotification(int subscriberId, const string& message) {
    // В реальной системе здесь была бы отправка SMS или email
    // Для демонстрации просто выводим в консоль

    Subscriber* subscriber = dataManager.getSubscriberById(subscriberId);
    if (subscriber) {
        cout << "УВЕДОМЛЕНИЕ для " << subscriber->getFullName()
            << " (" << subscriber->getPhoneNumber() << "): "
            << message << endl;
    }
}

bool BillingManager::reverseCharge(int billingRecordId, const string& reason) {
    auto it = find_if(billingRecords.begin(), billingRecords.end(),
        [billingRecordId](const BillingRecord& record) {
            return record.id == billingRecordId && record.processed;
        });

    if (it != billingRecords.end()) {
        // Возвращаем средства
        bool success = dataManager.addBalance(it->subscriberId, it->amount);

        if (success) {
            // Помечаем запись как отмененную
            it->processed = false;

            // Создаем запись об отмене
            BillingRecord reversal;
            reversal.id = generateBillingRecordId();
            reversal.subscriberId = it->subscriberId;
            reversal.eventType = BillingEvent::ADJUSTMENT;
            reversal.amount = -it->amount; // Отрицательная сумма для отмены
            reversal.description = "Отмена списания: " + reason + " (оригинал: " + it->description + ")";
            reversal.dateTime = getCurrentDateTime();
            reversal.processed = true;
            billingRecords.push_back(reversal);

            return true;
        }
    }

    return false;
}

bool BillingManager::cancelInvoice(int invoiceId, const string& reason) {
    Invoice* invoice = getInvoice(invoiceId);
    if (!invoice || invoice->status == "PAID") {
        return false;
    }

    // Отменяем все связанные списания
    for (auto& record : billingRecords) {
        if (record.subscriberId == invoice->subscriberId && record.processed) {
            // Ищем записи, относящиеся к этому счету
            if (record.description.find(invoice->period) != string::npos) {
                reverseCharge(record.id, "Отмена счета: " + reason);
            }
        }
    }

    invoice->status = "CANCELLED";

    return true;
}

bool BillingManager::applyAutomaticPenalty(int subscriberId, double overdueAmount) {
    // Автоматический штраф за просрочку
    double penalty = overdueAmount * PENALTY_RATE;
    return applyPenalty(subscriberId, penalty, "Автоматический штраф за просрочку оплаты");
}

void BillingManager::runBillingCycleTest() {
    cout << "\n=== ТЕСТИРОВАНИЕ БИЛЛИНГОВОГО ЦИКЛА ===" << endl;

    // 1. Получаем активных абонентов
    auto subscribers = dataManager.getActiveSubscribers();
    cout << "Активных абонентов для теста: " << subscribers.size() << endl;

    // 2. Запускаем биллинг для каждого
    for (auto subscriber : subscribers) {
        cout << "\nОбработка абонента: " << subscriber->getFullName()
            << " (ID: " << subscriber->getId() << ")" << endl;

        // Проверяем баланс
        cout << "  Текущий баланс: " << subscriber->getBalance() << " руб." << endl;

        // Применяем ежемесячную плату
        Tariff* tariff = dataManager.getTariffById(subscriber->getTariffId());
        if (tariff) {
            cout << "  Тариф: " << tariff->getName()
                << " (" << tariff->getMonthlyFee() << " руб./мес.)" << endl;
        }

        bool success = processSingleSubscriberBilling(subscriber->getId());
        cout << "  Результат: " << (success ? "УСПЕХ" : "ОШИБКА") << endl;

        // Обновляем данные абонента
        subscriber = dataManager.getSubscriberById(subscriber->getId());
        if (subscriber) {
            cout << "  Новый баланс: " << subscriber->getBalance() << " руб." << endl;
            cout << "  Статус: " << (subscriber->isActive() ? "АКТИВЕН" : "ЗАБЛОКИРОВАН") << endl;
        }
    }

    // 3. Проверяем счета
    cout << "\n=== ИТОГИ БИЛЛИНГА ===" << endl;
    cout << "Всего счетов создано: " << invoices.size() << endl;

    double totalRevenue = 0;
    double totalDebt = 0;

    for (const auto& invoice : invoices) {
        if (invoice.status == "PAID") {
            totalRevenue += invoice.totalAmount;
        }
        else {
            totalDebt += (invoice.totalAmount - invoice.paidAmount);
        }
    }

    cout << "Общая выручка: " << totalRevenue << " руб." << endl;
    cout << "Общая задолженность: " << totalDebt << " руб." << endl;

    // 4. Проверяем должников
    auto topDebtors = getTopDebtors(5);
    if (!topDebtors.empty()) {
        cout << "\nТОП-5 ДОЛЖНИКОВ:" << endl;
        for (const auto& [subscriberId, debt] : topDebtors) {
            Subscriber* sub = dataManager.getSubscriberById(subscriberId);
            if (sub) {
                cout << "  " << sub->getFullName() << ": " << debt << " руб." << endl;
            }
        }
    }
}
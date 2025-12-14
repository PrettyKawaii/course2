// ==================== РЕАЛИЗАЦИЯ КЛАССОВ ДАННЫХ ====================
// Файл: DataClasses.cpp
// Проект: Система учета абонентов сотовой связи
// ===================================================================

#include "../headers/DataClasses.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <vector>
#include <string>

#ifdef _WIN32
#define _CRT_SECURE_NO_WARNINGS
#endif

using namespace std;

// ==================== РЕАЛИЗАЦИЯ КЛАССА TARIFF ====================

Tariff::Tariff(int id, string name, double monthlyFee,
    int minutesIncluded, int smsIncluded, double dataIncluded,
    double overLimitMinuteCost, double overLimitSMSCost,
    double overLimitDataCost, TariffState state)
    : id(id), name(move(name)), monthlyFee(monthlyFee),
    minutesIncluded(minutesIncluded), smsIncluded(smsIncluded),
    dataIncluded(dataIncluded), overLimitMinuteCost(overLimitMinuteCost),
    overLimitSMSCost(overLimitSMSCost),
    overLimitDataCost(overLimitDataCost), state(state) {
}

int Tariff::getId() const { return id; }
string Tariff::getName() const { return name; }
double Tariff::getMonthlyFee() const { return monthlyFee; }
int Tariff::getMinutesIncluded() const { return minutesIncluded; }
int Tariff::getSmsIncluded() const { return smsIncluded; }
double Tariff::getDataIncluded() const { return dataIncluded; }
double Tariff::getOverLimitMinuteCost() const { return overLimitMinuteCost; }
double Tariff::getOverLimitSMSCost() const { return overLimitSMSCost; }
double Tariff::getOverLimitDataCost() const { return overLimitDataCost; }
TariffState Tariff::getState() const { return state; }

void Tariff::setState(TariffState newState) {
    state = newState;
}

void Tariff::updatePricing(double newMonthlyFee, double newMinuteCost,
    double newSmsCost, double newDataCost) {
    monthlyFee = newMonthlyFee;
    overLimitMinuteCost = newMinuteCost;
    overLimitSMSCost = newSmsCost;
    overLimitDataCost = newDataCost;
}

void Tariff::display() const {
    cout << "\n=== ТАРИФ: " << name << " ===" << endl;
    cout << "ID: " << id << endl;
    cout << "Ежемесячная плата: " << monthlyFee << " руб." << endl;
    cout << "Включено в пакет:" << endl;
    cout << "  - Минуты: " << minutesIncluded << " мин." << endl;
    cout << "  - SMS: " << smsIncluded << " шт." << endl;
    cout << "  - Интернет: " << dataIncluded << " ГБ" << endl;
    cout << "Стоимость сверх пакета:" << endl;
    cout << "  - Минута: " << overLimitMinuteCost << " руб." << endl;
    cout << "  - SMS: " << overLimitSMSCost << " руб." << endl;
    cout << "  - Интернет: " << overLimitDataCost << " руб./МБ" << endl;
    cout << "Статус: ";
    switch (state) {
    case TariffState::AVAILABLE: cout << "Доступен"; break;
    case TariffState::DISCONTINUED: cout << "Снят с продажи"; break;
    case TariffState::PROMOTIONAL: cout << "Акционный"; break;
    }
    cout << endl;
}

string Tariff::toFileString() const {
    ostringstream oss;
    oss << id << "|" << name << "|" << monthlyFee << "|"
        << minutesIncluded << "|" << smsIncluded << "|" << dataIncluded << "|"
        << overLimitMinuteCost << "|" << overLimitSMSCost << "|"
        << overLimitDataCost << "|" << static_cast<int>(state);
    return oss.str();
}

Tariff Tariff::fromFileString(const string& str) {
    istringstream iss(str);
    string token;
    vector<string> tokens;

    while (getline(iss, token, '|')) {
        tokens.push_back(token);
    }

    if (tokens.size() != 10) {
        throw invalid_argument("Неверный формат строки для Tariff");
    }

    return Tariff(
        stoi(tokens[0]),               // id
        tokens[1],                     // name
        stod(tokens[2]),               // monthlyFee
        stoi(tokens[3]),               // minutesIncluded
        stoi(tokens[4]),               // smsIncluded
        stod(tokens[5]),               // dataIncluded
        stod(tokens[6]),               // overLimitMinuteCost
        stod(tokens[7]),               // overLimitSMSCost
        stod(tokens[8]),               // overLimitDataCost
        static_cast<TariffState>(stoi(tokens[9])) // state
    );
}

// ==================== РЕАЛИЗАЦИЯ КЛАССА SERVICE PACKAGE ====================

ServicePackage::ServicePackage(int subscriberId, int minutes, int sms, double data)
    : subscriberId(subscriberId), remainingMinutes(minutes),
    remainingSMS(sms), remainingData(data), lastUpdate(getCurrentDateTime()) {
}

int ServicePackage::getSubscriberId() const { return subscriberId; }
int ServicePackage::getRemainingMinutes() const { return remainingMinutes; }
int ServicePackage::getRemainingSMS() const { return remainingSMS; }
double ServicePackage::getRemainingData() const { return remainingData; }
string ServicePackage::getLastUpdate() const { return lastUpdate; }

bool ServicePackage::useMinutes(int minutes) {
    if (remainingMinutes >= minutes) {
        remainingMinutes -= minutes;
        lastUpdate = getCurrentDateTime();
        return true;
    }
    return false;
}

bool ServicePackage::useSMS(int sms) {
    if (remainingSMS >= sms) {
        remainingSMS -= sms;
        lastUpdate = getCurrentDateTime();
        return true;
    }
    return false;
}

bool ServicePackage::useData(double data) {
    if (remainingData >= data) {
        remainingData -= data;
        lastUpdate = getCurrentDateTime();
        return true;
    }
    return false;
}

void ServicePackage::updatePackage(int newMinutes, int newSMS, double newData) {
    remainingMinutes = newMinutes;
    remainingSMS = newSMS;
    remainingData = newData;
    lastUpdate = getCurrentDateTime();
}

bool ServicePackage::hasMinutesAvailable() const {
    return remainingMinutes > 0;
}

bool ServicePackage::hasSMSAvailable() const {
    return remainingSMS > 0;
}

bool ServicePackage::hasDataAvailable() const {
    return remainingData > 0.0;
}

string ServicePackage::toFileString() const {
    ostringstream oss;
    oss << subscriberId << "|" << remainingMinutes << "|"
        << remainingSMS << "|" << remainingData << "|" << lastUpdate;
    return oss.str();
}

ServicePackage ServicePackage::fromFileString(const string& str) {
    istringstream iss(str);
    string token;
    vector<string> tokens;

    while (getline(iss, token, '|')) {
        tokens.push_back(token);
    }

    if (tokens.size() != 5) {
        throw invalid_argument("Неверный формат строки для ServicePackage");
    }

    ServicePackage package(
        stoi(tokens[0]),     // subscriberId
        stoi(tokens[1]),     // remainingMinutes
        stoi(tokens[2]),     // remainingSMS
        stod(tokens[3])      // remainingData
    );

    return package;
}

// ==================== РЕАЛИЗАЦИЯ КЛАССА SUBSCRIBER ====================

Subscriber::Subscriber(int id, string firstName, string lastName,
    string phoneNumber, string passportNumber,
    string birthDate, int tariffId, double initialBalance,
    SubscriberState state, int userId)
    : id(id), firstName(move(firstName)), lastName(move(lastName)),
    phoneNumber(move(phoneNumber)), passportNumber(move(passportNumber)),
    birthDate(move(birthDate)), tariffId(tariffId), balance(initialBalance),
    state(state), userId(userId), servicePackage(nullptr) {
}

int Subscriber::getId() const { return id; }
string Subscriber::getFullName() const { return firstName + " " + lastName; }
string Subscriber::getFirstName() const { return firstName; }
string Subscriber::getLastName() const { return lastName; }
string Subscriber::getPhoneNumber() const { return phoneNumber; }
string Subscriber::getPassportNumber() const { return passportNumber; }
string Subscriber::getBirthDate() const { return birthDate; }
int Subscriber::getTariffId() const { return tariffId; }
double Subscriber::getBalance() const { return balance; }
SubscriberState Subscriber::getState() const { return state; }
ServicePackage* Subscriber::getServicePackage() const { return servicePackage.get(); }
int Subscriber::getUserId() const { return userId; }

void Subscriber::setTariffId(int newTariffId) {
    tariffId = newTariffId;
}

void Subscriber::setState(SubscriberState newState) {
    state = newState;
}

void Subscriber::setServicePackage(unique_ptr<ServicePackage> package) {
    servicePackage = move(package);
}

bool Subscriber::addBalance(double amount) {
    if (amount > 0) {
        balance += amount;
        return true;
    }
    return false;
}

bool Subscriber::deductBalance(double amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;
        return true;
    }
    return false;
}

/*bool Subscriber::isActive() const {
    return state == SubscriberState::REGISTERED ||
        state == SubscriberState::VERIFIED;
}

bool Subscriber::isBlocked() const {
    return state == SubscriberState::INACTIVE ||
        state == SubscriberState::TERMINATED;
}*/

void Subscriber::display() const {
    cout << "\n=== ИНФОРМАЦИЯ ОБ АБОНЕНТЕ ===" << endl;
    cout << "ID: " << id << endl;
    cout << "ФИО: " << getFullName() << endl;
    cout << "Номер телефона: " << phoneNumber << endl;
    cout << "Паспорт: " << passportNumber << endl;
    cout << "Дата рождения: " << birthDate << endl;
    cout << "ID тарифа: " << tariffId << endl;
    cout << "Баланс: " << balance << " руб." << endl;
    cout << "Статус: ";
    switch (state) {
    case SubscriberState::SUBSCRIBER_REGISTERED: cout << "Зарегистрирован"; break;
    case SubscriberState::SUBSCRIBER_VERIFIED: cout << "Верифицирован"; break;
    case SubscriberState::SUBSCRIBER_INACTIVE: cout << "Неактивен"; break;
    case SubscriberState::SUBSCRIBER_TERMINATED: cout << "Расторгнут"; break;
    }
    cout << endl;
    cout << "ID пользователя системы: " << userId << endl;

    if (servicePackage) {
        cout << "\nПакет услуг:" << endl;
        cout << "Остаток минут: " << servicePackage->getRemainingMinutes() << endl;
        cout << "Остаток SMS: " << servicePackage->getRemainingSMS() << endl;
        cout << "Остаток интернета: " << servicePackage->getRemainingData() << " ГБ" << endl;
        cout << "Последнее обновление: " << servicePackage->getLastUpdate() << endl;
    }
}

void Subscriber::displayBrief() const {
    cout << id << ". " << getFullName() << " (" << phoneNumber << ") - "
        << balance << " руб. - ";
    switch (state) {
    case SubscriberState::SUBSCRIBER_REGISTERED: cout << "Активен"; break;
    case SubscriberState::SUBSCRIBER_VERIFIED: cout << "Вериф."; break;
    case SubscriberState::SUBSCRIBER_INACTIVE: cout << "Неактивен"; break;
    case SubscriberState::SUBSCRIBER_TERMINATED: cout << "Расторгнут"; break;
    }
    cout << endl;
}

bool Subscriber::isActive() const {
    return state == SubscriberState::SUBSCRIBER_REGISTERED ||
        state == SubscriberState::SUBSCRIBER_VERIFIED;
}

bool Subscriber::isBlocked() const {
    return state == SubscriberState::SUBSCRIBER_INACTIVE ||
        state == SubscriberState::SUBSCRIBER_TERMINATED;
}


string Subscriber::toFileString() const {
    ostringstream oss;
    oss << id << "|" << firstName << "|" << lastName << "|"
        << phoneNumber << "|" << passportNumber << "|" << birthDate << "|"
        << tariffId << "|" << balance << "|" << static_cast<int>(state) << "|"
        << userId;

    // Сериализуем пакет услуг, если он есть
    if (servicePackage) {
        oss << "|" << servicePackage->toFileString();
    }
    else {
        oss << "|NO_PACKAGE";
    }

    return oss.str();
}

Subscriber Subscriber::fromFileString(const string& str) {
    istringstream iss(str);
    string token;
    vector<string> tokens;

    while (getline(iss, token, '|')) {
        tokens.push_back(token);
    }

    if (tokens.size() < 10) {
        throw invalid_argument("Неверный формат строки для Subscriber");
    }

    Subscriber subscriber(
        stoi(tokens[0]),                    // id
        tokens[1],                          // firstName
        tokens[2],                          // lastName
        tokens[3],                          // phoneNumber
        tokens[4],                          // passportNumber
        tokens[5],                          // birthDate
        stoi(tokens[6]),                    // tariffId
        stod(tokens[7]),                    // balance
        static_cast<SubscriberState>(stoi(tokens[8])), // state
        stoi(tokens[9])                     // userId
    );

    // Восстанавливаем пакет услуг, если он был
    if (tokens.size() > 10 && tokens[10] != "NO_PACKAGE") {
        auto package = make_unique<ServicePackage>(
            ServicePackage::fromFileString(tokens[10])
        );
        subscriber.setServicePackage(move(package));
    }

    return subscriber;
}

// Конструктор перемещения
Subscriber::Subscriber(Subscriber&& other) noexcept
    : id(other.id),
    firstName(move(other.firstName)),
    lastName(move(other.lastName)),
    phoneNumber(move(other.phoneNumber)),
    passportNumber(move(other.passportNumber)),
    birthDate(move(other.birthDate)),
    tariffId(other.tariffId),
    balance(other.balance),
    state(other.state),
    servicePackage(move(other.servicePackage)),
    userId(other.userId) {
}

// Оператор присваивания перемещением
Subscriber& Subscriber::operator=(Subscriber&& other) noexcept {
    if (this != &other) {
        id = other.id;
        firstName = move(other.firstName);
        lastName = move(other.lastName);
        phoneNumber = move(other.phoneNumber);
        passportNumber = move(other.passportNumber);
        birthDate = move(other.birthDate);
        tariffId = other.tariffId;
        balance = other.balance;
        state = other.state;
        servicePackage = move(other.servicePackage);
        userId = other.userId;
    }
    return *this;
}

// ==================== РЕАЛИЗАЦИЯ КЛАССА PAYMENT ====================

Payment::Payment(int id, int subscriberId, double amount,
    PaymentType type, string dateTime)
    : id(id), subscriberId(subscriberId), amount(amount), type(type),
    dateTime(dateTime.empty() ? getCurrentDateTime() : move(dateTime)) {
}

int Payment::getId() const { return id; }
int Payment::getSubscriberId() const { return subscriberId; }
double Payment::getAmount() const { return amount; }
string Payment::getDateTime() const { return dateTime; }
PaymentType Payment::getType() const { return type; }

void Payment::display() const {
    cout << "\n=== ПЛАТЕЖ ===" << endl;
    cout << "ID: " << id << endl;
    cout << "ID абонента: " << subscriberId << endl;
    cout << "Сумма: " << amount << " руб." << endl;
    cout << "Дата/время: " << dateTime << endl;
    cout << "Тип оплаты: ";
    switch (type) {
    case PaymentType::CASH: cout << "Наличные"; break;
    case PaymentType::BANK_CARD: cout << "Банковская карта"; break;
    case PaymentType::E_WALLET: cout << "Электронный кошелек"; break;
    case PaymentType::DIRECT_DEBIT: cout << "Прямое дебетование"; break;
    }
    cout << endl;
}

string Payment::toFileString() const {
    ostringstream oss;
    oss << id << "|" << subscriberId << "|" << amount << "|"
        << dateTime << "|" << static_cast<int>(type);
    return oss.str();
}

Payment Payment::fromFileString(const string& str) {
    istringstream iss(str);
    string token;
    vector<string> tokens;

    while (getline(iss, token, '|')) {
        tokens.push_back(token);
    }

    if (tokens.size() != 5) {
        throw invalid_argument("Неверный формат строки для Payment");
    }

    return Payment(
        stoi(tokens[0]),                    // id
        stoi(tokens[1]),                    // subscriberId
        stod(tokens[2]),                    // amount
        static_cast<PaymentType>(stoi(tokens[4])), // type
        tokens[3]                           // dateTime
    );
}
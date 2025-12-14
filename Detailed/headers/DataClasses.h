#ifndef DATACLASSES_H
#define DATACLASSES_H

// ==================== КЛАССЫ ПРЕДМЕТНОЙ ОБЛАСТИ ====================
// Файл: DataClasses.h
// Проект: Система учета абонентов сотовой связи
// Назначение: Классы для тарифов, абонентов, пакетов услуг и платежей
// Зависимости: Enums.h, Utils.h
// ===================================================================

#include <string>
#include <memory>
#include <vector>
#include "Enums.h"
#include "Utils.h"

// --- КЛАСС ТАРИФА ---
class Tariff {
private:
    int id;
    std::string name;
    double monthlyFee;
    int minutesIncluded;
    int smsIncluded;
    double dataIncluded; // в ГБ
    double overLimitMinuteCost;
    double overLimitSMSCost;
    double overLimitDataCost;
    TariffState state;

public:
    Tariff(int id, std::string name, double monthlyFee, 
           int minutesIncluded, int smsIncluded, double dataIncluded,
           double overLimitMinuteCost, double overLimitSMSCost, 
           double overLimitDataCost, TariffState state);
    
    // Геттеры
    int getId() const;
    std::string getName() const;
    double getMonthlyFee() const;
    int getMinutesIncluded() const;
    int getSmsIncluded() const;
    double getDataIncluded() const;
    double getOverLimitMinuteCost() const;
    double getOverLimitSMSCost() const;
    double getOverLimitDataCost() const;
    TariffState getState() const;
    
    // Сеттеры
    void setState(TariffState newState);
    void updatePricing(double newMonthlyFee, double newMinuteCost, 
                       double newSmsCost, double newDataCost);
    
    // Отображение информации
    void display() const;
    
    // Сериализация
    std::string toFileString() const;
    static Tariff fromFileString(const std::string& str);
};

// --- КЛАСС ПАКЕТА УСЛУГ ---
class ServicePackage {
private:
    int subscriberId;
    int remainingMinutes;
    int remainingSMS;
    double remainingData; // в ГБ
    std::string lastUpdate;

public:
    ServicePackage(int subscriberId, int minutes, int sms, double data);
    
    // Геттеры
    int getSubscriberId() const;
    int getRemainingMinutes() const;
    int getRemainingSMS() const;
    double getRemainingData() const;
    std::string getLastUpdate() const;
    
    // Использование услуг
    bool useMinutes(int minutes);
    bool useSMS(int sms);
    bool useData(double data); // в ГБ
    
    // Обновление пакета (при смене тарифа или нового месяца)
    void updatePackage(int newMinutes, int newSMS, double newData);
    
    // Проверка доступности услуг
    bool hasMinutesAvailable() const;
    bool hasSMSAvailable() const;
    bool hasDataAvailable() const;
    
    // Сериализация
    std::string toFileString() const;
    static ServicePackage fromFileString(const std::string& str);
};

// --- КЛАСС АБОНЕНТА ---
class Subscriber {
private:
    int id;
    std::string firstName;
    std::string lastName;
    std::string phoneNumber; // 9 цифр без кода страны
    std::string passportNumber;
    std::string birthDate; // YYYY-MM-DD
    int tariffId;
    double balance;
    SubscriberState state;
    std::unique_ptr<ServicePackage> servicePackage;
    int userId; // Связь с пользователем системы

public:
    Subscriber(int id, std::string firstName, std::string lastName, 
               std::string phoneNumber, std::string passportNumber,
               std::string birthDate, int tariffId, double initialBalance,
               SubscriberState state, int userId);
    
    // Геттеры
    int getId() const;
    std::string getFullName() const;
    std::string getFirstName() const;
    std::string getLastName() const;
    std::string getPhoneNumber() const;
    std::string getPassportNumber() const;
    std::string getBirthDate() const;
    int getTariffId() const;
    double getBalance() const;
    SubscriberState getState() const;
    ServicePackage* getServicePackage() const;
    int getUserId() const;
    
    // Сеттеры
    void setTariffId(int newTariffId);
    void setState(SubscriberState newState);
    void setServicePackage(std::unique_ptr<ServicePackage> package);
    
    // Операции с балансом
    bool addBalance(double amount);
    bool deductBalance(double amount);
    
    // Проверка состояния
    bool isActive() const;
    bool isBlocked() const;
    
    // Отображение информации
    void display() const;
    void displayBrief() const;
    
    // Сериализация
    std::string toFileString() const;
    static Subscriber fromFileString(const std::string& str);
    
    // Конструктор перемещения
    Subscriber(Subscriber&& other) noexcept;

    // Оператор присваивания перемещением
    Subscriber& operator=(Subscriber&& other) noexcept;

    // Удаляем конструктор копирования
    Subscriber(const Subscriber&) = delete;
    Subscriber& operator=(const Subscriber&) = delete;
    // Деструктор (нужен для unique_ptr)
    ~Subscriber() = default;
};

// --- КЛАСС ПЛАТЕЖА ---
class Payment {
private:
    int id;
    int subscriberId;
    double amount;
    std::string dateTime;
    PaymentType type;

public:
    Payment(int id, int subscriberId, double amount, 
            PaymentType type, std::string dateTime = "");
    
    // Геттеры
    int getId() const;
    int getSubscriberId() const;
    double getAmount() const;
    std::string getDateTime() const;
    PaymentType getType() const;
    
    // Отображение информации
    void display() const;
    
    // Сериализация
    std::string toFileString() const;
    static Payment fromFileString(const std::string& str);
};

#endif // DATACLASSES_H
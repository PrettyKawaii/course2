#ifndef DATAMANAGER_H
#define DATAMANAGER_H

// ==================== МЕНЕДЖЕР ДАННЫХ СИСТЕМЫ ====================
// Файл: DataManager.h
// Проект: Система учета абонентов сотовой связи
// Назначение: Централизованное управление всеми данными системы
// Зависимости: User.h, DataClasses.h, InputValidator.h, Utils.h
// =================================================================

#include <vector>
#include <map>
#include <memory>
#include <string>
#include <fstream>
#include <algorithm>
#include <functional>

// Включаем все необходимые заголовки
#include "User.h"
#include "DataClasses.h"
#include "InputValidator.h"
#include "Utils.h"

// Структуры для передачи данных при создании
struct UserData {
    std::string login;
    std::string password;
    UserRole role;
    int subscriberId = -1; // Только для SUBSCRIBER_USER
};

struct SubscriberData {
    std::string firstName;
    std::string lastName;
    std::string phoneNumber;
    std::string passportNumber;
    std::string birthDate;
    int tariffId;
    double initialBalance = 0.0;
    SubscriberState state = SubscriberState::REGISTERED;
    int userId = -1;
};

struct TariffData {
    std::string name;
    double monthlyFee;
    int minutesIncluded;
    int smsIncluded;
    double dataIncluded;
    double overLimitMinuteCost;
    double overLimitSMSCost;
    double overLimitDataCost;
    TariffState state = TariffState::AVAILABLE;
};

struct PaymentData {
    int subscriberId;
    double amount;
    PaymentType type;
};

class DataManager {
private:
    // === СИНГЛТОН РЕАЛИЗАЦИЯ ===
    static DataManager* instance;
    DataManager();
    
    // === ДАННЫЕ В ПАМЯТИ ===
    std::vector<std::unique_ptr<User>> users;
    std::vector<Tariff> tariffs;
    std::vector<Subscriber> subscribers;
    std::vector<Payment> payments;
    
    // === ПУТИ К ФАЙЛАМ ===
    std::string usersFilePath = "data/users.txt";
    std::string tariffsFilePath = "data/tariffs.txt";
    std::string subscribersFilePath = "data/subscribers.txt";
    std::string paymentsFilePath = "data/payments.txt";
    
    // === СЛЕДУЮЩИЕ ID ДЛЯ АВТОГЕНЕРАЦИИ ===
    int nextUserId = 1;
    int nextTariffId = 1;
    int nextSubscriberId = 1;
    int nextPaymentId = 1;
    
    // === ПРИВАТНЫЕ МЕТОДЫ РАБОТЫ С ФАЙЛАМИ ===
    bool loadUsers();
    bool loadTariffs();
    bool loadSubscribers();
    bool loadPayments();
    
    bool saveUsers();
    bool saveTariffs();
    bool saveSubscribers();
    bool savePayments();
    
    void updateNextIds();
    
    // === ПРИВАТНЫЕ ВСПОМОГАТЕЛЬНЫЕ МЕТОДЫ ===
    int generateUserId();
    int generateTariffId();
    int generateSubscriberId();
    int generatePaymentId();
    
    bool isLoginUnique(const std::string& login) const;
    bool isPhoneUnique(const std::string& phone) const;
    bool isPassportUnique(const std::string& passport) const;
    
    // === КЭШИРОВАНИЕ ДЛЯ БЫСТРОГО ПОИСКА ===
    mutable std::map<int, User*> userIdCache;
    mutable std::map<int, Subscriber*> subscriberIdCache;
    mutable std::map<std::string, User*> userLoginCache;
    mutable std::map<std::string, Subscriber*> subscriberPhoneCache;
    
    void updateCaches();
    
public:
    // === СИНГЛТОН МЕТОДЫ ===
    static DataManager& getInstance();
    DataManager(const DataManager&) = delete;
    DataManager& operator=(const DataManager&) = delete;
    ~DataManager();
    
    // === ОСНОВНЫЕ МЕТОДЫ РАБОТЫ С ДАННЫМИ ===
    bool initialize();
    bool saveAll();
    
    // === USER MANAGEMENT ===
    User* createUser(const UserData& data);
    User* getUserById(int id) const;
    User* getUserByLogin(const std::string& login) const;
    bool deleteUser(int id);
    bool updateUserPassword(int id, const std::string& newPasswordHash);
    
    std::vector<User*> getUsersByRole(UserRole role) const;
    std::vector<User*> getAllUsers() const;
    User* authenticateUser(const std::string& login, const std::string& passwordHash) const;
    
    // === TARIFF MANAGEMENT ===
    Tariff* createTariff(const TariffData& data);
    Tariff* getTariffById(int id) const;
    Tariff* getTariffByName(const std::string& name) const;
    bool updateTariff(int id, const TariffData& data);
    bool deleteTariff(int id);
    
    std::vector<Tariff*> getAvailableTariffs() const;
    std::vector<Tariff*> getTariffsByState(TariffState state) const;
    std::vector<Tariff*> getAllTariffs() const;
    
    bool activateTariff(int id);
    bool deactivateTariff(int id);
    
    // === SUBSCRIBER MANAGEMENT ===
    Subscriber* createSubscriber(const SubscriberData& data, bool createUserAccount = true);
    Subscriber* getSubscriberById(int id) const;
    Subscriber* getSubscriberByPhone(const std::string& phone) const;
    Subscriber* getSubscriberByUserId(int userId) const;
    Subscriber* getSubscriberByPassport(const std::string& passport) const;
    
    bool updateSubscriber(int id, const SubscriberData& data);
    bool deleteSubscriber(int id);
    bool blockSubscriber(int id);
    bool unblockSubscriber(int id);
    bool terminateSubscriber(int id);
    
    bool addBalance(int subscriberId, double amount);
    bool deductBalance(int subscriberId, double amount);
    bool changeTariff(int subscriberId, int newTariffId);
    
    std::vector<Subscriber*> getSubscribersByTariff(int tariffId) const;
    std::vector<Subscriber*> getSubscribersByState(SubscriberState state) const;
    std::vector<Subscriber*> getActiveSubscribers() const;
    std::vector<Subscriber*> getBlockedSubscribers() const;
    std::vector<Subscriber*> getAllSubscribers() const;
    
    // === PAYMENT MANAGEMENT ===
    Payment* createPayment(const PaymentData& data);
    Payment* getPaymentById(int id) const;
    
    std::vector<Payment*> getPaymentsBySubscriber(int subscriberId) const;
    std::vector<Payment*> getPaymentsByDateRange(const std::string& startDate, const std::string& endDate) const;
    std::vector<Payment*> getPaymentsByType(PaymentType type) const;
    std::vector<Payment*> getAllPayments() const;
    
    double getTotalPaymentsBySubscriber(int subscriberId) const;
    double getTotalPaymentsByDateRange(const std::string& startDate, const std::string& endDate) const;
    
    // === SERVICE PACKAGE MANAGEMENT ===
    ServicePackage* getServicePackage(int subscriberId) const;
    bool updateServicePackage(int subscriberId, int minutes, int sms, double data);
    bool useMinutes(int subscriberId, int minutes);
    bool useSMS(int subscriberId, int sms);
    bool useData(int subscriberId, double data);
    
    bool resetMonthlyPackage(int subscriberId);
    bool resetAllMonthlyPackages();
    
    // === ВАЛИДАЦИЯ И ПРОВЕРКИ ===
    bool validateSubscriberData(const SubscriberData& data) const;
    bool validateTariffData(const TariffData& data) const;
    bool validateUserData(const UserData& data) const;
    
    bool isTariffInUse(int tariffId) const;
    bool canDeleteTariff(int tariffId) const;
    bool canDeleteSubscriber(int subscriberId) const;
    bool canDeleteUser(int userId) const;
    
    // === ПОИСК И ФИЛЬТРАЦИЯ ===
    std::vector<Subscriber*> searchSubscribersByName(const std::string& name) const;
    std::vector<Subscriber*> searchSubscribersByPhone(const std::string& phone) const;
    std::vector<Subscriber*> searchSubscribersByPassport(const std::string& passport) const;
    
    // === СТАТИСТИКА И ОТЧЕТЫ ===
    struct Statistics {
        int totalUsers;
        int totalSubscribers;
        int totalTariffs;
        int totalPayments;
        int activeSubscribers;
        int blockedSubscribers;
        double totalBalance;
        double totalMonthlyRevenue;
        std::map<int, int> subscribersPerTariff;
        std::map<PaymentType, int> paymentsByType;
    };
    
    Statistics getStatistics() const;
    std::map<std::string, int> getMonthlySubscriptions(int year, int month) const;
    std::map<int, double> getTopBalances(int limit = 10) const;
    std::vector<std::pair<int, double>> getDebtors() const;
    
    // === СИСТЕМНЫЕ МЕТОДЫ ===
    bool exportToCsv(const std::string& filePath) const;
    bool importFromCsv(const std::string& filePath);
    bool backupData(const std::string& backupPath) const;
    bool restoreData(const std::string& backupPath);
    
    void clearAllData();
    bool isInitialized() const;
    
    // === ДЛЯ ТЕСТИРОВАНИЯ ===
    void populateTestData();
};

#endif // DATAMANAGER_H

#ifndef BILLINGMANAGER_H
#define BILLINGMANAGER_H

// ==================== МЕНЕДЖЕР БИЛЛИНГА ====================
// Файл: BillingManager.h
// Проект: Система учета абонентов сотовой связи
// Назначение: Логика начислений, списаний и биллинга
// Зависимости: DataManager.h, Enums.h
// ===========================================================

#include <string>
#include <vector>
#include <map>
#include <memory>
#include "DataManager.h"
#include "Enums.h"

// Структура для записи о списании
struct BillingRecord {
    int id;
    int subscriberId;
    BillingEvent eventType;
    double amount;
    std::string description;
    std::string dateTime;
    bool processed;
};

// Структура для счета
struct Invoice {
    int id;
    int subscriberId;
    std::string period; // YYYY-MM
    double totalAmount;
    double paidAmount;
    std::string dueDate;
    std::string status; // PAID, PENDING, OVERDUE
    std::vector<BillingRecord> charges;
};

class BillingManager {
private:
    DataManager& dataManager;
    std::vector<BillingRecord> billingRecords;
    std::vector<Invoice> invoices;
    
    // Константы для биллинга
    static constexpr double PENALTY_RATE = 0.05; // 5% штраф
    static constexpr int GRACE_PERIOD_DAYS = 5; // Льготный период
    static constexpr double BLOCK_THRESHOLD = -500.0; // Порог блокировки
    
    // Внутренние методы
    int generateBillingRecordId();
    int generateInvoiceId();
    double calculateOverlimitCharge(int subscriberId, int usedMinutes, int usedSMS, double usedData);
    bool applyAutomaticPenalty(int subscriberId, double overdueAmount);
    bool createInvoiceForSubscriber(int subscriberId, const std::string& period);
    
public:
    BillingManager(DataManager& dm);
    
    // Основные биллинг операции
    bool processMonthlyBilling(const std::string& period = "");
    bool processSingleSubscriberBilling(int subscriberId, const std::string& period = "");
    bool processUsageCharges(int subscriberId);
    
    // Начисления и списания
    bool applyMonthlyFee(int subscriberId);
    bool applyOverlimitCharges(int subscriberId);
    bool applyPenalty(int subscriberId, double amount, const std::string& reason);
    bool applyAdjustment(int subscriberId, double amount, const std::string& reason);
    
    // Управление счетами
    Invoice* getInvoice(int invoiceId);
    Invoice* getInvoiceBySubscriberAndPeriod(int subscriberId, const std::string& period);
    std::vector<Invoice*> getInvoicesBySubscriber(int subscriberId);
    std::vector<Invoice*> getPendingInvoices();
    std::vector<Invoice*> getOverdueInvoices();
    
    bool payInvoice(int invoiceId, double amount, PaymentType paymentType);
    bool markInvoiceAsPaid(int invoiceId);
    
    // Отчеты и аналитика
    std::map<std::string, double> getRevenueByPeriod(const std::string& startPeriod, const std::string& endPeriod);
    std::vector<std::pair<int, double>> getTopDebtors(int limit = 10);
    double getTotalOutstanding();
    double getTotalRevenueForPeriod(const std::string& period);
    
    // Автоматические действия
    bool checkAndBlockDebtors();
    bool sendPaymentReminders();
    bool applyLateFees();
    
    // Уведомления
    void generateBillingNotification(int subscriberId, const std::string& message);
    
    // Восстановление и откат
    bool reverseCharge(int billingRecordId, const std::string& reason);
    bool cancelInvoice(int invoiceId, const std::string& reason);
    
    // Тестирование
    void runBillingCycleTest();
    
    // Вспомогательные методы
    static std::string getCurrentBillingPeriod();
    static std::string getNextBillingPeriod(const std::string& currentPeriod);
    static bool isValidBillingPeriod(const std::string& period);
    static int daysBetween(const std::string& date1, const std::string& date2);
};
#endif // BILLINGMANAGER_H

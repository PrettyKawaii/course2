
#ifndef CONSOLEUI_H
#define CONSOLEUI_H

// ==================== КОНСОЛЬНЫЙ ИНТЕРФЕЙС ====================
// Файл: ConsoleUI.h
// Проект: Система учета абонентов сотовой связи
// Назначение: Пользовательский интерфейс для всех ролей
// Зависимости: DataManager.h, BillingManager.h, User.h
// ==============================================================

#include <iostream>
#include <string>
#include <memory>
#include "DataManager.h"
#include "BillingManager.h"
#include "User.h"
#include "InputValidator.h"

class ConsoleUI {
private:
    DataManager& dataManager;
    BillingManager& billingManager;
    User* currentUser;
    
    // Общие методы
    void clearScreen();
    void pause();
    void printHeader(const std::string& title);
    void printMenu(const std::vector<std::string>& options);
    
    // Методы аутентификации
    bool authenticate();
    void logout();
    
    // Основные циклы для разных ролей
    void adminLoop();
    void operatorLoop();
    void subscriberLoop();
    
    // Методы администратора
    void manageTariffs();
    void manageUsers();
    void generateReports();
    void manageServices();
    void systemSettings();
    
    // Методы оператора
    void registerSubscriber();
    void processPayment();
    void manageSubscriberServices();
    void viewSubscriberInfo();
    void changeSubscriberTariff();
    void blockUnblockSubscriber();
    
    // Методы абонента
    void viewBalance();
    void viewTariff();
    void viewPaymentHistory();
    void topUpBalance();
    void viewServiceUsage();
    void changePassword();
    void viewInvoices();
    
    // Вспомогательные методы
    void displaySubscriberInfo(int subscriberId);
    void displayTariffInfo(int tariffId);
    void displayUserInfo(int userId);
    
    // Методы ввода с валидацией
    std::string inputString(const std::string& prompt, size_t maxLength = 255);
    int inputInt(const std::string& prompt, int min = INT_MIN, int max = INT_MAX);
    double inputDouble(const std::string& prompt, double min = -1e9, double max = 1e9);
    std::string inputPhoneNumber(const std::string& prompt);
    std::string inputDate(const std::string& prompt);
    std::string inputPassword(const std::string& prompt);
    
public:
    ConsoleUI(DataManager& dm, BillingManager& bm);
    ~ConsoleUI();
    
    void run();
    void showWelcomeScreen();
    void showLoginScreen();
    void showMainMenu();
    
    // Публичные методы для тестирования
    void testAllFeatures();
};

#endif // CONSOLEUI_H

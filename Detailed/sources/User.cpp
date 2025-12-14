// ==================== РЕАЛИЗАЦИЯ КЛАССОВ ПОЛЬЗОВАТЕЛЕЙ ====================
// Файл: User.cpp
// Проект: Система учета абонентов сотовой связи
// Назначение: Реализация методов иерархии пользователей
// Зависимости: User.h, Enums.h, iostream
// ==========================================================================

#include "../headers/User.h"
#include <iostream>
#include <sstream>
#include <vector>

// --- РЕАЛИЗАЦИЯ USER ---
User::User(int id, std::string login, std::string passHash, UserRole role)
    : id(id), login(login), passwordHash(passHash), role(role) {
}

User::~User() {
    // Виртуальный деструктор для корректного удаления наследников
}

int User::getId() const { return id; }
std::string User::getLogin() const { return login; }
UserRole User::getRole() const { return role; }

bool User::authenticate(const std::string& inputPass) const {
    return passwordHash == inputPass;
}

std::string User::toFileString() const {
    std::ostringstream oss;
    oss << id << "|" << login << "|" << passwordHash << "|"
        << static_cast<int>(role);
    return oss.str();
}

// --- РЕАЛИЗАЦИЯ ADMINISTRATOR ---
Administrator::Administrator(int id, std::string login, std::string passHash)
    : User(id, login, passHash, UserRole::ADMINISTRATOR) {
}

void Administrator::displayMenu() {
    std::cout << "\n=== ПАНЕЛЬ АДМИНИСТРАТОРА ===\n";
    std::cout << "1. Управление тарифами\n";
    std::cout << "2. Управление пользователями\n";
    std::cout << "3. Формирование отчетов\n";
    std::cout << "4. Управление дополнительными услугами\n";
    std::cout << "5. Выход\n";
}

// --- РЕАЛИЗАЦИЯ OPERATOR ---
Operator::Operator(int id, std::string login, std::string passHash)
    : User(id, login, passHash, UserRole::OPERATOR) {
}

void Operator::displayMenu() {
    std::cout << "\n=== ПАНЕЛЬ ОПЕРАТОРА ===\n";
    std::cout << "1. Регистрация нового абонента\n";
    std::cout << "2. Обработка платежей\n";
    std::cout << "3. Управление услугами абонента\n";
    std::cout << "4. Просмотр информации об абонентах\n";
    std::cout << "5. Выход\n";
}

// --- РЕАЛИЗАЦИЯ SUBSCRIBERUSER ---
SubscriberUser::SubscriberUser(int id, std::string login, std::string passHash, int subId)
    : User(id, login, passHash, UserRole::SUBSCRIBER_USER), subscriberId(subId) {
}

void SubscriberUser::displayMenu() {
    std::cout << "\n=== ЛИЧНЫЙ КАБИНЕТ АБОНЕНТА ===\n";
    std::cout << "1. Просмотр баланса\n";
    std::cout << "2. Просмотр тарифа\n";
    std::cout << "3. История платежей\n";
    std::cout << "4. Пополнить счет\n";
    std::cout << "5. Выход\n";
}

int SubscriberUser::getSubscriberId() const {
    return subscriberId;
}

std::string SubscriberUser::toFileString() const {
    std::ostringstream oss;
    oss << id << "|" << login << "|" << passwordHash << "|"
        << static_cast<int>(role) << "|" << subscriberId;
    return oss.str();
}

// --- РЕАЛИЗАЦИЯ СТАТИЧЕСКОГО МЕТОДА ---
// (размещаем здесь, так как требуется полное определение классов)
User* User::fromFileString(const std::string& str) {
    std::istringstream iss(str);
    std::string token;
    std::vector<std::string> tokens;

    while (std::getline(iss, token, '|')) {
        tokens.push_back(token);
    }

    if (tokens.size() < 4) {
        return nullptr;
    }

    int id = std::stoi(tokens[0]);
    std::string login = tokens[1];
    std::string passHash = tokens[2];
    UserRole role = static_cast<UserRole>(std::stoi(tokens[3]));

    switch (role) {
    case UserRole::ADMINISTRATOR:
        return new Administrator(id, login, passHash);
    case UserRole::OPERATOR:
        return new Operator(id, login, passHash);
    case UserRole::SUBSCRIBER_USER: {
        int subscriberId = (tokens.size() > 4) ? std::stoi(tokens[4]) : -1;
        return new SubscriberUser(id, login, passHash, subscriberId);
    }
    default:
        return nullptr;
    }
}
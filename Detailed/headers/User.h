#ifndef USER_H
#define USER_H

// ==================== КЛАССЫ ПОЛЬЗОВАТЕЛЕЙ ====================
// Файл: User.h
// Проект: Система учета абонентов сотовой связи
// Назначение: Иерархия пользователей системы
// Зависимости: Enums.h
// ==============================================================

#include <string>
#include "Enums.h"

// --- АБСТРАКТНЫЙ БАЗОВЫЙ КЛАСС ---
class User {
protected:
    int id;
    std::string login;
    std::string passwordHash;
    UserRole role;

public:
    User(int id, std::string login, std::string passHash, UserRole role);
    virtual ~User();

    // Геттеры
    int getId() const;
    std::string getLogin() const;
    UserRole getRole() const;

    // Аутентификация
    bool authenticate(const std::string& inputPass) const;

    // Абстрактный метод (полиморфизм)
    virtual void displayMenu() = 0;

    // Сериализация для сохранения в файл
    virtual std::string toFileString() const;

    // Статический метод для создания из строки
    static User* fromFileString(const std::string& str);
};

// --- КЛАСС АДМИНИСТРАТОРА ---
class Administrator : public User {
public:
    Administrator(int id, std::string login, std::string passHash);
    void displayMenu() override;
};

// --- КЛАСС ОПЕРАТОРА ---
class Operator : public User {
public:
    Operator(int id, std::string login, std::string passHash);
    void displayMenu() override;
};

// --- КЛАСС ПОЛЬЗОВАТЕЛЯ-АБОНЕНТА ---
// (отдельный пользователь системы, привязанный к абоненту)
class SubscriberUser : public User {
private:
    int subscriberId; // Связь с клиентом в DataClasses

public:
    SubscriberUser(int id, std::string login, std::string passHash, int subId);
    
    void displayMenu() override;
    int getSubscriberId() const;
    
    // Переопределение сериализации
    std::string toFileString() const override;
};

#endif // USER_H
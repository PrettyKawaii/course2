#ifndef INPUTVALIDATOR_H
#define INPUTVALIDATOR_H

#include <string>
#include <chrono>
#include <ctime>
#include <regex>
#include <iomanip>
#include <sstream>

class InputValidator {
public:
    // Проверка номера телефона (9 цифр)
    static bool isValidPhoneNumber(const std::string& phone);

    // Проверка суммы (>0 и ≤1,000,000)
    static bool isValidAmount(double amount);
    static bool isValidAmountString(const std::string& amountStr);

    // Проверка имени (не пустое, ≤50 символов)
    static bool isValidName(const std::string& name);

    // Проверка, что строка не пустая и ≤ maxLength
    static bool isValidString(const std::string& str, size_t maxLength = 255);

    // Проверка возраста (18+ лет)
    static bool isAdult(int year, int month, int day);
    static bool isAdult(const std::string& birthDate);

    // Проверка формата даты YYYY-MM-DD
    static bool isValidDateFormat(const std::string& date);

    // Проверка, что дата не в будущем
    static bool isDateNotInFuture(const std::string& date);

    // Проверка паспортных данных
    static bool isValidPassport(const std::string& passport);

    // Проверка ID (положительное число)
    static bool isValidId(int id);
    static bool isValidIdString(const std::string& idStr);

    // Проверка email
    static bool isValidEmail(const std::string& email);

    // Проверка пароля (минимум 6 символов)
    static bool isValidPassword(const std::string& password);

    // Преобразование строки в double/int с валидацией
    static bool tryParseDouble(const std::string& str, double& result);
    static bool tryParseInt(const std::string& str, int& result);

    // Очистка номера телефона от разделителей
    static std::string cleanPhoneNumber(const std::string& phone);

    // Форматирование суммы
    static std::string formatAmount(double amount);

    // Получение текущего года
    static int getCurrentYear();

    // Проверка, является ли год високосным
    static bool isLeapYear(int year);

    // Проверка корректности даты
    static bool isValidDate(int year, int month, int day);

    // Обрезка пробелов
    static std::string trim(const std::string& str);

private:
    static bool isDigitsOnly(const std::string& str);
    static int calculateAge(int year, int month, int day);
};

#endif // INPUTVALIDATOR_H
// ==================== РЕАЛИЗАЦИЯ ВАЛИДАТОРА ВВОДА ====================
// Файл: InputValidator.cpp
// Проект: Система учета абонентов сотовой связи
// =====================================================================

#define _CRT_SECURE_NO_WARNINGS
#include "../headers/InputValidator.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <regex>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <vector>
#include <locale>

using namespace std;
using namespace std::chrono;

// ==================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====================

std::string InputValidator::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r\f\v");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r\f\v");
    return str.substr(first, (last - first + 1));
}

bool InputValidator::isDigitsOnly(const std::string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

int InputValidator::calculateAge(int year, int month, int day) {
    auto now = system_clock::now();
    time_t now_time = system_clock::to_time_t(now);
    tm local_tm;

#ifdef _WIN32
    localtime_s(&local_tm, &now_time);
#else
    localtime_r(&now_time, &local_tm);
#endif

    int currentYear = local_tm.tm_year + 1900;
    int currentMonth = local_tm.tm_mon + 1;
    int currentDay = local_tm.tm_mday;

    int age = currentYear - year;

    if (currentMonth < month || (currentMonth == month && currentDay < day)) {
        age--;
    }

    return age;
}

// ==================== ОСНОВНЫЕ МЕТОДЫ ВАЛИДАЦИИ ====================

bool InputValidator::isValidPhoneNumber(const std::string& phone) {
    string cleanPhone = cleanPhoneNumber(phone);
    return cleanPhone.length() == 9 && isDigitsOnly(cleanPhone);
}

bool InputValidator::isValidAmount(double amount) {
    return amount > 0.0 && amount <= 1000000.0;
}

bool InputValidator::isValidAmountString(const std::string& amountStr) {
    double amount;
    return tryParseDouble(amountStr, amount) && isValidAmount(amount);
}

bool InputValidator::isValidName(const std::string& name) {
    string trimmed = trim(name);
    if (trimmed.empty() || trimmed.length() > 50) {
        return false;
    }

    // Разрешаем буквы, пробелы, дефисы и апострофы
    for (char c : trimmed) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (!(isalpha(uc) || c == ' ' || c == '-' || c == '\'')) {
            // Для кириллицы - дополнительная проверка
            if (uc >= 192) { // Начало кириллицы в разных кодировках
                continue;
            }
            return false;
        }
    }

    return true;
}

bool InputValidator::isValidString(const std::string& str, size_t maxLength) {
    string trimmed = trim(str);
    return !trimmed.empty() && trimmed.length() <= maxLength;
}

bool InputValidator::isAdult(int year, int month, int day) {
    return calculateAge(year, month, day) >= 18;
}

bool InputValidator::isAdult(const std::string& birthDate) {
    if (!isValidDateFormat(birthDate)) {
        return false;
    }

    istringstream iss(birthDate);
    int year, month, day;
    char dash1, dash2;

    if (!(iss >> year >> dash1 >> month >> dash2 >> day) ||
        dash1 != '-' || dash2 != '-') {
        return false;
    }

    // Проверяем, что дата реально существует
    if (!isValidDate(year, month, day)) {
        return false;
    }

    return isAdult(year, month, day);
}

bool InputValidator::isValidDateFormat(const std::string& date) {
    // Проверка формата YYYY-MM-DD
    regex datePattern(R"(^\d{4}-(0[1-9]|1[0-2])-(0[1-9]|[12][0-9]|3[01])$)");
    if (!regex_match(date, datePattern)) {
        return false;
    }

    // Дополнительная проверка существования даты
    istringstream iss(date);
    int year, month, day;
    char dash1, dash2;

    if (!(iss >> year >> dash1 >> month >> dash2 >> day)) {
        return false;
    }

    return isValidDate(year, month, day);
}

bool InputValidator::isDateNotInFuture(const std::string& date) {
    if (!isValidDateFormat(date)) {
        return false;
    }

    istringstream iss(date);
    int year, month, day;
    char dash1, dash2;

    if (!(iss >> year >> dash1 >> month >> dash2 >> day)) {
        return false;
    }

    // Получаем текущую дату
    auto now = system_clock::now();
    time_t now_time = system_clock::to_time_t(now);
    tm local_tm;

#ifdef _WIN32
    localtime_s(&local_tm, &now_time);
#else
    localtime_r(&now_time, &local_tm);
#endif

    int currentYear = local_tm.tm_year + 1900;
    int currentMonth = local_tm.tm_mon + 1;
    int currentDay = local_tm.tm_mday;

    // Сравниваем
    if (year > currentYear) return false;
    if (year == currentYear && month > currentMonth) return false;
    if (year == currentYear && month == currentMonth && day > currentDay) return false;

    return true;
}

bool InputValidator::isValidPassport(const std::string& passport) {
    string trimmed = trim(passport);
    if (trimmed.empty() || trimmed.length() > 20) {
        return false;
    }

    // Паспорт может содержать буквы, цифры, пробелы, дефисы и кириллицу
    for (char c : trimmed) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (!(isalnum(uc) || c == ' ' || c == '-' || uc >= 192)) {
            return false;
        }
    }

    return true;
}

bool InputValidator::isValidId(int id) {
    return id > 0;
}

bool InputValidator::isValidIdString(const std::string& idStr) {
    int id;
    return tryParseInt(idStr, id) && isValidId(id);
}

bool InputValidator::isValidEmail(const std::string& email) {
    // Более гибкое регулярное выражение для email
    regex emailPattern(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");

    // Разрешаем односимвольные домены верхнего уровня (например, .com, но не .c)
    // На практике домены верхнего уровня всегда минимум 2 символа
    if (!regex_match(email, emailPattern)) {
        return false;
    }

    // Проверяем, что домен верхнего уровня минимум 2 символа
    size_t atPos = email.find('@');
    if (atPos == string::npos) return false;

    string domain = email.substr(atPos + 1);
    size_t lastDot = domain.find_last_of('.');
    if (lastDot == string::npos || lastDot == domain.length() - 1) return false;

    string tld = domain.substr(lastDot + 1);
    return tld.length() >= 2;
}

bool InputValidator::isValidPassword(const std::string& password) {
    return password.length() >= 6;
}

bool InputValidator::tryParseDouble(const std::string& str, double& result) {
    string trimmed = trim(str);
    if (trimmed.empty()) return false;

    // Проверяем, что строка содержит только цифры, одну точку и, возможно, знак минус в начале
    bool hasDecimalPoint = false;
    bool hasDigit = false;

    for (size_t i = 0; i < trimmed.length(); i++) {
        char c = trimmed[i];

        if (i == 0 && c == '-') {
            continue; // Знак минус в начале разрешен
        }

        if (c == '.') {
            if (hasDecimalPoint) return false; // Больше одной точки
            hasDecimalPoint = true;
        }
        else if (!isdigit(static_cast<unsigned char>(c))) {
            return false; // Не цифра
        }
        else {
            hasDigit = true;
        }
    }

    if (!hasDigit) return false; // Нет ни одной цифры

    try {
        // Используем istringstream для надежного парсинга
        istringstream iss(trimmed);
        iss.imbue(locale("C")); // Устанавливаем локаль C для точки как разделителя

        if (!(iss >> result)) {
            return false;
        }

        // Проверяем, что весь ввод был обработан
        string leftover;
        if (iss >> leftover) {
            return false;
        }

        return true;
    }
    catch (const exception&) {
        return false;
    }
}

bool InputValidator::tryParseInt(const std::string& str, int& result) {
    string trimmed = trim(str);
    if (trimmed.empty()) return false;

    // Проверяем, что строка содержит только цифры и, возможно, знак минус в начале
    for (size_t i = 0; i < trimmed.length(); i++) {
        char c = trimmed[i];

        if (i == 0 && c == '-') {
            continue;
        }

        if (!isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }

    try {
        istringstream iss(trimmed);
        iss.imbue(locale("C"));

        if (!(iss >> result)) {
            return false;
        }

        string leftover;
        if (iss >> leftover) {
            return false;
        }

        return true;
    }
    catch (const exception&) {
        return false;
    }
}

std::string InputValidator::cleanPhoneNumber(const std::string& phone) {
    string result;
    for (char c : phone) {
        if (isdigit(static_cast<unsigned char>(c))) {
            result += c;
        }
    }
    return result;
}

std::string InputValidator::formatAmount(double amount) {
    ostringstream oss;
    oss << fixed << setprecision(2) << amount;
    return oss.str();
}

int InputValidator::getCurrentYear() {
    auto now = system_clock::now();
    time_t now_time = system_clock::to_time_t(now);
    tm local_tm;

#ifdef _WIN32
    localtime_s(&local_tm, &now_time);
#else
    localtime_r(&now_time, &local_tm);
#endif

    return local_tm.tm_year + 1900;
}

bool InputValidator::isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool InputValidator::isValidDate(int year, int month, int day) {
    if (year < 1900 || year > getCurrentYear() + 1) return false; // +1 для будущих дат
    if (month < 1 || month > 12) return false;

    // Проверяем количество дней в месяце
    int daysInMonth;
    switch (month) {
    case 2:
        daysInMonth = isLeapYear(year) ? 29 : 28;
        break;
    case 4: case 6: case 9: case 11:
        daysInMonth = 30;
        break;
    default:
        daysInMonth = 31;
        break;
    }

    return day >= 1 && day <= daysInMonth;
}
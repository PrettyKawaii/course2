#ifndef UTILS_H
#define UTILS_H

// ==================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====================
// Файл: Utils.h
// Проект: Система учета абонентов сотовой связи
// Назначение: Общие утилиты для работы с датами, строками и т.д.
// =================================================================

#include <string>
#include <sstream>
#include <iomanip>
#include <ctime>

// Получение текущей даты и времени в формате YYYY-MM-DD HH:MM:SS
std::string getCurrentDateTime();

// Преобразование числа в строку с фиксированной точностью
template<typename T>
std::string toStringWithPrecision(const T value, const int precision = 2) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(precision) << value;
    return out.str();
}

#endif // UTILS_H
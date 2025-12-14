// ==================== РЕАЛИЗАЦИЯ УТИЛИТ ====================
// Файл: Utils.cpp
// Проект: Система учета абонентов сотовой связи
// Зависимости: Utils.h
// ===========================================================

#include "../headers/Utils.h"

std::string getCurrentDateTime() {
    std::time_t now = std::time(0);
    std::tm ltm;

#ifdef _WIN32
    // Windows версия
    localtime_s(&ltm, &now);
#else
    // POSIX версия (Linux, macOS)
    localtime_r(&now, &ltm);
#endif

    std::ostringstream oss;
    oss << 1900 + ltm.tm_year << "-"
        << std::setw(2) << std::setfill('0') << 1 + ltm.tm_mon << "-"
        << std::setw(2) << std::setfill('0') << ltm.tm_mday << " "
        << std::setw(2) << std::setfill('0') << ltm.tm_hour << ":"
        << std::setw(2) << std::setfill('0') << ltm.tm_min << ":"
        << std::setw(2) << std::setfill('0') << ltm.tm_sec;
    return oss.str();
}
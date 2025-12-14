#ifndef ENUMS_H
#define ENUMS_H

// ==================== ПЕРЕЧИСЛЕНИЯ ПРОЕКТА ====================
// Файл: Enums.h
// Проект: Система учета абонентов сотовой связи
// Назначение: Все перечисления для типобезопасности
// ==============================================================

enum class ServiceCategory {
    VOICE_CALL,
    SMS_MMS,
    MOBILE_DATA,
    VALUE_ADDED
};

enum class TariffState {
    AVAILABLE,
    DISCONTINUED,
    PROMOTIONAL
};

enum class SubscriberState {
    SUBSCRIBER_REGISTERED,
    SUBSCRIBER_VERIFIED,
    SUBSCRIBER_INACTIVE,
    SUBSCRIBER_TERMINATED
};

enum class PaymentType {
    CASH,
    BANK_CARD,
    E_WALLET,
    DIRECT_DEBIT
};

enum class BillingEvent {
    RENEWAL,
    OVERLIMIT,
    PENALTY,
    ADJUSTMENT
};

enum class UserRole {
    ADMINISTRATOR,
    OPERATOR,
    SUBSCRIBER_USER
};

#endif // ENUMS_H
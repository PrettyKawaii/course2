#include "../headers/DataManager.h"
#include <iostream>
#include <filesystem>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <functional>
#include <cctype>
#include <chrono>

using namespace std;
namespace fs = filesystem;

// Инициализация статического члена
DataManager* DataManager::instance = nullptr;

// ==================== КОНСТРУКТОР И СИНГЛТОН ====================

DataManager::DataManager() {
    // Инициализация путей к файлам
    fs::path dataDir = "data";
    usersFilePath = dataDir / "users.txt";
    tariffsFilePath = dataDir / "tariffs.txt";
    subscribersFilePath = dataDir / "subscribers.txt";
    paymentsFilePath = dataDir / "payments.txt";
}

DataManager::~DataManager() {
    saveAll();
}

DataManager& DataManager::getInstance() {
    if (!instance) {
        instance = new DataManager();
    }
    return *instance;
}

// ==================== ИНИЦИАЛИЗАЦИЯ И СОХРАНЕНИЕ ====================

bool DataManager::initialize() {
    // Создаем директории, если их нет
    fs::create_directories("data");
    
    // Загружаем все данные
    bool success = true;
    
    if (!loadUsers()) {
        cout << "Предупреждение: не удалось загрузить пользователей" << endl;
        success = false;
    }
    
    if (!loadTariffs()) {
        cout << "Предупреждение: не удалось загрузить тарифы" << endl;
        success = false;
    }
    
    if (!loadSubscribers()) {
        cout << "Предупреждение: не удалось загрузить абонентов" << endl;
        success = false;
    }
    
    if (!loadPayments()) {
        cout << "Предупреждение: не удалось загрузить платежи" << endl;
        success = false;
    }
    
    // Обновляем счетчики ID
    updateNextIds();
    
    // Обновляем кэши
    updateCaches();
    
    return success;
}

bool DataManager::saveAll() {
    bool success = true;
    
    if (!saveUsers()) success = false;
    if (!saveTariffs()) success = false;
    if (!saveSubscribers()) success = false;
    if (!savePayments()) success = false;
    
    return success;
}

// ==================== ЗАГРУЗКА ДАННЫХ ====================

bool DataManager::loadUsers() {
    ifstream file(usersFilePath);
    if (!file.is_open()) {
        return false; // Файл может не существовать
    }
    
    users.clear();
    string line;
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        try {
            User* user = User::fromFileString(line);
            if (user) {
                users.emplace_back(user);
            }
        } catch (const exception& e) {
            cerr << "Ошибка загрузки пользователя: " << e.what() << endl;
        }
    }
    
    file.close();
    return true;
}

bool DataManager::loadTariffs() {
    ifstream file(tariffsFilePath);
    if (!file.is_open()) {
        return false;
    }
    
    tariffs.clear();
    string line;
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        try {
            tariffs.push_back(Tariff::fromFileString(line));
        } catch (const exception& e) {
            cerr << "Ошибка загрузки тарифа: " << e.what() << endl;
        }
    }
    
    file.close();
    return true;
}

bool DataManager::loadSubscribers() {
    ifstream file(subscribersFilePath);
    if (!file.is_open()) {
        return false;
    }
    
    subscribers.clear();
    string line;
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        try {
            subscribers.push_back(Subscriber::fromFileString(line));
        } catch (const exception& e) {
            cerr << "Ошибка загрузки абонента: " << e.what() << endl;
        }
    }
    
    file.close();
    return true;
}

bool DataManager::loadPayments() {
    ifstream file(paymentsFilePath);
    if (!file.is_open()) {
        return false;
    }
    
    payments.clear();
    string line;
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        try {
            payments.push_back(Payment::fromFileString(line));
        } catch (const exception& e) {
            cerr << "Ошибка загрузки платежа: " << e.what() << endl;
        }
    }
    
    file.close();
    return true;
}

// ==================== СОХРАНЕНИЕ ДАННЫХ ====================

bool DataManager::saveUsers() {
    ofstream file(usersFilePath);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла пользователей для записи" << endl;
        return false;
    }
    
    for (const auto& user : users) {
        file << user->toFileString() << endl;
    }
    
    file.close();
    return true;
}

bool DataManager::saveTariffs() {
    ofstream file(tariffsFilePath);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла тарифов для записи" << endl;
        return false;
    }
    
    for (const auto& tariff : tariffs) {
        file << tariff.toFileString() << endl;
    }
    
    file.close();
    return true;
}

bool DataManager::saveSubscribers() {
    ofstream file(subscribersFilePath);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла абонентов для записи" << endl;
        return false;
    }
    
    for (const auto& subscriber : subscribers) {
        file << subscriber.toFileString() << endl;
    }
    
    file.close();
    return true;
}

bool DataManager::savePayments() {
    ofstream file(paymentsFilePath);
    if (!file.is_open()) {
        cerr << "Ошибка открытия файла платежей для записи" << endl;
        return false;
    }
    
    for (const auto& payment : payments) {
        file << payment.toFileString() << endl;
    }
    
    file.close();
    return true;
}

// ==================== ОБНОВЛЕНИЕ ID И КЭШЕЙ ====================

void DataManager::updateNextIds() {
    nextUserId = 1;
    nextTariffId = 1;
    nextSubscriberId = 1;
    nextPaymentId = 1;
    
    for (const auto& user : users) {
        if (user->getId() >= nextUserId) {
            nextUserId = user->getId() + 1;
        }
    }
    
    for (const auto& tariff : tariffs) {
        if (tariff.getId() >= nextTariffId) {
            nextTariffId = tariff.getId() + 1;
        }
    }
    
    for (const auto& subscriber : subscribers) {
        if (subscriber.getId() >= nextSubscriberId) {
            nextSubscriberId = subscriber.getId() + 1;
        }
    }
    
    for (const auto& payment : payments) {
        if (payment.getId() >= nextPaymentId) {
            nextPaymentId = payment.getId() + 1;
        }
    }
}

void DataManager::updateCaches() {
    userIdCache.clear();
    subscriberIdCache.clear();
    userLoginCache.clear();
    subscriberPhoneCache.clear();
    
    for (const auto& user : users) {
        userIdCache[user->getId()] = user.get();
        userLoginCache[user->getLogin()] = user.get();
    }
    
    for (auto& subscriber : subscribers) {
        subscriberIdCache[subscriber.getId()] = &subscriber;
        subscriberPhoneCache[subscriber.getPhoneNumber()] = &subscriber;
    }
}

// ==================== ГЕНЕРАЦИЯ ID ====================

int DataManager::generateUserId() {
    return nextUserId++;
}

int DataManager::generateTariffId() {
    return nextTariffId++;
}

int DataManager::generateSubscriberId() {
    return nextSubscriberId++;
}

int DataManager::generatePaymentId() {
    return nextPaymentId++;
}

// ==================== ПРОВЕРКИ УНИКАЛЬНОСТИ ====================

bool DataManager::isLoginUnique(const string& login) const {
    return userLoginCache.find(login) == userLoginCache.end();
}

bool DataManager::isPhoneUnique(const string& phone) const {
    return subscriberPhoneCache.find(phone) == subscriberPhoneCache.end();
}

bool DataManager::isPassportUnique(const string& passport) const {
    for (const auto& subscriber : subscribers) {
        if (subscriber.getPassportNumber() == passport) {
            return false;
        }
    }
    return true;
}

// ==================== УПРАВЛЕНИЕ ПОЛЬЗОВАТЕЛЯМИ ====================

User* DataManager::createUser(const UserData& data) {
    if (!validateUserData(data)) {
        return nullptr;
    }
    
    if (!isLoginUnique(data.login)) {
        return nullptr;
    }
    
    unique_ptr<User> user;
    
    switch (data.role) {
        case UserRole::ADMINISTRATOR:
            user = make_unique<Administrator>(
                generateUserId(), data.login, data.password);
            break;
            
        case UserRole::OPERATOR:
            user = make_unique<Operator>(
                generateUserId(), data.login, data.password);
            break;
            
        case UserRole::SUBSCRIBER_USER:
            if (data.subscriberId <= 0) {
                return nullptr;
            }
            user = make_unique<SubscriberUser>(
                generateUserId(), data.login, data.password, data.subscriberId);
            break;
            
        default:
            return nullptr;
    }
    
    User* userPtr = user.get();
    users.push_back(move(user));
    
    // Обновляем кэш
    userIdCache[userPtr->getId()] = userPtr;
    userLoginCache[userPtr->getLogin()] = userPtr;
    
    return userPtr;
}

User* DataManager::getUserById(int id) const {
    auto it = userIdCache.find(id);
    return (it != userIdCache.end()) ? it->second : nullptr;
}

User* DataManager::getUserByLogin(const string& login) const {
    auto it = userLoginCache.find(login);
    return (it != userLoginCache.end()) ? it->second : nullptr;
}

bool DataManager::deleteUser(int id) {
    if (!canDeleteUser(id)) {
        return false;
    }
    
    auto it = find_if(users.begin(), users.end(),
        [id](const unique_ptr<User>& user) {
            return user->getId() == id;
        });
    
    if (it == users.end()) {
        return false;
    }
    
    // Удаляем из кэшей
    User* user = it->get();
    userIdCache.erase(user->getId());
    userLoginCache.erase(user->getLogin());
    
    users.erase(it);
    return true;
}

bool DataManager::updateUserPassword(int id, const string& newPasswordHash) {
    User* user = getUserById(id);
    if (!user) {
        return false;
    }
    
    // В текущей реализации User не имеет метода для изменения пароля
    // Нужно было бы добавить сеттер для passwordHash
    return false;
}

vector<User*> DataManager::getUsersByRole(UserRole role) const {
    vector<User*> result;
    for (const auto& user : users) {
        if (user->getRole() == role) {
            result.push_back(user.get());
        }
    }
    return result;
}

vector<User*> DataManager::getAllUsers() const {
    vector<User*> result;
    for (const auto& user : users) {
        result.push_back(user.get());
    }
    return result;
}

User* DataManager::authenticateUser(const string& login, const string& passwordHash) const {
    User* user = getUserByLogin(login);
    if (!user) {
        return nullptr;
    }
    
    // В реальном проекте здесь должно быть безопасное сравнение хэшей
    // В текущей реализации пароль хранится в открытом виде (требуется исправление)
    if (user->authenticate(passwordHash)) {
        return user;
    }
    
    return nullptr;
}

// ==================== УПРАВЛЕНИЕ ТАРИФАМИ ====================

Tariff* DataManager::createTariff(const TariffData& data) {
    if (!validateTariffData(data)) {
        return nullptr;
    }
    
    // Проверяем уникальность имени тарифа
    for (const auto& tariff : tariffs) {
        if (tariff.getName() == data.name) {
            return nullptr;
        }
    }
    
    Tariff tariff(
        generateTariffId(),
        data.name,
        data.monthlyFee,
        data.minutesIncluded,
        data.smsIncluded,
        data.dataIncluded,
        data.overLimitMinuteCost,
        data.overLimitSMSCost,
        data.overLimitDataCost,
        data.state
    );
    
    tariffs.push_back(move(tariff));
    return &tariffs.back();
}

Tariff* DataManager::getTariffById(int id) const {
    auto it = find_if(tariffs.begin(), tariffs.end(),
        [id](const Tariff& tariff) {
            return tariff.getId() == id;
        });
    
    return (it != tariffs.end()) ? const_cast<Tariff*>(&(*it)) : nullptr;
}

Tariff* DataManager::getTariffByName(const string& name) const {
    auto it = find_if(tariffs.begin(), tariffs.end(),
        [&name](const Tariff& tariff) {
            return tariff.getName() == name;
        });
    
    return (it != tariffs.end()) ? const_cast<Tariff*>(&(*it)) : nullptr;
}

bool DataManager::updateTariff(int id, const TariffData& data) {
    Tariff* tariff = getTariffById(id);
    if (!tariff) {
        return false;
    }
    
    if (!validateTariffData(data)) {
        return false;
    }
    
    // Проверяем уникальность имени (если изменилось)
    if (tariff->getName() != data.name) {
        Tariff* existing = getTariffByName(data.name);
        if (existing && existing->getId() != id) {
            return false;
        }
    }
    
    // Создаем новый тариф с обновленными данными
    Tariff updatedTariff(
        id,
        data.name,
        data.monthlyFee,
        data.minutesIncluded,
        data.smsIncluded,
        data.dataIncluded,
        data.overLimitMinuteCost,
        data.overLimitSMSCost,
        data.overLimitDataCost,
        data.state
    );
    
    // Заменяем старый тариф
    *tariff = updatedTariff;
    return true;
}

bool DataManager::deleteTariff(int id) {
    if (!canDeleteTariff(id)) {
        return false;
    }
    
    auto it = find_if(tariffs.begin(), tariffs.end(),
        [id](const Tariff& tariff) {
            return tariff.getId() == id;
        });
    
    if (it == tariffs.end()) {
        return false;
    }
    
    tariffs.erase(it);
    return true;
}

vector<Tariff*> DataManager::getAvailableTariffs() const {
    vector<Tariff*> result;
    for (const auto& tariff : tariffs) {
        if (tariff.getState() == TariffState::AVAILABLE) {
            result.push_back(const_cast<Tariff*>(&tariff));
        }
    }
    return result;
}

vector<Tariff*> DataManager::getTariffsByState(TariffState state) const {
    vector<Tariff*> result;
    for (const auto& tariff : tariffs) {
        if (tariff.getState() == state) {
            result.push_back(const_cast<Tariff*>(&tariff));
        }
    }
    return result;
}

vector<Tariff*> DataManager::getAllTariffs() const {
    vector<Tariff*> result;
    for (const auto& tariff : tariffs) {
        result.push_back(const_cast<Tariff*>(&tariff));
    }
    return result;
}

bool DataManager::activateTariff(int id) {
    Tariff* tariff = getTariffById(id);
    if (!tariff) {
        return false;
    }
    
    tariff->setState(TariffState::AVAILABLE);
    return true;
}

bool DataManager::deactivateTariff(int id) {
    Tariff* tariff = getTariffById(id);
    if (!tariff) {
        return false;
    }
    
    tariff->setState(TariffState::DISCONTINUED);
    return true;
}

// ==================== УПРАВЛЕНИЕ АБОНЕНТАМИ ====================

Subscriber* DataManager::createSubscriber(const SubscriberData& data, bool createUserAccount) {
    if (!validateSubscriberData(data)) {
        return nullptr;
    }
    
    if (!isPhoneUnique(data.phoneNumber)) {
        return nullptr;
    }
    
    if (!isPassportUnique(data.passportNumber)) {
        return nullptr;
    }
    
    int userId = -1;
    if (createUserAccount) {
        // Создаем учетную запись для абонента
        string login = data.phoneNumber; // Используем номер телефона как логин
        string password = data.phoneNumber.substr(0, 6); // Первые 6 цифр как пароль
        
        UserData userData;
        userData.login = login;
        userData.password = password;
        userData.role = UserRole::SUBSCRIBER_USER;
        
        User* user = createUser(userData);
        if (user) {
            userId = user->getId();
        }
    }
    
    Subscriber subscriber(
        generateSubscriberId(),
        data.firstName,
        data.lastName,
        data.phoneNumber,
        data.passportNumber,
        data.birthDate,
        data.tariffId,
        data.initialBalance,
        data.state,
        userId
    );
    
    // Создаем начальный пакет услуг на основе тарифа
    Tariff* tariff = getTariffById(data.tariffId);
    if (tariff) {
        auto package = make_unique<ServicePackage>(
            subscriber.getId(),
            tariff->getMinutesIncluded(),
            tariff->getSmsIncluded(),
            tariff->getDataIncluded()
        );
        subscriber.setServicePackage(move(package));
    }
    
    subscribers.push_back(move(subscriber));
    Subscriber* newSubscriber = &subscribers.back();
    
    // Обновляем кэш
    subscriberIdCache[newSubscriber->getId()] = newSubscriber;
    subscriberPhoneCache[newSubscriber->getPhoneNumber()] = newSubscriber;
    
    return newSubscriber;
}

Subscriber* DataManager::getSubscriberById(int id) const {
    auto it = subscriberIdCache.find(id);
    return (it != subscriberIdCache.end()) ? it->second : nullptr;
}

Subscriber* DataManager::getSubscriberByPhone(const string& phone) const {
    auto it = subscriberPhoneCache.find(phone);
    return (it != subscriberPhoneCache.end()) ? it->second : nullptr;
}

Subscriber* DataManager::getSubscriberByUserId(int userId) const {
    auto it = find_if(subscribers.begin(), subscribers.end(),
        [userId](const Subscriber& subscriber) {
            return subscriber.getUserId() == userId;
        });
    
    return (it != subscribers.end()) ? const_cast<Subscriber*>(&(*it)) : nullptr;
}

Subscriber* DataManager::getSubscriberByPassport(const string& passport) const {
    auto it = find_if(subscribers.begin(), subscribers.end(),
        [&passport](const Subscriber& subscriber) {
            return subscriber.getPassportNumber() == passport;
        });
    
    return (it != subscribers.end()) ? const_cast<Subscriber*>(&(*it)) : nullptr;
}

bool DataManager::updateSubscriber(int id, const SubscriberData& data) {
    Subscriber* subscriber = getSubscriberById(id);
    if (!subscriber) {
        return false;
    }
    
    if (!validateSubscriberData(data)) {
        return false;
    }
    
    // Проверяем уникальность телефона (если изменился)
    if (subscriber->getPhoneNumber() != data.phoneNumber) {
        if (!isPhoneUnique(data.phoneNumber)) {
            return false;
        }
        subscriberPhoneCache.erase(subscriber->getPhoneNumber());
    }
    
    // Проверяем уникальность паспорта (если изменился)
    if (subscriber->getPassportNumber() != data.passportNumber) {
        if (!isPassportUnique(data.passportNumber)) {
            return false;
        }
    }
    
    // Обновляем данные
    subscriber->setTariffId(data.tariffId);
    subscriber->setState(data.state);
    
    // Обновляем кэш
    subscriberPhoneCache[data.phoneNumber] = subscriber;
    
    return true;
}

bool DataManager::deleteSubscriber(int id) {
    if (!canDeleteSubscriber(id)) {
        return false;
    }
    
    Subscriber* subscriber = getSubscriberById(id);
    if (!subscriber) {
        return false;
    }
    
    // Удаляем связанного пользователя
    int userId = subscriber->getUserId();
    if (userId > 0) {
        deleteUser(userId);
    }
    
    // Удаляем из кэшей
    subscriberIdCache.erase(id);
    subscriberPhoneCache.erase(subscriber->getPhoneNumber());
    
    // Удаляем абонента
    auto it = find_if(subscribers.begin(), subscribers.end(),
        [id](const Subscriber& sub) {
            return sub.getId() == id;
        });
    
    if (it != subscribers.end()) {
        subscribers.erase(it);
        return true;
    }
    
    return false;
}

bool DataManager::blockSubscriber(int id) {
    Subscriber* subscriber = getSubscriberById(id);
    if (!subscriber) {
        return false;
    }
    
    subscriber->setState(SubscriberState::INACTIVE);
    return true;
}

bool DataManager::unblockSubscriber(int id) {
    Subscriber* subscriber = getSubscriberById(id);
    if (!subscriber) {
        return false;
    }
    
    subscriber->setState(SubscriberState::VERIFIED);
    return true;
}

bool DataManager::terminateSubscriber(int id) {
    Subscriber* subscriber = getSubscriberById(id);
    if (!subscriber) {
        return false;
    }
    
    subscriber->setState(SubscriberState::TERMINATED);
    return true;
}

bool DataManager::addBalance(int subscriberId, double amount) {
    if (amount <= 0) {
        return false;
    }
    
    Subscriber* subscriber = getSubscriberById(subscriberId);
    if (!subscriber) {
        return false;
    }
    
    return subscriber->addBalance(amount);
}

bool DataManager::deductBalance(int subscriberId, double amount) {
    if (amount <= 0) {
        return false;
    }
    
    Subscriber* subscriber = getSubscriberById(subscriberId);
    if (!subscriber) {
        return false;
    }
    
    return subscriber->deductBalance(amount);
}

bool DataManager::changeTariff(int subscriberId, int newTariffId) {
    Subscriber* subscriber = getSubscriberById(subscriberId);
    if (!subscriber) {
        return false;
    }
    
    Tariff* tariff = getTariffById(newTariffId);
    if (!tariff) {
        return false;
    }
    
    subscriber->setTariffId(newTariffId);
    
    // Обновляем пакет услуг
    if (subscriber->getServicePackage()) {
        subscriber->getServicePackage()->updatePackage(
            tariff->getMinutesIncluded(),
            tariff->getSmsIncluded(),
            tariff->getDataIncluded()
        );
    }
    
    return true;
}

vector<Subscriber*> DataManager::getSubscribersByTariff(int tariffId) const {
    vector<Subscriber*> result;
    for (const auto& subscriber : subscribers) {
        if (subscriber.getTariffId() == tariffId) {
            result.push_back(const_cast<Subscriber*>(&subscriber));
        }
    }
    return result;
}

vector<Subscriber*> DataManager::getSubscribersByState(SubscriberState state) const {
    vector<Subscriber*> result;
    for (const auto& subscriber : subscribers) {
        if (subscriber.getState() == state) {
            result.push_back(const_cast<Subscriber*>(&subscriber));
        }
    }
    return result;
}

vector<Subscriber*> DataManager::getActiveSubscribers() const {
    vector<Subscriber*> result;
    for (const auto& subscriber : subscribers) {
        if (subscriber.isActive()) {
            result.push_back(const_cast<Subscriber*>(&subscriber));
        }
    }
    return result;
}

vector<Subscriber*> DataManager::getBlockedSubscribers() const {
    vector<Subscriber*> result;
    for (const auto& subscriber : subscribers) {
        if (subscriber.isBlocked()) {
            result.push_back(const_cast<Subscriber*>(&subscriber));
        }
    }
    return result;
}

vector<Subscriber*> DataManager::getAllSubscribers() const {
    vector<Subscriber*> result;
    for (const auto& subscriber : subscribers) {
        result.push_back(const_cast<Subscriber*>(&subscriber));
    }
    return result;
}

// ==================== УПРАВЛЕНИЕ ПЛАТЕЖАМИ ====================

Payment* DataManager::createPayment(const PaymentData& data) {
    if (data.amount <= 0) {
        return nullptr;
    }
    
    Subscriber* subscriber = getSubscriberById(data.subscriberId);
    if (!subscriber) {
        return nullptr;
    }
    
    // Пополняем баланс абонента
    if (!subscriber->addBalance(data.amount)) {
        return nullptr;
    }
    
    Payment payment(
        generatePaymentId(),
        data.subscriberId,
        data.amount,
        data.type
    );
    
    payments.push_back(move(payment));
    return &payments.back();
}

Payment* DataManager::getPaymentById(int id) const {
    auto it = find_if(payments.begin(), payments.end(),
        [id](const Payment& payment) {
            return payment.getId() == id;
        });
    
    return (it != payments.end()) ? const_cast<Payment*>(&(*it)) : nullptr;
}

vector<Payment*> DataManager::getPaymentsBySubscriber(int subscriberId) const {
    vector<Payment*> result;
    for (const auto& payment : payments) {
        if (payment.getSubscriberId() == subscriberId) {
            result.push_back(const_cast<Payment*>(&payment));
        }
    }
    return result;
}

vector<Payment*> DataManager::getPaymentsByDateRange(const string& startDate, const string& endDate) const {
    vector<Payment*> result;
    
    for (const auto& payment : payments) {
        string date = payment.getDateTime().substr(0, 10); // Берем только дату
        
        if (date >= startDate && date <= endDate) {
            result.push_back(const_cast<Payment*>(&payment));
        }
    }
    
    return result;
}

vector<Payment*> DataManager::getPaymentsByType(PaymentType type) const {
    vector<Payment*> result;
    for (const auto& payment : payments) {
        if (payment.getType() == type) {
            result.push_back(const_cast<Payment*>(&payment));
        }
    }
    return result;
}

vector<Payment*> DataManager::getAllPayments() const {
    vector<Payment*> result;
    for (const auto& payment : payments) {
        result.push_back(const_cast<Payment*>(&payment));
    }
    return result;
}

double DataManager::getTotalPaymentsBySubscriber(int subscriberId) const {
    double total = 0.0;
    
    for (const auto& payment : payments) {
        if (payment.getSubscriberId() == subscriberId) {
            total += payment.getAmount();
        }
    }
    
    return total;
}

double DataManager::getTotalPaymentsByDateRange(const string& startDate, const string& endDate) const {
    double total = 0.0;
    
    for (const auto& payment : payments) {
        string date = payment.getDateTime().substr(0, 10);
        
        if (date >= startDate && date <= endDate) {
            total += payment.getAmount();
        }
    }
    
    return total;
}

// ==================== УПРАВЛЕНИЕ ПАКЕТАМИ УСЛУГ ====================

ServicePackage* DataManager::getServicePackage(int subscriberId) const {
    Subscriber* subscriber = getSubscriberById(subscriberId);
    return subscriber ? subscriber->getServicePackage() : nullptr;
}

bool DataManager::updateServicePackage(int subscriberId, int minutes, int sms, double data) {
    ServicePackage* package = getServicePackage(subscriberId);
    if (!package) {
        return false;
    }
    
    package->updatePackage(minutes, sms, data);
    return true;
}

bool DataManager::useMinutes(int subscriberId, int minutes) {
    ServicePackage* package = getServicePackage(subscriberId);
    return package ? package->useMinutes(minutes) : false;
}

bool DataManager::useSMS(int subscriberId, int sms) {
    ServicePackage* package = getServicePackage(subscriberId);
    return package ? package->useSMS(sms) : false;
}

bool DataManager::useData(int subscriberId, double data) {
    ServicePackage* package = getServicePackage(subscriberId);
    return package ? package->useData(data) : false;
}

bool DataManager::resetMonthlyPackage(int subscriberId) {
    Subscriber* subscriber = getSubscriberById(subscriberId);
    if (!subscriber) {
        return false;
    }
    
    Tariff* tariff = getTariffById(subscriber->getTariffId());
    if (!tariff) {
        return false;
    }
    
    ServicePackage* package = getServicePackage(subscriberId);
    if (!package) {
        // Создаем новый пакет
        auto newPackage = make_unique<ServicePackage>(
            subscriberId,
            tariff->getMinutesIncluded(),
            tariff->getSmsIncluded(),
            tariff->getDataIncluded()
        );
        subscriber->setServicePackage(move(newPackage));
    } else {
        // Обновляем существующий пакет
        package->updatePackage(
            tariff->getMinutesIncluded(),
            tariff->getSmsIncluded(),
            tariff->getDataIncluded()
        );
    }
    
    return true;
}

bool DataManager::resetAllMonthlyPackages() {
    bool success = true;
    
    for (auto& subscriber : subscribers) {
        if (!resetMonthlyPackage(subscriber.getId())) {
            success = false;
        }
    }
    
    return success;
}

// ==================== ВАЛИДАЦИЯ ====================

bool DataManager::validateSubscriberData(const SubscriberData& data) const {
    if (!InputValidator::isValidName(data.firstName)) return false;
    if (!InputValidator::isValidName(data.lastName)) return false;
    if (!InputValidator::isValidPhoneNumber(data.phoneNumber)) return false;
    if (!InputValidator::isValidPassport(data.passportNumber)) return false;
    if (!InputValidator::isAdult(data.birthDate)) return false;
    if (!InputValidator::isValidAmount(data.initialBalance)) return false;
    
    // Проверяем существование тарифа
    if (!getTariffById(data.tariffId)) return false;
    
    return true;
}

bool DataManager::validateTariffData(const TariffData& data) const {
    if (data.name.empty() || data.name.length() > 50) return false;
    if (!InputValidator::isValidAmount(data.monthlyFee)) return false;
    if (data.minutesIncluded < 0) return false;
    if (data.smsIncluded < 0) return false;
    if (data.dataIncluded < 0) return false;
    if (data.overLimitMinuteCost < 0) return false;
    if (data.overLimitSMSCost < 0) return false;
    if (data.overLimitDataCost < 0) return false;
    
    return true;
}

bool DataManager::validateUserData(const UserData& data) const {
    if (data.login.empty() || data.login.length() > 20) return false;
    if (data.password.length() < 6) return false;
    
    return true;
}

bool DataManager::isTariffInUse(int tariffId) const {
    for (const auto& subscriber : subscribers) {
        if (subscriber.getTariffId() == tariffId && subscriber.isActive()) {
            return true;
        }
    }
    return false;
}

bool DataManager::canDeleteTariff(int tariffId) const {
    return !isTariffInUse(tariffId);
}

bool DataManager::canDeleteSubscriber(int subscriberId) const {
    Subscriber* subscriber = getSubscriberById(subscriberId);
    if (!subscriber) return false;
    
    // Нельзя удалить абонента с положительным балансом
    if (subscriber->getBalance() > 0) return false;
    
    return true;
}

bool DataManager::canDeleteUser(int userId) const {
    User* user = getUserById(userId);
    if (!user) return false;
    
    // Нельзя удалить администратора, если он последний
    if (user->getRole() == UserRole::ADMINISTRATOR) {
        int adminCount = 0;
        for (const auto& u : users) {
            if (u->getRole() == UserRole::ADMINISTRATOR) {
                adminCount++;
            }
        }
        if (adminCount <= 1) return false;
    }
    
    return true;
}

// ==================== ПОИСК ====================

vector<Subscriber*> DataManager::searchSubscribersByName(const string& name) const {
    vector<Subscriber*> result;
    string searchTerm = toLower(name);
    
    for (const auto& subscriber : subscribers) {
        string fullName = toLower(subscriber.getFullName());
        string firstName = toLower(subscriber.getFirstName());
        string lastName = toLower(subscriber.getLastName());
        
        if (fullName.find(searchTerm) != string::npos ||
            firstName.find(searchTerm) != string::npos ||
            lastName.find(searchTerm) != string::npos) {
            result.push_back(const_cast<Subscriber*>(&subscriber));
        }
    }
    
    return result;
}

vector<Subscriber*> DataManager::searchSubscribersByPhone(const string& phone) const {
    vector<Subscriber*> result;
    string cleanPhone = InputValidator::cleanPhoneNumber(phone);
    
    for (const auto& subscriber : subscribers) {
        string subscriberPhone = InputValidator::cleanPhoneNumber(subscriber.getPhoneNumber());
        
        if (subscriberPhone.find(cleanPhone) != string::npos) {
            result.push_back(const_cast<Subscriber*>(&subscriber));
        }
    }
    
    return result;
}

vector<Subscriber*> DataManager::searchSubscribersByPassport(const string& passport) const {
    vector<Subscriber*> result;
    string searchTerm = toLower(passport);
    
    for (const auto& subscriber : subscribers) {
        string subscriberPassport = toLower(subscriber.getPassportNumber());
        
        if (subscriberPassport.find(searchTerm) != string::npos) {
            result.push_back(const_cast<Subscriber*>(&subscriber));
        }
    }
    
    return result;
}

// ==================== СТАТИСТИКА И ОТЧЕТЫ ====================

DataManager::Statistics DataManager::getStatistics() const {
    Statistics stats;
    
    stats.totalUsers = users.size();
    stats.totalSubscribers = subscribers.size();
    stats.totalTariffs = tariffs.size();
    stats.totalPayments = payments.size();
    
    stats.activeSubscribers = getActiveSubscribers().size();
    stats.blockedSubscribers = getBlockedSubscribers().size();
    
    stats.totalBalance = 0.0;
    stats.totalMonthlyRevenue = 0.0;
    
    for (const auto& subscriber : subscribers) {
        stats.totalBalance += subscriber.getBalance();
    }
    
    for (const auto& tariff : tariffs) {
        int subscriberCount = getSubscribersByTariff(tariff.getId()).size();
        stats.subscribersPerTariff[tariff.getId()] = subscriberCount;
        stats.totalMonthlyRevenue += tariff.getMonthlyFee() * subscriberCount;
    }
    
    for (const auto& payment : payments) {
        stats.paymentsByType[payment.getType()]++;
    }
    
    return stats;
}

map<string, int> DataManager::getMonthlySubscriptions(int year, int month) const {
    map<string, int> result;
    
    // Форматируем дату для поиска
    ostringstream oss;
    oss << year << "-" << setw(2) << setfill('0') << month;
    string monthPrefix = oss.str();
    
    for (const auto& subscriber : subscribers) {
        // Здесь нужно анализировать дату регистрации абонента
        // В текущей реализации нет поля даты регистрации
        // Можно использовать дату рождения или добавить новое поле
    }
    
    return result;
}

map<int, double> DataManager::getTopBalances(int limit) const {
    // Создаем вектор пар (id, баланс) для сортировки
    vector<pair<int, double>> balances;
    for (const auto& subscriber : subscribers) {
        if (subscriber.getBalance() > 0) {
            balances.emplace_back(subscriber.getId(), subscriber.getBalance());
        }
    }
    
    // Сортируем по убыванию баланса
    sort(balances.begin(), balances.end(),
        [](const pair<int, double>& a, const pair<int, double>& b) {
            return a.second > b.second;
        });
    
    // Берем первые limit элементов
    map<int, double> result;
    int count = 0;
    for (const auto& [id, balance] : balances) {
        if (count >= limit) break;
        result[id] = balance;
        count++;
    }
    
    return result;
}

vector<pair<int, double>> DataManager::getDebtors() const {
    vector<pair<int, double>> debtors;
    
    for (const auto& subscriber : subscribers) {
        if (subscriber.getBalance() < 0) {
            debtors.emplace_back(subscriber.getId(), subscriber.getBalance());
        }
    }
    
    // Сортируем по возрастанию долга (самые большие долги сначала)
    sort(debtors.begin(), debtors.end(),
        [](const pair<int, double>& a, const pair<int, double>& b) {
            return a.second < b.second;
        });
    
    return debtors;
}

// ==================== СИСТЕМНЫЕ МЕТОДЫ ====================

bool DataManager::exportToCsv(const string& filePath) const {
    ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }
    
    // Экспортируем абонентов
    file << "ID,Имя,Фамилия,Телефон,Паспорт,Дата рождения,ID тарифа,Баланс,Статус,ID пользователя\n";
    for (const auto& subscriber : subscribers) {
        file << subscriber.getId() << ","
             << subscriber.getFirstName() << ","
             << subscriber.getLastName() << ","
             << subscriber.getPhoneNumber() << ","
             << subscriber.getPassportNumber() << ","
             << subscriber.getBirthDate() << ","
             << subscriber.getTariffId() << ","
             << subscriber.getBalance() << ","
             << static_cast<int>(subscriber.getState()) << ","
             << subscriber.getUserId() << "\n";
    }
    
    file.close();
    return true;
}

bool DataManager::importFromCsv(const string& filePath) {
    ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }
    
    string line;
    getline(file, line); // Пропускаем заголовок
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        try {
            // Парсим CSV строку
            istringstream iss(line);
            string token;
            vector<string> tokens;
            
            while (getline(iss, token, ',')) {
                tokens.push_back(token);
            }
            
            if (tokens.size() >= 10) {
                SubscriberData data;
                data.firstName = tokens[1];
                data.lastName = tokens[2];
                data.phoneNumber = tokens[3];
                data.passportNumber = tokens[4];
                data.birthDate = tokens[5];
                data.tariffId = stoi(tokens[6]);
                data.initialBalance = stod(tokens[7]);
                data.state = static_cast<SubscriberState>(stoi(tokens[8]));
                
                createSubscriber(data, false);
            }
        } catch (const exception& e) {
            cerr << "Ошибка импорта строки: " << e.what() << endl;
        }
    }
    
    file.close();
    return true;
}

bool DataManager::backupData(const string& backupPath) const {
    try {
        fs::create_directories(backupPath);
        
        fs::copy_file(usersFilePath, backupPath + "/users.txt", fs::copy_options::overwrite_existing);
        fs::copy_file(tariffsFilePath, backupPath + "/tariffs.txt", fs::copy_options::overwrite_existing);
        fs::copy_file(subscribersFilePath, backupPath + "/subscribers.txt", fs::copy_options::overwrite_existing);
        fs::copy_file(paymentsFilePath, backupPath + "/payments.txt", fs::copy_options::overwrite_existing);
        
        return true;
    } catch (const exception& e) {
        cerr << "Ошибка резервного копирования: " << e.what() << endl;
        return false;
    }
}

bool DataManager::restoreData(const string& backupPath) {
    try {
        if (!fs::exists(backupPath)) {
            return false;
        }
        
        // Очищаем текущие данные
        clearAllData();
        
        // Копируем файлы из резервной копии
        fs::copy_file(backupPath + "/users.txt", usersFilePath, fs::copy_options::overwrite_existing);
        fs::copy_file(backupPath + "/tariffs.txt", tariffsFilePath, fs::copy_options::overwrite_existing);
        fs::copy_file(backupPath + "/subscribers.txt", subscribersFilePath, fs::copy_options::overwrite_existing);
        fs::copy_file(backupPath + "/payments.txt", paymentsFilePath, fs::copy_options::overwrite_existing);
        
        // Перезагружаем данные
        initialize();
        
        return true;
    } catch (const exception& e) {
        cerr << "Ошибка восстановления данных: " << e.what() << endl;
        return false;
    }
}

void DataManager::clearAllData() {
    users.clear();
    tariffs.clear();
    subscribers.clear();
    payments.clear();
    
    userIdCache.clear();
    subscriberIdCache.clear();
    userLoginCache.clear();
    subscriberPhoneCache.clear();
    
    nextUserId = 1;
    nextTariffId = 1;
    nextSubscriberId = 1;
    nextPaymentId = 1;
}

bool DataManager::isInitialized() const {
    return !users.empty() || !tariffs.empty() || !subscribers.empty();
}

// ==================== ТЕСТОВЫЕ ДАННЫЕ ====================

void DataManager::populateTestData() {
    // Создаем тестовые тарифы
    TariffData basicTariff = {
        "Базовый",
        300.0,
        100,
        50,
        5.0,
        2.0,
        1.5,
        10.0,
        TariffState::AVAILABLE
    };
    
    TariffData premiumTariff = {
        "Премиум",
        700.0,
        500,
        200,
        20.0,
        1.5,
        1.0,
        5.0,
        TariffState::AVAILABLE
    };
    
    TariffData economyTariff = {
        "Эконом",
        150.0,
        30,
        10,
        2.0,
        3.0,
        2.5,
        15.0,
        TariffState::AVAILABLE
    };
    
    createTariff(basicTariff);
    createTariff(premiumTariff);
    createTariff(economyTariff);
    
    // Создаем тестовых пользователей
    UserData admin = {
        "admin",
        "admin123",
        UserRole::ADMINISTRATOR
    };
    
    UserData operator1 = {
        "operator",
        "operator123",
        UserRole::OPERATOR
    };
    
    createUser(admin);
    createUser(operator1);
    
    // Создаем тестовых абонентов
    SubscriberData sub1 = {
        "Иван",
        "Иванов",
        "123456789",
        "МР1234567",
        "1990-05-15",
        1, // Базовый тариф
        500.0,
        SubscriberState::VERIFIED
    };
    
    SubscriberData sub2 = {
        "Анна",
        "Петрова",
        "987654321",
        "AB9876543",
        "1985-10-20",
        2, // Премиум тариф
        1000.0,
        SubscriberState::VERIFIED
    };
    
    SubscriberData sub3 = {
        "Сергей",
        "Сидоров",
        "555444333",
        "СИ1122334",
        "1995-03-10",
        3, // Эконом тариф
        200.0,
        SubscriberState::REGISTERED
    };
    
    createSubscriber(sub1);
    createSubscriber(sub2);
    createSubscriber(sub3);
    
    // Создаем тестовые платежи
    PaymentData payment1 = {1, 300.0, PaymentType::BANK_CARD};
    PaymentData payment2 = {2, 700.0, PaymentType::E_WALLET};
    PaymentData payment3 = {1, 150.0, PaymentType::CASH};
    
    createPayment(payment1);
    createPayment(payment2);
    createPayment(payment3);
}

// ==================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====================

string DataManager::toLower(const string& str) const {
    string result = str;
    transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) { return tolower(c); });
    return result;
}
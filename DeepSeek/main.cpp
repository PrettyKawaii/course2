#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <limits>

using namespace std;

// ==================== ПЕРЕЧИСЛЕНИЯ ====================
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
    REGISTERED,
    VERIFIED,
    INACTIVE,
    TERMINATED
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

// ==================== ДОПОЛНИТЕЛЬНЫЕ КЛАССЫ ====================
class AdditionalService {
private:
    int id;
    string name;
    double monthlyCost;
    string description;
    ServiceCategory category;
    bool isActive;

public:
    AdditionalService(int id, string name, double cost, string desc,
        ServiceCategory cat, bool active = true)
        : id(id), name(name), monthlyCost(cost), description(desc),
        category(cat), isActive(active) {
    }

    // Геттеры
    int getId() const { return id; }
    string getName() const { return name; }
    double getMonthlyCost() const { return monthlyCost; }
    string getDescription() const { return description; }
    ServiceCategory getCategory() const { return category; }
    bool getIsActive() const { return isActive; }

    // Сеттеры
    void setActive(bool active) { isActive = active; }

    // Метод для отображения
    void display() const {
        cout << "\nУслуга: " << name << " (ID: " << id << ")\n";
        cout << "Описание: " << description << "\n";
        cout << "Ежемесячная стоимость: " << monthlyCost << " руб.\n";
        cout << "Категория: ";
        switch (category) {
        case ServiceCategory::VOICE_CALL: cout << "Голосовая связь"; break;
        case ServiceCategory::SMS_MMS: cout << "SMS/MMS"; break;
        case ServiceCategory::MOBILE_DATA: cout << "Мобильный интернет"; break;
        case ServiceCategory::VALUE_ADDED: cout << "Дополнительная услуга"; break;
        }
        cout << "\nСтатус: " << (isActive ? "Активна" : "Неактивна") << endl;
    }

    // Сериализация
    string toFileString() const {
        ostringstream oss;
        oss << id << "|" << name << "|" << monthlyCost << "|"
            << description << "|" << static_cast<int>(category) << "|"
            << (isActive ? 1 : 0);
        return oss.str();
    }

    static AdditionalService fromFileString(const string& str) {
        istringstream iss(str);
        string token;
        vector<string> tokens;

        while (getline(iss, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 6) {
            return AdditionalService(0, "", 0, "", ServiceCategory::VALUE_ADDED, false);
        }

        return AdditionalService(
            stoi(tokens[0]),
            tokens[1],
            stod(tokens[2]),
            tokens[3],
            static_cast<ServiceCategory>(stoi(tokens[4])),
            stoi(tokens[5]) == 1
        );
    }
};

class ConnectedService {
private:
    int id;
    int subscriberId;
    int serviceId;
    string activationDate;
    bool isActive;

public:
    ConnectedService(int id, int subId, int servId, string date, bool active = true)
        : id(id), subscriberId(subId), serviceId(servId),
        activationDate(date), isActive(active) {
    }

    // Геттеры
    int getId() const { return id; }
    int getSubscriberId() const { return subscriberId; }
    int getServiceId() const { return serviceId; }
    string getActivationDate() const { return activationDate; }
    bool getIsActive() const { return isActive; }

    // Сеттеры
    void deactivate() { isActive = false; }
    void activate() { isActive = true; }

    string toFileString() const {
        ostringstream oss;
        oss << id << "|" << subscriberId << "|" << serviceId << "|"
            << activationDate << "|" << (isActive ? 1 : 0);
        return oss.str();
    }

    static ConnectedService fromFileString(const string& str) {
        istringstream iss(str);
        string token;
        vector<string> tokens;

        while (getline(iss, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 5) {
            return ConnectedService(0, 0, 0, "", false);
        }

        return ConnectedService(
            stoi(tokens[0]),
            stoi(tokens[1]),
            stoi(tokens[2]),
            tokens[3],
            stoi(tokens[4]) == 1
        );
    }
};

// ==================== БЕЗОПАСНАЯ ФУНКЦИЯ ДЛЯ ПОЛУЧЕНИЯ ЛОКАЛЬНОГО ВРЕМЕНИ ====================
string getCurrentDateTime() {
    time_t now = time(0);
    tm ltm;

#ifdef _WIN32
    // Windows версия
    localtime_s(&ltm, &now);
#else
    // POSIX версия (Linux, macOS)
    localtime_r(&now, &ltm);
#endif

    ostringstream oss;
    oss << 1900 + ltm.tm_year << "-"
        << setw(2) << setfill('0') << 1 + ltm.tm_mon << "-"
        << setw(2) << setfill('0') << ltm.tm_mday << " "
        << setw(2) << setfill('0') << ltm.tm_hour << ":"
        << setw(2) << setfill('0') << ltm.tm_min << ":"
        << setw(2) << setfill('0') << ltm.tm_sec;
    return oss.str();
}

// ==================== КЛАССЫ ПОЛЬЗОВАТЕЛЕЙ ====================
class User {
protected:
    int id;
    string login;
    string passwordHash;
    UserRole role;

public:
    User(int id, string login, string passHash, UserRole role)
        : id(id), login(login), passwordHash(passHash), role(role) {
    }

    virtual ~User() {}

    int getId() const { return id; }
    string getLogin() const { return login; }
    UserRole getRole() const { return role; }

    bool authenticate(const string& inputPass) const {
        return passwordHash == inputPass;
    }

    virtual void displayMenu() = 0;

    string toFileString() const {
        ostringstream oss;
        oss << id << "|" << login << "|" << passwordHash << "|"
            << static_cast<int>(role);
        return oss.str();
    }

    static User* fromFileString(const string& str);
};

class Administrator : public User {
public:
    Administrator(int id, string login, string passHash)
        : User(id, login, passHash, UserRole::ADMINISTRATOR) {
    }

    void displayMenu() override {
        cout << "\n=== ПАНЕЛЬ АДМИНИСТРАТОРА ===\n";
        cout << "1. Управление тарифами\n";
        cout << "2. Управление пользователями\n";
        cout << "3. Формирование отчетов\n";
        cout << "4. Управление дополнительными услугами\n";
        cout << "5. Выход\n";
    }
};

class Operator : public User {
public:
    Operator(int id, string login, string passHash)
        : User(id, login, passHash, UserRole::OPERATOR) {
    }

    void displayMenu() override {
        cout << "\n=== ПАНЕЛЬ ОПЕРАТОРА ===\n";
        cout << "1. Регистрация нового абонента\n";
        cout << "2. Обработка платежей\n";
        cout << "3. Управление услугами абонента\n";
        cout << "4. Просмотр информации об абонентах\n";
        cout << "5. Выход\n";
    }
};

class SubscriberUser : public User {
private:
    int subscriberId; // Связь с клиентом

public:
    SubscriberUser(int id, string login, string passHash, int subId)
        : User(id, login, passHash, UserRole::SUBSCRIBER_USER), subscriberId(subId) {
    }

    void displayMenu() override {
        cout << "\n=== ЛИЧНЫЙ КАБИНЕТ АБОНЕНТА ===\n";
        cout << "1. Просмотр баланса\n";
        cout << "2. Просмотр тарифа\n";
        cout << "3. История платежей\n";
        cout << "4. Пополнить счет\n";
        cout << "5. Просмотр подключенных услуг\n"; // НОВЫЙ ПУНКТ
        cout << "6. Выход\n";
    }

    int getSubscriberId() const { return subscriberId; }

    string toFileString() const {
        ostringstream oss;
        oss << id << "|" << login << "|" << passwordHash << "|"
            << static_cast<int>(role) << "|" << subscriberId;
        return oss.str();
    }
};

// Реализация статического метода после определения всех классов
User* User::fromFileString(const string& str) {
    istringstream iss(str);
    string token;
    vector<string> tokens;

    while (getline(iss, token, '|')) {
        tokens.push_back(token);
    }

    if (tokens.size() < 4) {
        return nullptr;
    }

    int id = stoi(tokens[0]);
    string login = tokens[1];
    string passHash = tokens[2];
    UserRole role = static_cast<UserRole>(stoi(tokens[3]));

    switch (role) {
    case UserRole::ADMINISTRATOR:
        return new Administrator(id, login, passHash);
    case UserRole::OPERATOR:
        return new Operator(id, login, passHash);
    case UserRole::SUBSCRIBER_USER: {
        int subscriberId = (tokens.size() > 4) ? stoi(tokens[4]) : -1;
        return new SubscriberUser(id, login, passHash, subscriberId);
    }
    default:
        return nullptr;
    }
}

// ==================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====================
class InputValidator {
public:
    static bool isValidPhoneNumber(const string& phone) {
        if (phone.length() != 9) return false;
        for (char c : phone) {
            if (!isdigit(c)) return false;
        }
        return true;
    }

    static bool isValidAmount(double amount) {
        return amount > 0 && amount <= 1000000;
    }

    static bool isValidName(const string& name) {
        return !name.empty() && name.length() <= 50;
    }

    static bool isAdult(int year, int month, int day) {
        time_t now = time(0);
        tm ltm;

#ifdef _WIN32
        localtime_s(&ltm, &now);
#else
        localtime_r(&now, &ltm);
#endif

        int currentYear = 1900 + ltm.tm_year;
        int currentMonth = 1 + ltm.tm_mon;
        int currentDay = ltm.tm_mday;

        int age = currentYear - year;
        if (currentMonth < month || (currentMonth == month && currentDay < day)) {
            age--;
        }
        return age >= 18;
    }
};

// ==================== КЛАССЫ ПРЕДМЕТНОЙ ОБЛАСТИ ====================
class Tariff {
private:
    int id;
    string name;
    double monthlyFee;
    int minutesIncluded;
    int smsIncluded;
    double dataIncluded; // в ГБ
    double overLimitMinuteCost;
    double overLimitSMSCost;
    double overLimitDataCost;
    TariffState state;

public:
    Tariff(int id, string name, double monthlyFee, int minutes, int sms, double data,
        double minuteCost, double smsCost, double dataCost, TariffState state)
        : id(id), name(name), monthlyFee(monthlyFee), minutesIncluded(minutes),
        smsIncluded(sms), dataIncluded(data), overLimitMinuteCost(minuteCost),
        overLimitSMSCost(smsCost), overLimitDataCost(dataCost), state(state) {
    }

    int getId() const { return id; }
    string getName() const { return name; }
    double getMonthlyFee() const { return monthlyFee; }
    TariffState getState() const { return state; }
    int getMinutesIncluded() const { return minutesIncluded; }
    int getSmsIncluded() const { return smsIncluded; }
    double getDataIncluded() const { return dataIncluded; }

    void display() const {
        cout << "\nТариф: " << name << " (ID: " << id << ")\n";
        cout << "Абон. плата: " << monthlyFee << " руб.\n";
        cout << "Включено: " << minutesIncluded << " мин, "
            << smsIncluded << " SMS, " << dataIncluded << " ГБ\n";
        cout << "Состояние: " << (state == TariffState::AVAILABLE ? "Доступен" :
            state == TariffState::PROMOTIONAL ? "Акционный" : "Отключен") << endl;
    }

    string toFileString() const {
        ostringstream oss;
        oss << id << "|" << name << "|" << monthlyFee << "|"
            << minutesIncluded << "|" << smsIncluded << "|" << dataIncluded << "|"
            << overLimitMinuteCost << "|" << overLimitSMSCost << "|" << overLimitDataCost << "|"
            << static_cast<int>(state);
        return oss.str();
    }

    static Tariff fromFileString(const string& str) {
        istringstream iss(str);
        string token;
        vector<string> tokens;

        while (getline(iss, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 10) {
            return Tariff(0, "", 0, 0, 0, 0, 0, 0, 0, TariffState::DISCONTINUED);
        }

        return Tariff(
            stoi(tokens[0]),
            tokens[1],
            stod(tokens[2]),
            stoi(tokens[3]),
            stoi(tokens[4]),
            stod(tokens[5]),
            stod(tokens[6]),
            stod(tokens[7]),
            stod(tokens[8]),
            static_cast<TariffState>(stoi(tokens[9]))
        );
    }
};

class ServicePackage {
private:
    int subscriberId;
    int subscriberId;
    int remainingMinutes;
    int remainingSMS;
    double remainingData;
    string lastUpdate;

public:

    int getSubscriberId() const { return subscriberId; }

    ServicePackage(int subId, int minutes, int sms, double data)
        : subscriberId(subId), remainingMinutes(minutes),
        remainingSMS(sms), remainingData(data) {
        lastUpdate = getCurrentDateTime();
    }

    void updatePackage(int minutes, int sms, double data) {
        remainingMinutes = minutes;
        remainingSMS = sms;
        remainingData = data;
        lastUpdate = getCurrentDateTime();
    }

    bool useMinutes(int amount) {
        if (remainingMinutes >= amount) {
            remainingMinutes -= amount;
            return true;
        }
        return false;
    }

    int getRemainingMinutes() const { return remainingMinutes; }
    int getRemainingSMS() const { return remainingSMS; }
    double getRemainingData() const { return remainingData; }

    string toFileString() const {
        ostringstream oss;
        oss << subscriberId << "|" << remainingMinutes << "|"
            << remainingSMS << "|" << remainingData << "|" << lastUpdate;
        return oss.str();
    }

    static ServicePackage fromFileString(const string& str) {
        istringstream iss(str);
        string token;
        vector<string> tokens;

        while (getline(iss, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 5) {
            return ServicePackage(0, 0, 0, 0);
        }

        ServicePackage sp(stoi(tokens[0]), stoi(tokens[1]), stoi(tokens[2]), stod(tokens[3]));
        // lastUpdate устанавливается автоматически в конструкторе
        return sp;
    }
};

class Payment {
private:
    int id;
    int subscriberId;
    double amount;
    string dateTime;
    PaymentType type;

public:
    Payment(int id, int subId, double amt, PaymentType t)
        : id(id), subscriberId(subId), amount(amt), type(t) {
        dateTime = getCurrentDateTime();
    }

    string toFileString() const {
        ostringstream oss;
        oss << id << "|" << subscriberId << "|" << amount << "|"
            << dateTime << "|" << static_cast<int>(type);
        return oss.str();
    }

    static Payment fromFileString(const string& str) {
        istringstream iss(str);
        string token;
        vector<string> tokens;

        while (getline(iss, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 5) {
            return Payment(0, 0, 0, PaymentType::CASH);
        }

        return Payment(
            stoi(tokens[0]),
            stoi(tokens[1]),
            stod(tokens[2]),
            static_cast<PaymentType>(stoi(tokens[4]))
        );
    }

    void display() const {
        cout << "Платеж #" << id << "\n";
        cout << "Абонент ID: " << subscriberId << "\n";
        cout << "Сумма: " << amount << " руб.\n";
        cout << "Дата: " << dateTime << "\n";
        cout << "Тип: " << (type == PaymentType::CASH ? "Наличные" :
            type == PaymentType::BANK_CARD ? "Карта" :
            type == PaymentType::E_WALLET ? "Электронный кошелек" : "Прямое списание") << endl;
    }

    int getSubscriberId() const { return subscriberId; }
    double getAmount() const { return amount; }
    string getDateTime() const { return dateTime; }
};

class Subscriber {
private:
    int id;
    string firstName;
    string lastName;
    string phoneNumber;
    string passportNumber;
    string birthDate;
    int tariffId;
    double balance;
    SubscriberState state;
    ServicePackage* servicePackage;
    int userId; // Связь с учетной записью пользователя

public:
    Subscriber(int id, string fname, string lname, string phone,
        string passport, string birth, int tariffId, int userId = -1)
        : id(id), firstName(fname), lastName(lname), phoneNumber(phone),
        passportNumber(passport), birthDate(birth), tariffId(tariffId),
        balance(0.0), state(SubscriberState::REGISTERED),
        servicePackage(nullptr), userId(userId) {
    }

    ~Subscriber() {
        delete servicePackage;
    }

    int getId() const { return id; }
    string getPhone() const { return phoneNumber; }
    double getBalance() const { return balance; }
    string getFullName() const { return lastName + " " + firstName; }
    SubscriberState getState() const { return state; }
    int getTariffId() const { return tariffId; }
    int getUserId() const { return userId; }
    ServicePackage* getServicePackage() const { return servicePackage; }
    string getFirstName() const { return firstName; }
    string getLastName() const { return lastName; }

    bool addBalance(double amount) {
        if (InputValidator::isValidAmount(amount)) {
            balance += amount;
            return true;
        }
        return false;
    }

    bool deductBalance(double amount) {
        if (balance >= amount) {
            balance -= amount;
            return true;
        }
        return false;
    }

    void setState(SubscriberState newState) {
        state = newState;
    }

    void setServicePackage(ServicePackage* sp) {
        if (servicePackage) delete servicePackage;
        servicePackage = sp;
    }

    void setUserId(int uid) {
        userId = uid;
    }

    void display() const {
        cout << "\n=== ИНФОРМАЦИЯ ОБ АБОНЕНТЕ ===\n";
        cout << "ID: " << id << "\n";
        cout << "ФИО: " << lastName << " " << firstName << "\n";
        cout << "Телефон: " << phoneNumber << "\n";
        cout << "Паспорт: " << passportNumber << "\n";
        cout << "Дата рождения: " << birthDate << "\n";
        cout << "Баланс: " << balance << " руб.\n";
        cout << "Состояние: ";
        switch (state) {
        case SubscriberState::REGISTERED: cout << "Зарегистрирован"; break;
        case SubscriberState::VERIFIED: cout << "Верифицирован"; break;
        case SubscriberState::INACTIVE: cout << "Неактивен"; break;
        case SubscriberState::TERMINATED: cout << "Отключен"; break;
        }
        cout << endl;
    }

    string toFileString() const {
        ostringstream oss;
        oss << id << "|" << firstName << "|" << lastName << "|"
            << phoneNumber << "|" << passportNumber << "|" << birthDate << "|"
            << tariffId << "|" << balance << "|" << static_cast<int>(state) << "|" << userId;
        return oss.str();
    }

    static Subscriber fromFileString(const string& str) {
        istringstream iss(str);
        string token;
        vector<string> tokens;

        while (getline(iss, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 9) {
            return Subscriber(0, "", "", "", "", "", 0, -1);
        }

        Subscriber sub(
            stoi(tokens[0]),
            tokens[1],
            tokens[2],
            tokens[3],
            tokens[4],
            tokens[5],
            stoi(tokens[6]),
            tokens.size() > 9 ? stoi(tokens[9]) : -1
        );
        sub.balance = stod(tokens[7]);
        sub.setState(static_cast<SubscriberState>(stoi(tokens[8])));
        return sub;
    }
};

// ==================== МЕНЕДЖЕРЫ ДАННЫХ ====================
class DataManager {
private:
    vector<Tariff> tariffs;
    vector<Subscriber> subscribers;
    vector<Payment> payments;
    vector<User*> users;
    map<int, Subscriber*> subscriberMap;
    map<string, Tariff*> tariffMap;

    // ДОБАВЬТЕ эти поля:
    vector<AdditionalService> additionalServices;
    vector<ConnectedService> connectedServices;
    map<int, AdditionalService*> additionalServiceMap;

    string tariffsFile = "tariffs.txt";
    string subscribersFile = "subscribers.txt";
    string paymentsFile = "payments.txt";
    string usersFile = "users.txt";
    string servicePackagesFile = "service_packages.txt";

    // ДОБАВЬТЕ эти файлы:
    string additionalServicesFile = "additional_services.txt";
    string connectedServicesFile = "connected_services.txt";

    void loadServicePackages() {
        ifstream spfile(servicePackagesFile);
        if (spfile.is_open()) {
            string line;
            while (getline(spfile, line)) {
                ServicePackage sp = ServicePackage::fromFileString(line);
                Subscriber* sub = findSubscriberById(sp.getSubscriberId()); // ИСПРАВЛЕНО
                if (sub) {
                    sub->setServicePackage(new ServicePackage(sp));
                }
            }
            spfile.close();
        }
    }

public:
    DataManager() {
        loadData();
    }

    ~DataManager() {
        saveData();
        for (auto user : users) {
            delete user;
        }
    }

    void loadData() {
        // Загрузка тарифов
        ifstream tfile(tariffsFile);
        if (tfile.is_open()) {
            string line;
            while (getline(tfile, line)) {
                if (!line.empty()) {
                    tariffs.push_back(Tariff::fromFileString(line));
                }
            }
            tfile.close();
        }

        // Загрузка абонентов
        ifstream sfile(subscribersFile);
        if (sfile.is_open()) {
            string line;
            while (getline(sfile, line)) {
                if (!line.empty()) {
                    subscribers.push_back(Subscriber::fromFileString(line));
                }
            }
            sfile.close();
        }

        // Загрузка платежей
        ifstream pfile(paymentsFile);
        if (pfile.is_open()) {
            string line;
            while (getline(pfile, line)) {
                if (!line.empty()) {
                    payments.push_back(Payment::fromFileString(line));
                }
            }
            pfile.close();
        }

        // Загрузка пользователей
        ifstream ufile(usersFile);
        if (ufile.is_open()) {
            string line;
            while (getline(ufile, line)) {
                if (!line.empty()) {
                    User* user = User::fromFileString(line);
                    if (user) {
                        users.push_back(user);
                    }
                }
            }
            ufile.close();
        }

        loadServicePackages();

        // Загружаем дополнительные услуги
        loadAdditionalServices();

        // Загружаем подключенные услуги
        loadConnectedServices();

        // Инициализация карт для быстрого поиска
        subscriberMap.clear();
        tariffMap.clear();

        for (auto& sub : subscribers) {
            subscriberMap[sub.getId()] = &sub;
        }

        for (auto& tariff : tariffs) {
            tariffMap[tariff.getName()] = &tariff;
        }

        // Инициализация карты дополнительных услуг
        additionalServiceMap.clear();
        for (auto& service : additionalServices) {
            additionalServiceMap[service.getId()] = &service;
        }
    }

    void saveData() {
        // Сохранение тарифов
        ofstream tfile(tariffsFile);
        for (const auto& tariff : tariffs) {
            tfile << tariff.toFileString() << endl;
        }
        tfile.close();

        // Сохранение абонентов
        ofstream sfile(subscribersFile);
        for (const auto& sub : subscribers) {
            sfile << sub.toFileString() << endl;
        }
        sfile.close();

        // Сохранение платежей
        ofstream pfile(paymentsFile);
        for (const auto& payment : payments) {
            pfile << payment.toFileString() << endl;
        }
        pfile.close();

        // Сохранение пользователей
        ofstream ufile(usersFile);
        for (const auto user : users) {
            ufile << user->toFileString() << endl;
        }
        ufile.close();

        // Сохранение дополнительных услуг
        saveAdditionalServices();

        // Сохранение подключенных услуг
        saveConnectedServices();
    }

    // МЕТОДЫ ДЛЯ ДОПОЛНИТЕЛЬНЫХ УСЛУГ (ДОБАВЬТЕ ЭТИ МЕТОДЫ В public):
    void loadAdditionalServices() {
        ifstream file(additionalServicesFile);
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                if (!line.empty()) {
                    additionalServices.push_back(AdditionalService::fromFileString(line));
                }
            }
            file.close();
        }
    }

    void loadConnectedServices() {
        ifstream file(connectedServicesFile);
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                if (!line.empty()) {
                    connectedServices.push_back(ConnectedService::fromFileString(line));
                }
            }
            file.close();
        }
    }

    void saveAdditionalServices() {
        ofstream file(additionalServicesFile);
        for (const auto& service : additionalServices) {
            file << service.toFileString() << endl;
        }
        file.close();
    }

    void saveConnectedServices() {
        ofstream file(connectedServicesFile);
        for (const auto& cs : connectedServices) {
            file << cs.toFileString() << endl;
        }
        file.close();
    }

    // Методы для доступа к услугам
    vector<AdditionalService>& getAdditionalServices() { return additionalServices; }
    AdditionalService* findAdditionalServiceById(int id) {
        auto it = additionalServiceMap.find(id);
        return it != additionalServiceMap.end() ? it->second : nullptr;
    }

    vector<ConnectedService> getConnectedServicesBySubscriber(int subscriberId) {
        vector<ConnectedService> result;
        for (const auto& cs : connectedServices) {
            if (cs.getSubscriberId() == subscriberId) {
                result.push_back(cs);
            }
        }
        return result;
    }

    void addAdditionalService(const AdditionalService& service) {
        additionalServices.push_back(service);
        AdditionalService* lastService = &additionalServices.back();
        additionalServiceMap[lastService->getId()] = lastService;
    }

    void addConnectedService(const ConnectedService& cs) {
        connectedServices.push_back(cs);
        ConnectedService* lastCS = &connectedServices.back();
        connectedServicesBySubscriber[lastCS->getSubscriberId()].push_back(lastCS);
    }

    bool updateConnectedServiceStatus(int connectedServiceId, bool isActive) {
        for (auto& cs : connectedServices) {
            if (cs.getId() == connectedServiceId) {
                if (isActive) cs.activate();
                else cs.deactivate();
                return true;
            }
        }
        return false;
    }

    DataManager() {
        loadData();
    }

    ~DataManager() {
        saveData();
        for (auto user : users) {
            delete user;
        }
    }

    void loadData() {
        // Загрузка тарифов
        ifstream tfile(tariffsFile);
        if (tfile.is_open()) {
            string line;
            while (getline(tfile, line)) {
                if (!line.empty()) {
                    tariffs.push_back(Tariff::fromFileString(line));
                }
            }
            tfile.close();
        }

        // Загрузка абонентов
        ifstream sfile(subscribersFile);
        if (sfile.is_open()) {
            string line;
            while (getline(sfile, line)) {
                if (!line.empty()) {
                    subscribers.push_back(Subscriber::fromFileString(line));
                }
            }
            sfile.close();
        }

        // Загрузка платежей
        ifstream pfile(paymentsFile);
        if (pfile.is_open()) {
            string line;
            while (getline(pfile, line)) {
                if (!line.empty()) {
                    payments.push_back(Payment::fromFileString(line));
                }
            }
            pfile.close();
        }

        // Загрузка пользователей
        ifstream ufile(usersFile);
        if (ufile.is_open()) {
            string line;
            while (getline(ufile, line)) {
                if (!line.empty()) {
                    User* user = User::fromFileString(line);
                    if (user) {
                        users.push_back(user);
                    }
                }
            }
            ufile.close();
        }

        loadServicePackages();
        loadAdditionalServices();
        loadConnectedServices();
        // Инициализация карт для быстрого поиска
        subscriberMap.clear();
        tariffMap.clear();

        for (auto& sub : subscribers) {
            subscriberMap[sub.getId()] = &sub;
        }

        for (auto& tariff : tariffs) {
            tariffMap[tariff.getName()] = &tariff;
        }
    }

    void saveData() {
        // Сохранение тарифов
        ofstream tfile(tariffsFile);
        for (const auto& tariff : tariffs) {
            tfile << tariff.toFileString() << endl;
        }
        tfile.close();

        // Сохранение абонентов
        ofstream sfile(subscribersFile);
        for (const auto& sub : subscribers) {
            sfile << sub.toFileString() << endl;
        }
        sfile.close();

        // Сохранение платежей
        ofstream pfile(paymentsFile);
        for (const auto& payment : payments) {
            pfile << payment.toFileString() << endl;
        }
        pfile.close();

        // Сохранение пользователей
        ofstream ufile(usersFile);
        for (const auto user : users) {
            ufile << user->toFileString() << endl;
        }
        ufile.close();

        saveAdditionalServices();
        saveConnectedServices();
    }

    vector<Tariff>& getTariffs() { return tariffs; }
    vector<Subscriber>& getSubscribers() { return subscribers; }
    vector<Payment>& getPayments() { return payments; }
    vector<User*>& getUsers() { return users; }

    Subscriber* findSubscriberById(int id) {
        auto it = subscriberMap.find(id);
        return it != subscriberMap.end() ? it->second : nullptr;
    }

    Subscriber* findSubscriberByPhone(const string& phone) {
        for (auto& sub : subscribers) {
            if (sub.getPhone() == phone) {
                return &sub;
            }
        }
        return nullptr;
    }

    Subscriber* findSubscriberByUserId(int userId) {
        for (auto& sub : subscribers) {
            if (sub.getUserId() == userId) {
                return &sub;
            }
        }
        return nullptr;
    }

    Tariff* findTariffByName(const string& name) {
        auto it = tariffMap.find(name);
        return it != tariffMap.end() ? it->second : nullptr;
    }

    Tariff* findTariffById(int id) {
        for (auto& tariff : tariffs) {
            if (tariff.getId() == id) {
                return &tariff;
            }
        }
        return nullptr;
    }

    void addSubscriber(const Subscriber& sub) {
        subscribers.push_back(sub);
        Subscriber* lastSub = &subscribers.back();
        subscriberMap[lastSub->getId()] = lastSub;
    }

    void addPayment(const Payment& payment) {
        payments.push_back(payment);
    }

    void addTariff(const Tariff& tariff) {
        tariffs.push_back(tariff);
        Tariff* lastTariff = &tariffs.back();
        tariffMap[lastTariff->getName()] = lastTariff;
    }

    void addUser(User* user) {
        users.push_back(user);
    }

    User* authenticateUser(const string& login, const string& password) {
        for (auto user : users) {
            if (user->getLogin() == login && user->authenticate(password)) {
                return user;
            }
        }
        return nullptr;
    }

    vector<Payment> getPaymentsBySubscriberId(int subscriberId) {
        vector<Payment> result;
        for (const auto& payment : payments) {
            if (payment.getSubscriberId() == subscriberId) {
                result.push_back(payment);
            }
        }
        return result;
    }

    vector<AdditionalService>& getAdditionalServices() { return additionalServices; }

    AdditionalService* findAdditionalServiceById(int id) {
        auto it = additionalServiceMap.find(id);
        return it != additionalServiceMap.end() ? it->second : nullptr;
    }

    vector<ConnectedService> getConnectedServicesBySubscriber(int subscriberId) {
        vector<ConnectedService> result;
        for (const auto& cs : connectedServices) {
            if (cs.getSubscriberId() == subscriberId) {
                result.push_back(cs);
            }
        }
        return result;
    }

    void addAdditionalService(const AdditionalService& service) {
        additionalServices.push_back(service);
        AdditionalService* lastService = &additionalServices.back();
        additionalServiceMap[lastService->getId()] = lastService;
    }

    void addConnectedService(const ConnectedService& cs) {
        connectedServices.push_back(cs);
    }
};

class BillingManager {
private:
    DataManager* dataManager;

public:
    BillingManager(DataManager* dm) : dataManager(dm) {}

    bool processPayment(int subscriberId, double amount, PaymentType type) {
        Subscriber* sub = dataManager->findSubscriberById(subscriberId);
        if (!sub) {
            cout << "Ошибка: Абонент не найден!\n";
            return false;
        }

        if (!InputValidator::isValidAmount(amount)) {
            cout << "Ошибка: Некорректная сумма платежа!\n";
            return false;
        }

        if (!sub->addBalance(amount)) {
            cout << "Ошибка: Не удалось пополнить баланс!\n";
            return false;
        }

        // Создаем ID для платежа
        int paymentId = dataManager->getPayments().size() + 1;
        Payment payment(paymentId, subscriberId, amount, type);
        dataManager->addPayment(payment);

        cout << "Платеж успешно обработан. Новый баланс: "
            << sub->getBalance() << " руб.\n";
        return true;
    }

    void applyMonthlyFee(int subscriberId) {
        Subscriber* sub = dataManager->findSubscriberById(subscriberId);
        if (!sub) return;

        Tariff* tariff = dataManager->findTariffById(sub->getTariffId());
        if (!tariff) return;

        if (tariff->getMonthlyFee() > 0) {
            if (sub->deductBalance(tariff->getMonthlyFee())) {
                int paymentId = dataManager->getPayments().size() + 1;
                Payment payment(paymentId, subscriberId, -tariff->getMonthlyFee(),
                    PaymentType::DIRECT_DEBIT);
                dataManager->addPayment(payment);
                cout << "Списана абонентская плата: " << tariff->getMonthlyFee()
                    << " руб. Баланс: " << sub->getBalance() << " руб.\n";
            }
            else {
                cout << "Недостаточно средств для списания абонентской платы!\n";
                sub->setState(SubscriberState::INACTIVE);
            }
        }
    }
};

// ==================== КОНСОЛЬНЫЙ ИНТЕРФЕЙС ====================
class ConsoleUI {
private:
    DataManager dataManager;
    BillingManager billingManager;
    User* currentUser;

    void displayAllAdditionalServices();
    void addNewAdditionalService();
    void changeAdditionalServiceStatus();
    void connectServiceToSubscriber();
    void viewSubscriberConnectedServices();

public:
    ConsoleUI() : billingManager(&dataManager), currentUser(nullptr) {
        // Инициализация тестовых данных при первом запуске
        if (dataManager.getUsers().empty()) {
            initializeTestData();
        }
    }

    void initializeTestData() {
        // Создаем администратора
        dataManager.addUser(new Administrator(1, "admin", "admin123"));

        // Создаем оператора
        dataManager.addUser(new Operator(2, "operator", "operator123"));

        // Добавляем тестовые тарифы
        Tariff tariff1(1, "Базовый", 10.0, 100, 50, 5.0, 0.5, 0.2, 0.1, TariffState::AVAILABLE);
        Tariff tariff2(2, "Премиум", 25.0, 500, 200, 20.0, 0.3, 0.1, 0.05, TariffState::AVAILABLE);
        Tariff tariff3(3, "Экономный", 5.0, 50, 20, 2.0, 0.8, 0.3, 0.2, TariffState::AVAILABLE);
        dataManager.addTariff(tariff1);
        dataManager.addTariff(tariff2);
        dataManager.addTariff(tariff3);


        AdditionalService service1(1, "Антиопределитель номера", 2.5,
            "Скрытие вашего номера при звонках",
            ServiceCategory::VALUE_ADDED, true);
        AdditionalService service2(2, "Заказные услуги", 5.0,
            "Возможность заказывать услуги через оператора",
            ServiceCategory::VALUE_ADDED, true);
        AdditionalService service3(3, "Интернет на день", 1.5,
            "Пакет интернета на 24 часа",
            ServiceCategory::MOBILE_DATA, true);

        dataManager.addAdditionalService(service1);
        dataManager.addAdditionalService(service2);
        dataManager.addAdditionalService(service3);
    }

    void run() {
        while (true) {
            if (!currentUser) {
                showLoginMenu();
            }
            else {
                switch (currentUser->getRole()) {
                case UserRole::ADMINISTRATOR:
                    showAdminMenu();
                    break;
                case UserRole::OPERATOR:
                    showOperatorMenu();
                    break;
                case UserRole::SUBSCRIBER_USER:
                    showSubscriberUserMenu();
                    break;
                default:
                    currentUser = nullptr;
                    break;
                }
            }
        }
    }

    void clearInputBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void showLoginMenu() {
        cout << "\n=== АВТОМАТИЗИРОВАННАЯ СИСТЕМА УЧЕТА АБОНЕНТОВ ===\n";
        cout << "1. Вход в систему\n";
        cout << "2. Выход\n";
        cout << "Выбор: ";

        int choice;
        if (!(cin >> choice)) {
            clearInputBuffer();
            return;
        }

        if (choice == 1) {
            login();
        }
        else if (choice == 2) {
            cout << "До свидания!\n";
            exit(0);
        }
    }

    void login() {
        string login, password;
        cout << "Логин: ";
        cin >> login;
        cout << "Пароль: ";
        cin >> password;

        currentUser = dataManager.authenticateUser(login, password);
        if (currentUser) {
            cout << "Успешный вход! Добро пожаловать, " << login << "!\n";
        }
        else {
            cout << "Ошибка: Неверный логин или пароль!\n";
        }
    }

    void showAdminMenu() {
        while (currentUser) {
            Administrator* admin = dynamic_cast<Administrator*>(currentUser);
            if (!admin) return;

            admin->displayMenu();
            cout << "Выбор: ";

            int choice;
            if (!(cin >> choice)) {
                clearInputBuffer();
                continue;
            }

            switch (choice) {
            case 1:
                manageTariffs();
                break;
            case 2:
                manageUsers();
                break;
            case 3:
                generateReports();
                break;
            case 4:
                manageServices();
                break;
            case 5:
                currentUser = nullptr;
                return;
            default:
                cout << "Неверный выбор!\n";
            }
        }
    }

    void showOperatorMenu() {
        while (currentUser) {
            Operator* oper = dynamic_cast<Operator*>(currentUser);
            if (!oper) return;

            oper->displayMenu();
            cout << "Выбор: ";

            int choice;
            if (!(cin >> choice)) {
                clearInputBuffer();
                continue;
            }

            switch (choice) {
            case 1:
                registerNewSubscriber();
                break;
            case 2:
                processPaymentMenu();
                break;
            case 3:
                manageSubscriberServices();
                break;
            case 4:
                viewSubscriberInfo();
                break;
            case 5:
                currentUser = nullptr;
                return;
            default:
                cout << "Неверный выбор!\n";
            }
        }
    }

    void showSubscriberUserMenu() {
        while (currentUser) {
            SubscriberUser* subUser = dynamic_cast<SubscriberUser*>(currentUser);
            if (!subUser) {
                currentUser = nullptr;
                return;
            }

            subUser->displayMenu();
            cout << "Выбор: ";

            int choice;
            if (!(cin >> choice)) {
                clearInputBuffer();
                continue;
            }

            // Получаем данные абонента по ID
            Subscriber* subscriber = dataManager.findSubscriberByUserId(subUser->getId());
            if (!subscriber) {
                cout << "Ошибка: Не найдена информация об абоненте!\n";
                continue;
            }

            switch (choice) {
            case 1:
                cout << "Ваш баланс: " << subscriber->getBalance() << " руб.\n";
                break;
            case 2:
            {
                Tariff* tariff = dataManager.findTariffById(subscriber->getTariffId());
                if (tariff) {
                    tariff->display();
                }
                else {
                    cout << "Тариф не найден!\n";
                }
            }
            break;
            case 3:
                showPaymentHistory(subscriber->getId());
                break;
            case 4:
            {
                double amount;
                cout << "Введите сумму для пополнения: ";
                if (!(cin >> amount)) {
                    clearInputBuffer();
                    cout << "Ошибка: неверный формат суммы!\n";
                    break;
                }
                billingManager.processPayment(subscriber->getId(), amount, PaymentType::BANK_CARD);
            }
            break;
            case 5: {
                // Просмотр подключенных услуг
                vector<ConnectedService> connected = dataManager.getConnectedServicesBySubscriber(subscriber->getId());
                if (connected.empty()) {
                    cout << "У вас нет подключенных дополнительных услуг.\n";
                }
                else {
                    cout << "\n=== ПОДКЛЮЧЕННЫЕ УСЛУГИ ===\n";
                    for (const auto& cs : connected) {
                        AdditionalService* service = dataManager.findAdditionalServiceById(cs.getServiceId());
                        if (service) {
                            cout << "Услуга: " << service->getName()
                                << ", Дата подключения: " << cs.getActivationDate()
                                << ", Статус: " << (cs.getIsActive() ? "Активна" : "Неактивна") << endl;
                        }
                    }
                }
                break;
            }
            default:
                cout << "Неверный выбор!\n";
            }
        }
    }

    void ConsoleUI::displayAllAdditionalServices() {
        cout << "\n=== СПИСОК ДОПОЛНИТЕЛЬНЫХ УСЛУГ ===\n";
        vector<AdditionalService>& services = dataManager.getAdditionalServices();
        if (services.empty()) {
            cout << "Услуги не найдены.\n";
            return;
        }

        for (const auto& service : services) {
            service.display();
        }
    }

    void ConsoleUI::addNewAdditionalService() {
        cout << "\n=== ДОБАВЛЕНИЕ НОВОЙ УСЛУГИ ===\n";

        int id = dataManager.getAdditionalServices().size() + 1;
        string name, description;
        double monthlyCost;
        int categoryChoice;

        cout << "Название услуги: ";
        cin.ignore();
        getline(cin, name);

        cout << "Описание: ";
        getline(cin, description);

        cout << "Ежемесячная стоимость (руб.): ";
        if (!(cin >> monthlyCost) || monthlyCost < 0) {
            cout << "Ошибка: неверная стоимость!\n";
            clearInputBuffer();
            return;
        }

        cout << "Выберите категорию услуги:\n";
        cout << "1. Голосовая связь\n";
        cout << "2. SMS/MMS\n";
        cout << "3. Мобильный интернет\n";
        cout << "4. Дополнительная услуга\n";
        cout << "Выбор: ";
        if (!(cin >> categoryChoice) || categoryChoice < 1 || categoryChoice > 4) {
            cout << "Ошибка: неверный выбор категории!\n";
            clearInputBuffer();
            return;
        }

        ServiceCategory category;
        switch (categoryChoice) {
        case 1: category = ServiceCategory::VOICE_CALL; break;
        case 2: category = ServiceCategory::SMS_MMS; break;
        case 3: category = ServiceCategory::MOBILE_DATA; break;
        case 4: category = ServiceCategory::VALUE_ADDED; break;
        default: category = ServiceCategory::VALUE_ADDED;
        }

        AdditionalService newService(id, name, monthlyCost, description, category, true);
        dataManager.addAdditionalService(newService);

        cout << "Услуга успешно добавлена!\n";
    }

    void ConsoleUI::changeAdditionalServiceStatus() {
        cout << "\n=== ИЗМЕНЕНИЕ СТАТУСА УСЛУГИ ===\n";
        displayAllAdditionalServices();

        vector<AdditionalService>& services = dataManager.getAdditionalServices();
        if (services.empty()) {
            return;
        }

        int serviceId;
        cout << "Введите ID услуги: ";
        if (!(cin >> serviceId)) {
            clearInputBuffer();
            cout << "Ошибка: неверный ID!\n";
            return;
        }

        AdditionalService* service = dataManager.findAdditionalServiceById(serviceId);
        if (!service) {
            cout << "Ошибка: услуга не найдена!\n";
            return;
        }

        cout << "Текущий статус: " << (service->getIsActive() ? "Активна" : "Неактивна") << endl;
        cout << "Изменить статус на (1-Активна, 0-Неактивна): ";
        int status;
        if (!(cin >> status) || (status != 0 && status != 1)) {
            cout << "Ошибка: неверный статус!\n";
            clearInputBuffer();
            return;
        }

        service->setActive(status == 1);
        cout << "Статус услуги успешно изменен!\n";
    }

    void ConsoleUI::connectServiceToSubscriber() {
        cout << "\n=== ПОДКЛЮЧЕНИЕ УСЛУГИ АБОНЕНТУ ===\n";

        // Показать всех абонентов
        vector<Subscriber>& subscribers = dataManager.getSubscribers();
        if (subscribers.empty()) {
            cout << "Нет зарегистрированных абонентов.\n";
            return;
        }

        cout << "Список абонентов:\n";
        for (const auto& sub : subscribers) {
            cout << "ID: " << sub.getId() << ", " << sub.getFullName()
                << ", Телефон: " << sub.getPhone() << endl;
        }

        int subscriberId;
        cout << "Введите ID абонента: ";
        if (!(cin >> subscriberId)) {
            clearInputBuffer();
            cout << "Ошибка: неверный ID!\n";
            return;
        }

        Subscriber* subscriber = dataManager.findSubscriberById(subscriberId);
        if (!subscriber) {
            cout << "Ошибка: абонент не найден!\n";
            return;
        }

        // Показать доступные услуги
        vector<AdditionalService>& services = dataManager.getAdditionalServices();
        if (services.empty()) {
            cout << "Нет доступных дополнительных услуг.\n";
            return;
        }

        cout << "Список доступных услуг:\n";
        for (const auto& service : services) {
            if (service.getIsActive()) {
                cout << "ID: " << service.getId() << ", " << service.getName()
                    << ", Стоимость: " << service.getMonthlyCost() << " руб./мес." << endl;
            }
        }

        int serviceId;
        cout << "Введите ID услуги для подключения: ";
        if (!(cin >> serviceId)) {
            clearInputBuffer();
            cout << "Ошибка: неверный ID!\n";
            return;
        }

        AdditionalService* service = dataManager.findAdditionalServiceById(serviceId);
        if (!service || !service->getIsActive()) {
            cout << "Ошибка: услуга не найдена или неактивна!\n";
            return;
        }

        // Проверим, не подключена ли уже эта услуга у абонента
        vector<ConnectedService> connected = dataManager.getConnectedServicesBySubscriber(subscriberId);
        for (const auto& cs : connected) {
            if (cs.getServiceId() == serviceId && cs.getIsActive()) {
                cout << "Ошибка: эта услуга уже подключена у абонента!\n";
                return;
            }
        }

        // Создаем подключенную услугу
        int newId = 1;
        if (!connected.empty()) {
            newId = connected.back().getId() + 1;
        }

        ConnectedService newCS(newId, subscriberId, serviceId, getCurrentDateTime(), true);
        dataManager.addConnectedService(newCS);

        cout << "Услуга успешно подключена абоненту!\n";
    }

    void ConsoleUI::viewSubscriberConnectedServices() {
        cout << "\n=== ПРОСМОТР ПОДКЛЮЧЕННЫХ УСЛУГ АБОНЕНТА ===\n";

        // Показать всех абонентов
        vector<Subscriber>& subscribers = dataManager.getSubscribers();
        if (subscribers.empty()) {
            cout << "Нет зарегистрированных абонентов.\n";
            return;
        }

        cout << "Список абонентов:\n";
        for (const auto& sub : subscribers) {
            cout << "ID: " << sub.getId() << ", " << sub.getFullName()
                << ", Телефон: " << sub.getPhone() << endl;
        }

        int subscriberId;
        cout << "Введите ID абонента: ";
        if (!(cin >> subscriberId)) {
            clearInputBuffer();
            cout << "Ошибка: неверный ID!\n";
            return;
        }

        Subscriber* subscriber = dataManager.findSubscriberById(subscriberId);
        if (!subscriber) {
            cout << "Ошибка: абонент не найден!\n";
            return;
        }

        vector<ConnectedService> connected = dataManager.getConnectedServicesBySubscriber(subscriberId);
        if (connected.empty()) {
            cout << "У абонента нет подключенных дополнительных услуг.\n";
            return;
        }

        cout << "Подключенные услуги абонента " << subscriber->getFullName() << ":\n";
        for (const auto& cs : connected) {
            AdditionalService* service = dataManager.findAdditionalServiceById(cs.getServiceId());
            if (service) {
                cout << "Услуга: " << service->getName()
                    << ", Дата подключения: " << cs.getActivationDate()
                    << ", Статус: " << (cs.getIsActive() ? "Активна" : "Неактивна") << endl;
            }
        }
    }

    void showPaymentHistory(int subscriberId) {
        vector<Payment> payments = dataManager.getPaymentsBySubscriberId(subscriberId);
        if (payments.empty()) {
            cout << "История платежей пуста.\n";
            return;
        }

        cout << "\n=== ИСТОРИЯ ПЛАТЕЖЕЙ ===\n";
        double total = 0;
        for (const auto& payment : payments) {
            payment.display();
            total += payment.getAmount();
            cout << "------------------------\n";
        }
        cout << "Всего пополнено: " << total << " руб.\n";
    }

    void manageTariffs() {
        while (true) {
            cout << "\n=== УПРАВЛЕНИЕ ТАРИФАМИ ===\n";
            cout << "1. Просмотр всех тарифов\n";
            cout << "2. Добавить тариф\n";
            cout << "3. Изменить статус тарифа\n";
            cout << "4. Назад\n";
            cout << "Выбор: ";

            int choice;
            if (!(cin >> choice)) {
                clearInputBuffer();
                continue;
            }

            switch (choice) {
            case 1:
                displayAllTariffs();
                break;
            case 2:
                addNewTariff();
                break;
            case 3:
                changeTariffStatus();
                break;
            case 4:
                return;
            default:
                cout << "Неверный выбор!\n";
            }
        }
    }

    void displayAllTariffs() {
        cout << "\n=== СПИСОК ТАРИФОВ ===\n";
        if (dataManager.getTariffs().empty()) {
            cout << "Тарифы не найдены.\n";
            return;
        }

        for (const auto& tariff : dataManager.getTariffs()) {
            tariff.display();
        }
    }

    void addNewTariff() {
        cout << "\n=== ДОБАВЛЕНИЕ НОВОГО ТАРИФА ===\n";

        int id = dataManager.getTariffs().size() + 1;
        string name;
        double monthlyFee;
        int minutes, sms;
        double data, minuteCost, smsCost, dataCost;

        cout << "Название тарифа: ";
        cin.ignore();
        getline(cin, name);

        if (name.empty()) {
            cout << "Ошибка: название тарифа не может быть пустым!\n";
            return;
        }

        cout << "Абонентская плата (руб.): ";
        if (!(cin >> monthlyFee) || monthlyFee < 0) {
            cout << "Ошибка: неверная абонентская плата!\n";
            clearInputBuffer();
            return;
        }

        cout << "Включено минут: ";
        if (!(cin >> minutes) || minutes < 0) {
            cout << "Ошибка: неверное количество минут!\n";
            clearInputBuffer();
            return;
        }

        cout << "Включено SMS: ";
        if (!(cin >> sms) || sms < 0) {
            cout << "Ошибка: неверное количество SMS!\n";
            clearInputBuffer();
            return;
        }

        cout << "Включено данных (ГБ): ";
        if (!(cin >> data) || data < 0) {
            cout << "Ошибка: неверное количество данных!\n";
            clearInputBuffer();
            return;
        }

        cout << "Стоимость минуты сверх пакета: ";
        if (!(cin >> minuteCost) || minuteCost < 0) {
            cout << "Ошибка: неверная стоимость минуты!\n";
            clearInputBuffer();
            return;
        }

        cout << "Стоимость SMS сверх пакета: ";
        if (!(cin >> smsCost) || smsCost < 0) {
            cout << "Ошибка: неверная стоимость SMS!\n";
            clearInputBuffer();
            return;
        }

        cout << "Стоимость 1 ГБ сверх пакета: ";
        if (!(cin >> dataCost) || dataCost < 0) {
            cout << "Ошибка: неверная стоимость данных!\n";
            clearInputBuffer();
            return;
        }

        Tariff newTariff(id, name, monthlyFee, minutes, sms, data,
            minuteCost, smsCost, dataCost, TariffState::AVAILABLE);
        dataManager.addTariff(newTariff);

        cout << "Тариф успешно добавлен!\n";
    }

    void changeTariffStatus() {
        cout << "\n=== ИЗМЕНЕНИЕ СТАТУСА ТАРИФА ===\n";
        displayAllTariffs();

        if (dataManager.getTariffs().empty()) {
            return;
        }

        int tariffId;
        cout << "Введите ID тарифа: ";
        if (!(cin >> tariffId)) {
            clearInputBuffer();
            cout << "Ошибка: неверный ID!\n";
            return;
        }

        Tariff* tariff = dataManager.findTariffById(tariffId);
        if (!tariff) {
            cout << "Ошибка: тариф не найден!\n";
            return;
        }

        cout << "Текущий статус: ";
        switch (tariff->getState()) {
        case TariffState::AVAILABLE: cout << "Доступен\n"; break;
        case TariffState::PROMOTIONAL: cout << "Акционный\n"; break;
        case TariffState::DISCONTINUED: cout << "Отключен\n"; break;
        }

        cout << "Выберите новый статус (1-Доступен, 2-Акционный, 3-Отключен): ";
        int statusChoice;
        if (!(cin >> statusChoice) || statusChoice < 1 || statusChoice > 3) {
            clearInputBuffer();
            cout << "Ошибка: неверный выбор!\n";
            return;
        }

        // Для изменения тарифа нужно создать новый с обновленным статусом
        // Так как у нас вектор объектов, а не указателей, нужно найти и заменить
        for (auto& t : dataManager.getTariffs()) {
            if (t.getId() == tariffId) {
                // Создаем новый тариф с обновленным статусом
                Tariff updatedTariff = Tariff(
                    t.getId(),
                    t.getName(),
                    t.getMonthlyFee(),
                    t.getMinutesIncluded(),
                    t.getSmsIncluded(),
                    t.getDataIncluded(),
                    0.5, 0.2, 0.1, // Эти значения нужно брать из оригинала
                    static_cast<TariffState>(statusChoice - 1)
                );
                t = updatedTariff;
                cout << "Статус тарифа успешно изменен!\n";
                return;
            }
        }
    }

    void manageUsers() {
        while (true) {
            cout << "\n=== УПРАВЛЕНИЕ ПОЛЬЗОВАТЕЛЯМИ ===\n";
            cout << "1. Просмотр всех пользователей\n";
            cout << "2. Добавить оператора\n";
            cout << "3. Добавить пользователя-абонента\n";
            cout << "4. Назад\n";
            cout << "Выбор: ";

            int choice;
            if (!(cin >> choice)) {
                clearInputBuffer();
                continue;
            }

            switch (choice) {
            case 1:
                displayAllUsers();
                break;
            case 2:
                addNewOperator();
                break;
            case 3:
                addNewSubscriberUser();
                break;
            case 4:
                return;
            default:
                cout << "Неверный выбор!\n";
            }
        }
    }

    void displayAllUsers() {
        cout << "\n=== СПИСОК ПОЛЬЗОВАТЕЛЕЙ ===\n";
        if (dataManager.getUsers().empty()) {
            cout << "Пользователи не найдены.\n";
            return;
        }

        for (const auto user : dataManager.getUsers()) {
            cout << "ID: " << user->getId()
                << ", Логин: " << user->getLogin()
                << ", Роль: ";
            switch (user->getRole()) {
            case UserRole::ADMINISTRATOR:
                cout << "Администратор";
                break;
            case UserRole::OPERATOR:
                cout << "Оператор";
                break;
            case UserRole::SUBSCRIBER_USER:
            {
                SubscriberUser* subUser = dynamic_cast<SubscriberUser*>(user);
                if (subUser) {
                    Subscriber* sub = dataManager.findSubscriberById(subUser->getSubscriberId());
                    cout << "Абонент (ID клиента: " << subUser->getSubscriberId();
                    if (sub) {
                        cout << ", " << sub->getFullName();
                    }
                    cout << ")";
                }
            }
            break;
            }
            cout << endl;
        }
    }

    void addNewOperator() {
        cout << "\n=== ДОБАВЛЕНИЕ НОВОГО ОПЕРАТОРА ===\n";

        int id = dataManager.getUsers().size() + 1;
        string login, password;

        cout << "Логин: ";
        cin >> login;

        if (login.empty()) {
            cout << "Ошибка: логин не может быть пустым!\n";
            return;
        }

        // Проверка на существующий логин
        for (const auto user : dataManager.getUsers()) {
            if (user->getLogin() == login) {
                cout << "Ошибка: пользователь с таким логином уже существует!\n";
                return;
            }
        }

        cout << "Пароль: ";
        cin >> password;

        if (password.empty()) {
            cout << "Ошибка: пароль не может быть пустым!\n";
            return;
        }

        Operator* newOperator = new Operator(id, login, password);
        dataManager.addUser(newOperator);

        cout << "Оператор успешно добавлен!\n";
    }

    void addNewSubscriberUser() {
        cout << "\n=== ДОБАВЛЕНИЕ ПОЛЬЗОВАТЕЛЯ-АБОНЕНТА ===\n";

        // Показать существующих абонентов
        cout << "Существующие абоненты:\n";
        for (const auto& sub : dataManager.getSubscribers()) {
            cout << "ID: " << sub.getId() << ", " << sub.getFullName()
                << ", Телефон: " << sub.getPhone() << endl;
        }

        int subscriberId;
        cout << "Введите ID абонента: ";
        if (!(cin >> subscriberId)) {
            clearInputBuffer();
            cout << "Ошибка: неверный ID!\n";
            return;
        }

        Subscriber* subscriber = dataManager.findSubscriberById(subscriberId);
        if (!subscriber) {
            cout << "Ошибка: абонент не найден!\n";
            return;
        }

        // Проверить, не создан ли уже пользователь для этого абонента
        if (subscriber->getUserId() != -1) {
            cout << "Ошибка: для этого абонента уже создана учетная запись!\n";
            return;
        }

        int userId = dataManager.getUsers().size() + 1;
        string login = subscriber->getPhone(); // Логин - номер телефона
        string password;

        // Проверка на существующий логин
        for (const auto user : dataManager.getUsers()) {
            if (user->getLogin() == login) {
                cout << "Ошибка: пользователь с таким логином (номером телефона) уже существует!\n";
                return;
            }
        }

        cout << "Пароль: ";
        cin >> password;

        if (password.empty()) {
            cout << "Ошибка: пароль не может быть пустым!\n";
            return;
        }

        SubscriberUser* newSubUser = new SubscriberUser(userId, login, password, subscriberId);
        dataManager.addUser(newSubUser);
        subscriber->setUserId(userId);

        cout << "Пользователь-абонент успешно добавлен!\n";
        cout << "Логин: " << login << "\nПароль: " << password << endl;
    }

    void generateReports() {
        while (true) {
            cout << "\n=== ФОРМИРОВАНИЕ ОТЧЕТОВ ===\n";
            cout << "1. Финансовый отчет\n";
            cout << "2. Отчет по абонентам\n";
            cout << "3. Отчет по платежам\n";
            cout << "4. Назад\n";
            cout << "Выбор: ";

            int choice;
            if (!(cin >> choice)) {
                clearInputBuffer();
                continue;
            }

            switch (choice) {
            case 1:
                generateFinancialReport();
                break;
            case 2:
                generateSubscriberReport();
                break;
            case 3:
                generatePaymentsReport();
                break;
            case 4:
                return;
            default:
                cout << "Неверный выбор!\n";
            }
        }
    }

    void generateFinancialReport() {
        double totalIncome = 0;
        double totalFees = 0;
        int paymentCount = 0;

        cout << "\n=== ФИНАНСОВЫЙ ОТЧЕТ ===\n";

        for (const auto& payment : dataManager.getPayments()) {
            double amount = payment.getAmount();
            if (amount > 0) {
                totalIncome += amount;
            }
            else {
                totalFees += abs(amount);
            }
            paymentCount++;
        }

        cout << "Общая выручка: " << totalIncome << " руб.\n";
        cout << "Всего списано абонентских плат: " << totalFees << " руб.\n";
        cout << "Количество платежей: " << paymentCount << endl;
        cout << "Количество абонентов: " << dataManager.getSubscribers().size() << endl;
        cout << "Средний доход на абонента: "
            << (dataManager.getSubscribers().empty() ? 0 : totalIncome / dataManager.getSubscribers().size())
            << " руб.\n";
    }

    void generateSubscriberReport() {
        cout << "\n=== ОТЧЕТ ПО АБОНЕНТАМ ===\n";

        int totalCount = dataManager.getSubscribers().size();
        int activeCount = 0;
        int registeredCount = 0;
        int inactiveCount = 0;
        int terminatedCount = 0;
        double totalBalance = 0;

        for (const auto& sub : dataManager.getSubscribers()) {
            switch (sub.getState()) {
            case SubscriberState::REGISTERED: registeredCount++; break;
            case SubscriberState::VERIFIED: activeCount++; break;
            case SubscriberState::INACTIVE: inactiveCount++; break;
            case SubscriberState::TERMINATED: terminatedCount++; break;
            }
            totalBalance += sub.getBalance();
        }

        cout << "Всего абонентов: " << totalCount << endl;
        cout << "  Зарегистрированных: " << registeredCount << endl;
        cout << "  Верифицированных: " << activeCount << endl;
        cout << "  Неактивных: " << inactiveCount << endl;
        cout << "  Отключенных: " << terminatedCount << endl;
        cout << "Общая сумма на счетах: " << totalBalance << " руб.\n";
        cout << "Средний баланс: "
            << (totalCount == 0 ? 0 : totalBalance / totalCount)
            << " руб.\n";
    }

    void generatePaymentsReport() {
        cout << "\n=== ОТЧЕТ ПО ПЛАТЕЖАМ ===\n";

        if (dataManager.getPayments().empty()) {
            cout << "Платежи не найдены.\n";
            return;
        }

        cout << "Последние 10 платежей:\n";
        int count = 0;
        for (auto it = dataManager.getPayments().rbegin();
            it != dataManager.getPayments().rend() && count < 10; ++it, ++count) {
            it->display();
            cout << "------------------------\n";
        }
    }

    void manageServices() {
        while (true) {
            cout << "\n=== УПРАВЛЕНИЕ ДОПОЛНИТЕЛЬНЫМИ УСЛУГАМИ ===\n";
            cout << "1. Просмотр всех услуг\n";
            cout << "2. Добавить услугу\n";
            cout << "3. Изменить статус услуги (активна/неактивна)\n";
            cout << "4. Подключить услугу абоненту\n";
            cout << "5. Просмотреть подключенные услуги абонента\n";
            cout << "6. Назад\n";
            cout << "Выбор: ";

            int choice;
            if (!(cin >> choice)) {
                clearInputBuffer();
                continue;
            }

            switch (choice) {
            case 1: displayAllAdditionalServices(); break;
            case 2: addNewAdditionalService(); break;
            case 3: changeAdditionalServiceStatus(); break;
            case 4: connectServiceToSubscriber(); break;
            case 5: viewSubscriberConnectedServices(); break;
            case 6: return;
            default: cout << "Неверный выбор!\n";
            }
        }
    }

    void registerNewSubscriber() {
        cout << "\n=== РЕГИСТРАЦИЯ НОВОГО АБОНЕНТА ===\n";

        int id = dataManager.getSubscribers().size() + 1;
        string firstName, lastName, phone, passport, birthDate;
        int year, month, day;

        cout << "Имя: ";
        cin >> firstName;

        if (!InputValidator::isValidName(firstName)) {
            cout << "Ошибка: неверное имя!\n";
            return;
        }

        cout << "Фамилия: ";
        cin >> lastName;

        if (!InputValidator::isValidName(lastName)) {
            cout << "Ошибка: неверная фамилия!\n";
            return;
        }

        cout << "Номер телефона (9 цифр): ";
        cin >> phone;

        if (!InputValidator::isValidPhoneNumber(phone)) {
            cout << "Ошибка: Неверный формат номера телефона!\n";
            return;
        }

        if (dataManager.findSubscriberByPhone(phone)) {
            cout << "Ошибка: Абонент с таким номером уже существует!\n";
            return;
        }

        cout << "Номер паспорта: ";
        cin >> passport;

        if (passport.empty()) {
            cout << "Ошибка: номер паспорта не может быть пустым!\n";
            return;
        }

        cout << "Дата рождения (год месяц день через пробел): ";
        if (!(cin >> year >> month >> day)) {
            clearInputBuffer();
            cout << "Ошибка: неверный формат даты!\n";
            return;
        }

        if (year < 1900 || year > 2024 || month < 1 || month > 12 || day < 1 || day > 31) {
            cout << "Ошибка: неверная дата!\n";
            return;
        }

        if (!InputValidator::isAdult(year, month, day)) {
            cout << "Ошибка: Абонент должен быть совершеннолетним!\n";
            return;
        }

        birthDate = to_string(year) + "-" + to_string(month) + "-" + to_string(day);

        // Выбор тарифа
        displayAllTariffs();
        if (dataManager.getTariffs().empty()) {
            cout << "Ошибка: нет доступных тарифов!\n";
            return;
        }

        int tariffChoice;
        cout << "Выберите ID тарифа: ";
        if (!(cin >> tariffChoice)) {
            clearInputBuffer();
            cout << "Ошибка: неверный выбор!\n";
            return;
        }

        // Проверка существования тарифа
        Tariff* selectedTariff = dataManager.findTariffById(tariffChoice);
        if (!selectedTariff) {
            cout << "Ошибка: Тариф не найден!\n";
            return;
        }

        Subscriber newSubscriber(id, firstName, lastName, phone, passport, birthDate, tariffChoice);
        dataManager.addSubscriber(newSubscriber);

        // Создать пакет услуг на основе тарифа
        ServicePackage* sp = new ServicePackage(
            id,
            selectedTariff->getMinutesIncluded(),
            selectedTariff->getSmsIncluded(),
            selectedTariff->getDataIncluded()
        );
        newSubscriber.setServicePackage(sp);

        cout << "\nАбонент успешно зарегистрирован!\n";
        cout << "ID абонента: " << id << endl;
        cout << "Тариф: " << selectedTariff->getName() << endl;

        // Предложить создать учетную запись для абонента
        cout << "\nСоздать учетную запись для этого абонента? (1-Да, 2-Нет): ";
        int createAccount;
        if (!(cin >> createAccount)) {
            clearInputBuffer();
            cout << "Учетная запись не создана.\n";
            return;
        }

        if (createAccount == 1) {
            int userId = dataManager.getUsers().size() + 1;
            string login = phone;
            string password;

            cout << "Пароль для учетной записи: ";
            cin >> password;

            SubscriberUser* newUser = new SubscriberUser(userId, login, password, id);
            dataManager.addUser(newUser);

            // Обновить ID пользователя у абонента
            Subscriber* addedSubscriber = dataManager.findSubscriberById(id);
            if (addedSubscriber) {
                addedSubscriber->setUserId(userId);
            }

            cout << "Учетная запись создана!\n";
            cout << "Логин: " << login << "\nПароль: " << password << endl;
        }
    }

    void processPaymentMenu() {
        cout << "\n=== ОБРАБОТКА ПЛАТЕЖА ===\n";

        string phone;
        cout << "Введите номер телефона абонента: ";
        cin >> phone;

        Subscriber* sub = dataManager.findSubscriberByPhone(phone);
        if (!sub) {
            cout << "Ошибка: Абонент не найден!\n";
            return;
        }

        sub->display();

        double amount;
        cout << "Введите сумму пополнения: ";
        if (!(cin >> amount)) {
            clearInputBuffer();
            cout << "Ошибка: неверная сумма!\n";
            return;
        }

        if (!InputValidator::isValidAmount(amount)) {
            cout << "Ошибка: сумма должна быть от 0 до 1,000,000 руб.\n";
            return;
        }

        cout << "Выберите тип платежа:\n";
        cout << "1. Наличные\n";
        cout << "2. Банковская карта\n";
        cout << "3. Электронный кошелек\n";
        cout << "Выбор: ";

        int paymentType;
        if (!(cin >> paymentType) || paymentType < 1 || paymentType > 3) {
            clearInputBuffer();
            cout << "Ошибка: неверный тип платежа!\n";
            return;
        }

        PaymentType type;
        switch (paymentType) {
        case 1: type = PaymentType::CASH; break;
        case 2: type = PaymentType::BANK_CARD; break;
        case 3: type = PaymentType::E_WALLET; break;
        default:
            cout << "Неверный тип платежа!\n";
            return;
        }

        billingManager.processPayment(sub->getId(), amount, type);
    }

    void manageSubscriberServices() {
        cout << "\n=== УПРАВЛЕНИЕ УСЛУГАМИ АБОНЕНТА ===\n";

        string phone;
        cout << "Введите номер телефона абонента: ";
        cin >> phone;

        Subscriber* sub = dataManager.findSubscriberByPhone(phone);
        if (!sub) {
            cout << "Ошибка: Абонент не найден!\n";
            return;
        }

        sub->display();

        ServicePackage* sp = sub->getServicePackage();
        if (sp) {
            cout << "\nТекущий пакет услуг:\n";
            cout << "Остаток минут: " << sp->getRemainingMinutes() << endl;
            cout << "Остаток SMS: " << sp->getRemainingSMS() << endl;
            cout << "Остаток данных: " << sp->getRemainingData() << " ГБ\n";
        }
        else {
            cout << "У абонента нет активного пакета услуг.\n";
        }
    }

    void viewSubscriberInfo() {
        cout << "\n=== ПОИСК АБОНЕНТА ===\n";

        string phone;
        cout << "Введите номер телефона абонента: ";
        cin >> phone;

        Subscriber* sub = dataManager.findSubscriberByPhone(phone);
        if (!sub) {
            cout << "Ошибка: Абонент не найден!\n";
            return;
        }

        sub->display();

        // Показать пакет услуг
        ServicePackage* sp = sub->getServicePackage();
        if (sp) {
            cout << "\nПакет услуг:\n";
            cout << "Остаток минут: " << sp->getRemainingMinutes() << endl;
            cout << "Остаток SMS: " << sp->getRemainingSMS() << endl;
            cout << "Остаток данных: " << sp->getRemainingData() << " ГБ\n";
        }

        // Показать тариф
        Tariff* tariff = dataManager.findTariffById(sub->getTariffId());
        if (tariff) {
            cout << "\nТекущий тариф:\n";
            tariff->display();
        }

        // Показать последние платежи
        cout << "\n=== ПОСЛЕДНИЕ ПЛАТЕЖИ ===\n";
        vector<Payment> subscriberPayments = dataManager.getPaymentsBySubscriberId(sub->getId());

        if (subscriberPayments.empty()) {
            cout << "Платежей не найдено.\n";
            return;
        }

        int count = 0;
        for (auto it = subscriberPayments.rbegin(); it != subscriberPayments.rend() && count < 5; ++it, ++count) {
            it->display();
            cout << "------------------------\n";
        }
    }

    void displayAllAdditionalServices() {
        cout << "\n=== СПИСОК ДОПОЛНИТЕЛЬНЫХ УСЛУГ ===\n";
        vector<AdditionalService>& services = dataManager.getAdditionalServices();
        if (services.empty()) {
            cout << "Услуги не найдены.\n";
            return;
        }

        for (const auto& service : services) {
            service.display();
        }
    }

    void addNewAdditionalService() {
        cout << "\n=== ДОБАВЛЕНИЕ НОВОЙ УСЛУГИ ===\n";

        int id = dataManager.getAdditionalServices().size() + 1;
        string name, description;
        double monthlyCost;
        int categoryChoice;

        cout << "Название услуги: ";
        cin.ignore();
        getline(cin, name);

        cout << "Описание: ";
        getline(cin, description);

        cout << "Ежемесячная стоимость (руб.): ";
        if (!(cin >> monthlyCost) || monthlyCost < 0) {
            cout << "Ошибка: неверная стоимость!\n";
            clearInputBuffer();
            return;
        }

        cout << "Выберите категорию услуги:\n";
        cout << "1. Голосовая связь\n";
        cout << "2. SMS/MMS\n";
        cout << "3. Мобильный интернет\n";
        cout << "4. Дополнительная услуга\n";
        cout << "Выбор: ";
        if (!(cin >> categoryChoice) || categoryChoice < 1 || categoryChoice > 4) {
            cout << "Ошибка: неверный выбор категории!\n";
            clearInputBuffer();
            return;
        }

        ServiceCategory category;
        switch (categoryChoice) {
        case 1: category = ServiceCategory::VOICE_CALL; break;
        case 2: category = ServiceCategory::SMS_MMS; break;
        case 3: category = ServiceCategory::MOBILE_DATA; break;
        case 4: category = ServiceCategory::VALUE_ADDED; break;
        default: category = ServiceCategory::VALUE_ADDED;
        }

        AdditionalService newService(id, name, monthlyCost, description, category, true);
        dataManager.addAdditionalService(newService);

        cout << "Услуга успешно добавлена!\n";
    }

    void ConsoleUI::changeAdditionalServiceStatus() {
        cout << "\n=== ИЗМЕНЕНИЕ СТАТУСА УСЛУГИ ===\n";
        displayAllAdditionalServices();

        vector<AdditionalService>& services = dataManager.getAdditionalServices();
        if (services.empty()) {
            return;
        }

        int serviceId;
        cout << "Введите ID услуги: ";
        if (!(cin >> serviceId)) {
            clearInputBuffer();
            cout << "Ошибка: неверный ID!\n";
            return;
        }

        AdditionalService* service = dataManager.findAdditionalServiceById(serviceId);
        if (!service) {
            cout << "Ошибка: услуга не найдена!\n";
            return;
        }

        cout << "Текущий статус: " << (service->getIsActive() ? "Активна" : "Неактивна") << endl;
        cout << "Изменить статус на (1-Активна, 0-Неактивна): ";
        int status;
        if (!(cin >> status) || (status != 0 && status != 1)) {
            cout << "Ошибка: неверный статус!\n";
            clearInputBuffer();
            return;
        }

        service->setActive(status == 1);
        cout << "Статус услуги успешно изменен!\n";
    }

    void ConsoleUI::connectServiceToSubscriber() {
        cout << "\n=== ПОДКЛЮЧЕНИЕ УСЛУГИ АБОНЕНТУ ===\n";

        // Показать всех абонентов
        vector<Subscriber>& subscribers = dataManager.getSubscribers();
        if (subscribers.empty()) {
            cout << "Нет зарегистрированных абонентов.\n";
            return;
        }

        cout << "Список абонентов:\n";
        for (const auto& sub : subscribers) {
            cout << "ID: " << sub.getId() << ", " << sub.getFullName()
                << ", Телефон: " << sub.getPhone() << endl;
        }

        int subscriberId;
        cout << "Введите ID абонента: ";
        if (!(cin >> subscriberId)) {
            clearInputBuffer();
            cout << "Ошибка: неверный ID!\n";
            return;
        }

        Subscriber* subscriber = dataManager.findSubscriberById(subscriberId);
        if (!subscriber) {
            cout << "Ошибка: абонент не найден!\n";
            return;
        }

        // Показать доступные услуги
        vector<AdditionalService>& services = dataManager.getAdditionalServices();
        if (services.empty()) {
            cout << "Нет доступных дополнительных услуг.\n";
            return;
        }

        cout << "Список доступных услуг:\n";
        for (const auto& service : services) {
            if (service.getIsActive()) {
                cout << "ID: " << service.getId() << ", " << service.getName()
                    << ", Стоимость: " << service.getMonthlyCost() << " руб./мес." << endl;
            }
        }

        int serviceId;
        cout << "Введите ID услуги для подключения: ";
        if (!(cin >> serviceId)) {
            clearInputBuffer();
            cout << "Ошибка: неверный ID!\n";
            return;
        }

        AdditionalService* service = dataManager.findAdditionalServiceById(serviceId);
        if (!service || !service->getIsActive()) {
            cout << "Ошибка: услуга не найдена или неактивна!\n";
            return;
        }

        // Проверим, не подключена ли уже эта услуга у абонента
        vector<ConnectedService> connected = dataManager.getConnectedServicesBySubscriber(subscriberId);
        for (const auto& cs : connected) {
            if (cs.getServiceId() == serviceId && cs.getIsActive()) {
                cout << "Ошибка: эта услуга уже подключена у абонента!\n";
                return;
            }
        }

        // Создаем подключенную услугу
        int newId = 1;
        for (const auto& cs : connected) {
            if (cs.getId() >= newId) newId = cs.getId() + 1;
        }

        ConnectedService newCS(newId, subscriberId, serviceId, getCurrentDateTime(), true);
        dataManager.addConnectedService(newCS);

        cout << "Услуга успешно подключена абоненту!\n";
    }

    void ConsoleUI::viewSubscriberConnectedServices() {
        cout << "\n=== ПРОСМОТР ПОДКЛЮЧЕННЫХ УСЛУГ АБОНЕНТА ===\n";

        // Показать всех абонентов
        vector<Subscriber>& subscribers = dataManager.getSubscribers();
        if (subscribers.empty()) {
            cout << "Нет зарегистрированных абонентов.\n";
            return;
        }

        cout << "Список абонентов:\n";
        for (const auto& sub : subscribers) {
            cout << "ID: " << sub.getId() << ", " << sub.getFullName()
                << ", Телефон: " << sub.getPhone() << endl;
        }

        int subscriberId;
        cout << "Введите ID абонента: ";
        if (!(cin >> subscriberId)) {
            clearInputBuffer();
            cout << "Ошибка: неверный ID!\n";
            return;
        }

        Subscriber* subscriber = dataManager.findSubscriberById(subscriberId);
        if (!subscriber) {
            cout << "Ошибка: абонент не найден!\n";
            return;
        }

        vector<ConnectedService> connected = dataManager.getConnectedServicesBySubscriber(subscriberId);
        if (connected.empty()) {
            cout << "У абонента нет подключенных дополнительных услуг.\n";
            return;
        }

        cout << "Подключенные услуги абонента " << subscriber->getFullName() << ":\n";
        for (const auto& cs : connected) {
            AdditionalService* service = dataManager.findAdditionalServiceById(cs.getServiceId());
            if (service) {
                cout << "Услуга: " << service->getName()
                    << ", Дата подключения: " << cs.getActivationDate()
                    << ", Статус: " << (cs.getIsActive() ? "Активна" : "Неактивна") << endl;
            }
        }
    }
};

// ==================== ТОЧКА ВХОДА ====================
int main() {
    setlocale(LC_ALL, "Russian");

    ConsoleUI ui;
    ui.run();

    return 0;
}
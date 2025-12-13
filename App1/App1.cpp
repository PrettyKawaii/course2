#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <ctime>
#include <iomanip>
#include <locale>

using namespace std;

// ================= ПЕРЕЧИСЛЕНИЯ =================

enum class Role { ADMINISTRATOR, OPERATOR };

enum class SubscriberState { REGISTERED, VERIFIED, INACTIVE, TERMINATED };

enum class TariffState { AVAILABLE, DISCONTINUED, PROMOTIONAL };

enum class PaymentType { CASH, BANK_CARD, E_WALLET, DIRECT_DEBIT };

// ================= КЛАСС USER =================

class User {
protected:
    string login;
    string password;
    Role role;

public:
    User(const string& l, const string& p, Role r) : login(l), password(p), role(r) {}
    virtual ~User() = default;

    bool authenticate(const string& l, const string& p) const {
        return login == l && password == p;
    }

    Role getRole() const { return role; }
};

class Administrator : public User {
public:
    Administrator(const string& l, const string& p)
        : User(l, p, Role::ADMINISTRATOR) {
    }
};

class Operator : public User {
public:
    Operator(const string& l, const string& p)
        : User(l, p, Role::OPERATOR) {
    }
};

// ================= КЛАСС TARIF =================

class Tariff {
private:
    int id;
    string name;
    double monthlyFee;
    TariffState state;

public:
    Tariff(int id, const string& name, double fee)
        : id(id), name(name), monthlyFee(fee), state(TariffState::AVAILABLE) {
    }

    int getId() const { return id; }
    string getName() const { return name; }
    double getFee() const { return monthlyFee; }

    void print() const {
        cout << "ID тарифа: " << id << " | " << name << " | Абонплата: " << monthlyFee << endl;
    }
};

// ================= КЛАСС SUBSCRIBER =================

class Subscriber {
private:
    int id;
    string fullName;
    string phone;
    double balance;
    SubscriberState state;
    Tariff* tariff;

public:
    Subscriber(int id, const string& name, const string& phone)
        : id(id), fullName(name), phone(phone), balance(0.0),
        state(SubscriberState::REGISTERED), tariff(nullptr) {
    }

    int getId() const { return id; }
    double getBalance() const { return balance; }

    void setTariff(Tariff* t) { tariff = t; }
    void addBalance(double amount) { balance += amount; }

    void print() const {
        cout << "ID: " << id << " | " << fullName << " | " << phone
            << " | Баланс: " << fixed << setprecision(2) << balance;
        if (tariff) cout << " | Тариф: " << tariff->getName();
        cout << endl;
    }
};

// ================= КЛАСС PAYMENT =================

class Payment {
private:
    int id;
    int subscriberId;
    double amount;
    time_t timestamp;
    PaymentType type;

public:
    Payment(int id, int sid, double amt, PaymentType t)
        : id(id), subscriberId(sid), amount(amt), type(t) {
        timestamp = time(nullptr);
    }

    void print() const {
        char buffer[26];
        ctime_s(buffer, sizeof(buffer), &timestamp);
        cout << "Платеж #" << id << " | Абонент: " << subscriberId
            << " | Сумма: " << amount << " | " << buffer;
    }
};

// ================= BILLING MANAGER =================

class BillingManager {
public:
    static bool processPayment(Subscriber& s, double amount) {
        if (amount <= 0) {
            cout << "Ошибка: некорректная сумма" << endl;
            return false;
        }
        s.addBalance(amount);
        return true;
    }
};

// ================= МЕНЮ =================

void operatorMenu() {
    cout << "\n--- Меню оператора ---\n";
    cout << "1. Добавить абонента\n";
    cout << "2. Просмотреть абонентов\n";
    cout << "3. Пополнить баланс\n";
    cout << "0. Выход\n";
}

void adminMenu() {
    cout << "\n--- Меню администратора ---\n";
    cout << "1. Просмотреть тарифы\n";
    cout << "0. Выход\n";
}

// ================= MAIN =================

int main() {
    setlocale(LC_ALL, "Russian");
    vector<User*> users;
    vector<Subscriber> subscribers;
    vector<Tariff> tariffs;
    vector<Payment> payments;

    users.push_back(new Administrator("admin", "admin"));
    users.push_back(new Operator("operator", "1234"));

    tariffs.emplace_back(1, "Старт", 15.0);
    tariffs.emplace_back(2, "Комфорт", 25.0);

    string login, password;
    cout << "Логин: "; cin >> login;
    cout << "Пароль: "; cin >> password;

    User* currentUser = nullptr;
    for (auto u : users) {
        if (u->authenticate(login, password)) {
            currentUser = u;
            break;
        }
    }

    if (!currentUser) {
        cout << "Ошибка авторизации" << endl;
        return 0;
    }

    int choice = -1;
    int nextSubId = 1;
    int nextPayId = 1;

    if (currentUser->getRole() == Role::OPERATOR) {
        while (choice != 0) {
            operatorMenu();
            cin >> choice;
            if (choice == 1) {
                string name, phone;
                cout << "ФИО: "; cin.ignore(); getline(cin, name);
                cout << "Телефон: "; getline(cin, phone);
                Subscriber s(nextSubId++, name, phone);
                s.setTariff(&tariffs[0]);
                subscribers.push_back(s);
            }
            else if (choice == 2) {
                for (auto& s : subscribers) s.print();
            }
            else if (choice == 3) {
                int id; double amt;
                cout << "ID абонента: "; cin >> id;
                cout << "Сумма: "; cin >> amt;
                for (auto& s : subscribers) {
                    if (s.getId() == id) {
                        if (BillingManager::processPayment(s, amt)) {
                            payments.emplace_back(nextPayId++, id, amt, PaymentType::CASH);
                        }
                    }
                }
            }
        }
    }
    else {
        while (choice != 0) {
            adminMenu();
            cin >> choice;
            if (choice == 1) {
                for (auto& t : tariffs) t.print();
            }
        }
    }

    for (auto u : users) delete u;
    cout << "Работа завершена" << endl;
    return 0;
}

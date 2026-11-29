#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <unordered_set>

using namespace std;

class Deposit {
private:
    string name;
    double amount;
    string currency;
    double rate;

public:
    Deposit() : name(""), amount(0.0), currency(""), rate(0.0) {}
    Deposit(string n, double a, string c, double r)
        : name(n), amount(a), currency(c), rate(r) {}

    string getName() const { return name; }
    double getAmount() const { return amount; }
    string getCurrency() const { return currency; }
    double getRate() const { return rate; }

    bool operator<(const Deposit& other) const {
        return name < other.name;
    }

    bool operator==(const Deposit& other) const {
        return name == other.name &&
               amount == other.amount &&
               currency == other.currency &&
               rate == other.rate;
    }

    friend ostream& operator<<(ostream& os, const Deposit& d) {
        os << "Название: " << d.name
           << " | Сумма: " << d.amount << " " << d.currency
           << " | Ставка: " << d.rate << "%";
        return os;
    }
};


struct DepositHash {
    size_t operator()(const Deposit& d) const {
        size_t h1 = hash<string>()(d.getName());
        size_t h2 = hash<double>()(d.getAmount());
        return h1 ^ (h2 << 1);
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    ifstream fin("input.txt");
    if (!fin.is_open()) {
        cout << "Ошибка открытия файла input.txt!" << endl;
        return 1;
    }

    set<Deposit> depositSet;
    unordered_set<Deposit, DepositHash> depositUnorderedSet;

    string name, currency;
    double amount, rate;

    while (fin >> name >> amount >> currency >> rate) {
        Deposit temp(name, amount, currency, rate);
        depositSet.insert(temp);
        depositUnorderedSet.insert(temp);
    }
    fin.close();

    cout << "Контейнер std::set (сортировка по названию):" << endl;
    for (const auto& item : depositSet) {
        cout << item << endl;
    }
    cout << endl;

    cout << "Контейнер std::unordered_set:" << endl;
    for (const auto& item : depositUnorderedSet) {
        cout << item << endl;
    }

    return 0;
}

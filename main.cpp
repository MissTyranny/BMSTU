#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <deque>
#include <algorithm>
#include <iterator>
using namespace std;
class Deposit {
private:
    string name;     // название вклада
    double amount;   // сумма вклада
    string currency; // тип валюты
    double rate;     // ставка в % годовых

public:
    Deposit() {
        name = "";
        amount = 0.0;
        currency = "";
        rate = 0.0;
    }
    Deposit(string n, double a, string c, double r) {
        name = n;
        amount = a;
        currency = c;
        rate = r;
    }

    bool operator<(const Deposit& drugoi) const {
        return name < drugoi.name;
    }

    friend ostream& operator<<(ostream& out, const Deposit& d);
};

ostream& operator<<(ostream& out, const Deposit& d) {
    out << "Название: " << d.name 
        << " | Сумма: " << d.amount << " " << d.currency 
        << " | Ставка: " << d.rate << "%";
    return out;
}

int main() {
    setlocale(LC_ALL, "Russian");

    ifstream fin("input.txt");
    if (!fin.is_open()) {
        cout << "Ошибка открытия файла input.txt!" << endl;
        return 1;
    }

    vector<Deposit> vec; // исходный контейнер vector
    string name, currency;
    double amount, rate;

    while (fin >> name >> amount >> currency >> rate) {
        Deposit temp(name, amount, currency, rate);
        vec.push_back(temp);
    }
    fin.close();

    ofstream file("output.txt");
    if (!file.is_open()) {
        cout << "Ошибка создания файла output.txt!" << endl;
        return 1;
    }

    file << "Исходный контейнер (vector):" << endl;
    for (int i = 0; i < vec.size(); i++) {
        file << vec[i] << endl;
    }
    file << endl;

    sort(vec.begin(), vec.end());

    file << "Контейнер после сортировки по названию (vector):" << endl;
    for (int i = 0; i < vec.size(); i++) {
        file << vec[i] << endl;
    }
    file << endl;

    deque<Deposit> deq;
    copy(vec.begin(), vec.end(), back_inserter(deq));

    file << "Скопированный контейнер (deque):" << endl;
    for (int i = 0; i < deq.size(); i++) {
        file << deq[i] << endl;
    }

    file.close();
    cout << "Готово, результаты записаны в output.txt" << endl;

    return 0;
}

#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>
#include <sstream>
#include <clocale>
using namespace std;
struct Node {
    int data;
    Node* next;
    Node* prev;
};
Node* head = nullptr;
Node* tail = nullptr;
int listType = 0; // 1 - >, 2 - <>, 3 - >0, 4 - <>0
bool isNumber(const string& s, int& res) {
    if (s.empty()) return false;
    int start = 0;
    if (s[0] == '-' || s[0] == '+') {
        if (s.size() == 1) return false;
        start = 1;
    }
    for (int i = start; i < s.size(); i++) {
        if (!isdigit(s[i])) return false;
    }
    try {
        res = stoi(s);
    } catch (...) {
        return false;
    }
    return true;
}
void addNode(int val) {
    Node* newNode = new Node;
    newNode->data = val;
    newNode->next = nullptr;
    newNode->prev = nullptr;
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
        if (listType == 3 || listType == 4) {
            newNode->next = head;
        }
        if (listType == 4) {
            newNode->prev = head;
        }
        return;
    }
    tail->next = newNode;
    if (listType == 2 || listType == 4) {
        newNode->prev = tail;
    }
    tail = newNode;
    if (listType == 3 || listType == 4) {
        tail->next = head;
    }
    if (listType == 4) {
        head->prev = tail;
    }
}
void printList() {
    if (head == nullptr) {
        cout << "Список пуст" << endl;
        return;
    }
    Node* cur = head;
    do {
        cout << cur->data << " ";
        cur = cur->next;
    } while (cur != nullptr && cur != head);
    cout << endl;
}
void findElem(int val) {
    if (head == nullptr) {
        cout << "Список пуст" << endl;
        return;
    }
    Node* cur = head;
    int pos = 1;
    bool flag = false;
    cout << "Позиции: ";
    do {
        if (cur->data == val) {
            cout << pos << " ";
            flag = true;
        }
        cur = cur->next;
        pos++;
    } while (cur != nullptr && cur != head);
    if (!flag) {
        cout << "нет такого элемента";
    }
    cout << endl;
}
void delNode(int val, bool delAll) {
    if (head == nullptr) {
        cout << "Список пуст" << endl;
        return;
    }
    Node* cur = head;
    Node* pred = nullptr;
    bool ok = false;
    int n = 0;
    Node* tmp = head;
    do {
        n++;
        tmp = tmp->next;
    } while (tmp != nullptr && tmp != head);
    int step = 0;
    while (cur != nullptr && step < n) {
        step++;
        Node* sled = cur->next;
        if (cur->data == val) {
            if (head == tail) {
                delete cur;
                head = nullptr;
                tail = nullptr;
                ok = true;
                break;
            } else if (cur == head) {
                head = sled;
                if (listType == 2) {
                    head->prev = nullptr;
                } else if (listType == 3) {
                    tail->next = head;
                } else if (listType == 4) {
                    head->prev = tail;
                    tail->next = head;
                }
                delete cur;
                ok = true;
                cur = head;
            } else if (cur == tail) {
                tail = pred;
                if (listType == 1 || listType == 2) {
                    tail->next = nullptr;
                } else if (listType == 3) {
                    tail->next = head;
                } else if (listType == 4) {
                    tail->next = head;
                    head->prev = tail;
                }
                delete cur;
                ok = true;
                cur = nullptr;
            } else {
                pred->next = sled;
                if (listType == 2 || listType == 4) {
                    sled->prev = pred;
                }
                delete cur;
                ok = true;
                cur = sled;
            }
            if (!delAll) break;
        } else {
            pred = cur;
            cur = sled;
        }
    }
    if (ok) cout << "Удалено" << endl;
    else cout << "Не найдено" << endl;
}
void clearList() {
    if (head == nullptr) return;
    if (listType == 3 || listType == 4) {
        tail->next = nullptr;
    }
    Node* cur = head;
    while (cur != nullptr) {
        Node* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
    head = nullptr;
    tail = nullptr;
}
void saveFile(const string& fileName) {
    ofstream fout(fileName);
    if (!fout.is_open()) {
        cout << "Не удалось открыть файл" << endl;
        return;
    }
    if (listType == 1) fout << ">" << endl;
    else if (listType == 2) fout << "<>" << endl;
    else if (listType == 3) fout << ">0" << endl;
    else if (listType == 4) fout << "<>0" << endl;
    if (head != nullptr) {
        Node* cur = head;
        do {
            fout << cur->data;
            cur = cur->next;
            if (cur != nullptr && cur != head) {
                fout << ",";
            }
        } while (cur != nullptr && cur != head);
    }
    fout << endl;
    fout.close();
    cout << "Сохранено" << endl;
}
void loadFromFile(const string& imya) {
    if (head != nullptr) {
        cout << "Сначала очистите текущий список" << endl;
        return;
    }
    ifstream fin(imya);
    if (!fin.is_open()) {
        cout << "Не удалось открыть файл" << endl;
        return;
    }
    string typeStr;
    if (!getline(fin, typeStr)) {
        cout << "Файл пустой" << endl;
        fin.close();
        return;
    }
    int newType = 0;
    if (typeStr == ">") newType = 1;
    else if (typeStr == "<>") newType = 2;
    else if (typeStr == ">0") newType = 3;
    else if (typeStr == "<>0") newType = 4;
    else {
        cout << "Неверный тип в файле" << endl;
        fin.close();
        return;
    }
    listType = newType;
    string line;
    if (getline(fin, line) && !line.empty()) {
        if (line.back() == ',') {
            cout << "Ошибка формата в файле" << endl;
            fin.close();
            return;
        }
        stringstream ss(line);
        string kusok;
        while (getline(ss, kusok, ',')) {
            int val;
            if (!isNumber(kusok, val)) {
                cout << "Некорректное число в файле" << endl;
                clearList();
                fin.close();
                return;
            }
            addNode(val);
        }
    }
    fin.close();
    cout << "Загружено" << endl;
}
int main(int argc, char* argv[]) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int count = -1;
    string elemStr = "";
    bool hasT = false, hasC = false, hasE = false;
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "-t" && !hasT && i + 1 < argc) {
            if (!isNumber(argv[++i], listType)) {
                cout << "Ошибка в параметре -t" << endl;
                return 1;
            }
            hasT = true;
        } else if (arg == "-c" && !hasC && i + 1 < argc) {
            if (!isNumber(argv[++i], count)) {
                cout << "Ошибка в параметре -c" << endl;
                return 1;
            }
            hasC = true;
        } else if (arg == "-e" && !hasE && i + 1 < argc) {
            elemStr = argv[++i];
            hasE = true;
        } else {
            cout << "Неверные параметры запуска" << endl;
            return 1;
        }
    }
    if (!hasT || !hasC || !hasE || listType < 1 || listType > 4 || count < 0) {
        cout << "Не хватает параметров или они неверные" << endl;
        return 1;
    }
    int schitano = 0;
    if (!elemStr.empty()) {
        if (elemStr.back() == ',') {
            cout << "Лишняя запятая в списке элементов" << endl;
            return 1;
        }
        stringstream ss(elemStr);
        string part;
        while (getline(ss, part, ',')) {
            int val;
            if (!isNumber(part, val)) {
                cout << "Не число в списке" << endl;
                clearList();
                return 1;
            }
            addNode(val);
            schitano++;
        }
    }
    if (schitano != count) {
        cout << "Количество элементов не совпадает с -c" << endl;
        clearList();
        return 1;
    }
    int vibor = -1;
    while (vibor != 0) {
        cout << "\n1. Добавить" << endl;
        cout << "2. Вывести" << endl;
        cout << "3. Найти" << endl;
        cout << "4. Удалить" << endl;
        cout << "5. Очистить список" << endl;
        cout << "6. Сохранить в файл" << endl;
        cout << "7. Загрузить из файла" << endl;
        cout << "0. Выход" << endl;
        cout << "> ";
        if (!(cin >> vibor)) {
            cin.clear();
            cin.ignore(10000, '\n');
            vibor = -1;
            cout << "Ошибка: введите число" << endl;
            continue;
        }
        if (vibor == 1) {
            int val;
            cout << "Число: ";
            if (!(cin >> val)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Неверное число" << endl;
                continue;
            }
            addNode(val);
        } else if (vibor == 2) {
            printList();
        } else if (vibor == 3) {
            int val;
            cout << "Что ищем: ";
            if (!(cin >> val)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Неверное число" << endl;
                continue;
            }
            findElem(val);
        } else if (vibor == 4) {
            int val, mode;
            cout << "Что удаляем: ";
            if (!(cin >> val)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Неверное число" << endl;
                continue;
            }
            cout << "1 - первое вхождение, 2 - все: ";
            if (!(cin >> mode)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Неверный режим" << endl;
                continue;
            }
            delNode(val, mode == 2);
        } else if (vibor == 5) {
            clearList();
            cout << "Список очищен" << endl;
        } else if (vibor == 6) {
            string fname;
            cout << "Имя файла: ";
            cin >> fname;
            saveFile(fname);
        } else if (vibor == 7) {
            string fname;
            cout << "Имя файла: ";
            cin >> fname;
            loadFromFile(fname);
        } else if (vibor != 0) {
            cout << "Нет такого пункта" << endl;
        }
    }
    clearList();
    return 0;
}

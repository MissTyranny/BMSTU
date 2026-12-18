#include <iostream>
#include <utility>

using namespace std;

class MyPoint {
    int x, y;
public:
    MyPoint(int a, int b) {
        x = a;
        y = b;
        cout << "Konstruktor MyPoint: " << x << " " << y << endl;
    }
    ~MyPoint() {
        cout << "Destruktor MyPoint: " << x << " " << y << endl;
    }
    void show() {
        cout << "x = " << x << ", y = " << y << endl;
    }
};

template<class T>
class MyUnique {
    T* p = nullptr;
public:
    MyUnique(T* ptr = nullptr) {
        p = ptr;
    }

    ~MyUnique() {
        delete p;
    }

    MyUnique(const MyUnique& obj) = delete;
    MyUnique& operator=(const MyUnique& obj) = delete;

    MyUnique(MyUnique&& obj) {
        p = obj.p;
        obj.p = nullptr;
    }

    MyUnique& operator=(MyUnique&& obj) {
        if (this != &obj) {
            delete p;
            p = obj.p;
            obj.p = nullptr;
        }
        return *this;
    }

    T* get() const {
        return p;
    }

    T& operator*() {
        return *p;
    }

    T* operator->() {
        return p;
    }
};

template<typename T, typename... Args>
MyUnique<T> Make_MyUnique(Args&&... args) {
    return MyUnique<T>(new T(forward<Args>(args)...));
}

template<class T>
class MyShared {
    T* p = nullptr;
    int* cnt = nullptr;

    void clear() {
        if (cnt) {
            (*cnt)--;
            if (*cnt == 0) {
                delete p;
                delete cnt;
            }
        }
    }

public:
    MyShared(T* ptr = nullptr) {
        p = ptr;
        if (p) {
            cnt = new int(1);
        }
    }

    ~MyShared() {
        clear();
    }

    MyShared(const MyShared& obj) {
        p = obj.p;
        cnt = obj.cnt;
        if (cnt) {
            (*cnt)++;
        }
    }

    MyShared& operator=(const MyShared& obj) {
        if (this != &obj) {
            clear();
            p = obj.p;
            cnt = obj.cnt;
            if (cnt) {
                (*cnt)++;
            }
        }
        return *this;
    }

    MyShared(MyShared&& obj) {
        p = obj.p;
        cnt = obj.cnt;
        obj.p = nullptr;
        obj.cnt = nullptr;
    }

    MyShared& operator=(MyShared&& obj) {
        if (this != &obj) {
            clear();
            p = obj.p;
            cnt = obj.cnt;
            obj.p = nullptr;
            obj.cnt = nullptr;
        }
        return *this;
    }

    T* get() const {
        return p;
    }

    int count() {
        if (cnt) return *cnt;
        return 0;
    }

    T& operator*() {
        return *p;
    }

    T* operator->() {
        return p;
    }
};

template<typename T, typename... Args>
MyShared<T> Make_MyShared(Args&&... args) {
    return MyShared<T>(new T(forward<Args>(args)...));
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Test MyUnique:" << endl;
    {
        auto p1 = Make_MyUnique<MyPoint>(10, 20);
        p1->show();
        (*p1).show();
        cout << "adres p1: " << p1.get() << endl;

        auto p2 = move(p1);
        cout << "posle move p1: " << p1.get() << endl;
        cout << "posle move p2: " << p2.get() << endl;
        p2->show();

        MyUnique<MyPoint> p3;
        p3 = move(p2);
        cout << "posle prisvaivaniya p3: " << p3.get() << endl;
        p3->show();
    }

    cout << endl << "Test MyShared:" << endl;
    {
        auto s1 = Make_MyShared<MyPoint>(5, 15);
        cout << "kol-vo ssilok: " << s1.count() << endl;

        {
            auto s2 = s1;
            MyShared<MyPoint> s3;
            s3 = s1;
            cout << "kol-vo ssilok: " << s1.count() << endl;
            s2->show();
            s3->show();
        }

        cout << "kol-vo ssilok posle bloka: " << s1.count() << endl;

        MyShared<MyPoint> s4;
        s4 = move(s1);
        cout << "posle move s1: " << s1.get() << endl;
        cout << "kol-vo ssilok s4: " << s4.count() << endl;
        s4->show();
    }

    return 0;
}

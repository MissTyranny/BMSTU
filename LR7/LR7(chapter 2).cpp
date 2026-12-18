#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;

mutex mtx;
condition_variable cv;
int finished_count = 0;
string last_finished = "";

void mult_func(string name, int n, vector<double> a, vector<double> b) {
    for (int i = 0; i < n; i++) {
        mtx.lock();
        cout << name << ": ";
        this_thread::sleep_for(chrono::milliseconds(10));
        cout << a[i] << " * " << b[i] << " = " << a[i] * b[i] << endl;
        mtx.unlock();
    }

    mtx.lock();
    finished_count++;
    last_finished = name;
    mtx.unlock();
    cv.notify_one();
}

void add_func(string name, int n, vector<double> a, vector<double> b) {
    for (int i = 0; i < n; i++) {
        lock_guard<mutex> lg(mtx);
        cout << name << ": ";
        this_thread::sleep_for(chrono::milliseconds(10));
        cout << a[i] << " + " << b[i] << " = " << a[i] + b[i] << endl;
    }

    {
        lock_guard<mutex> lg(mtx);
        finished_count++;
        last_finished = name;
    }
    cv.notify_one();
}

void rand_func(string name, int n) {
    for (int i = 0; i < n; i++) {
        lock_guard<mutex> lg(mtx);
        cout << name << ": ";
        this_thread::sleep_for(chrono::milliseconds(10));
        cout << rand() % 100 << endl;
    }

    {
        lock_guard<mutex> lg(mtx);
        finished_count++;
        last_finished = name;
    }
    cv.notify_one();
}

int main() {
    srand(time(0));

    int n1 = 20, n2 = 20, n3 = 20;
    vector<double> arr1(20), arr2(20);

    for (int i = 0; i < 20; i++) {
        arr1[i] = (rand() % 100) / 10.0;
        arr2[i] = (rand() % 100) / 10.0;
    }

    thread t1(mult_func, "thread1", n1, arr1, arr2);
    thread t2(add_func, "thread2", n2, arr1, arr2);
    thread t3(rand_func, "thread3", n3);

    t1.detach();
    t2.detach();
    t3.detach();

    unique_lock<mutex> ul(mtx);
    for (int i = 1; i <= 3; i++) {
        while (finished_count < i) {
            cv.wait(ul);
        }
        cout << "Polucheno opoveshenie ot " << last_finished << " (vsego: " << i << ")" << endl;
    }

    cout << "\nGlavniy potok zavershil rabotu." << endl;
    return 0;
}

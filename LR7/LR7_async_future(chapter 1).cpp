#include <iostream>
#include <future>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;

void mult_func(string name, int n, vector<double> a, vector<double> b) {
    for (int i = 0; i < n; i++) {
        cout << "\n" << name << ": ";
        this_thread::sleep_for(chrono::milliseconds(10));
        cout << a[i] << " * " << b[i] << " = " << a[i] * b[i];
    }
}

void add_func(string name, int n, vector<double> a, vector<double> b) {
    for (int i = 0; i < n; i++) {
        cout << "\n" << name << ": ";
        this_thread::sleep_for(chrono::milliseconds(10));
        cout << a[i] << " + " << b[i] << " = " << a[i] + b[i];
    }
}

void rand_func(string name, int n) {
    for (int i = 0; i < n; i++) {
        cout << "\n" << name << ": ";
        this_thread::sleep_for(chrono::milliseconds(10));
        cout << rand() % 100;
    }
}

int main() {
    srand(time(0));

    int n1 = 20, n2 = 20, n3 = 20;
    vector<double> arr1(20), arr2(20);

    for (int i = 0; i < 20; i++) {
        arr1[i] = (rand() % 100) / 10.0;
        arr2[i] = (rand() % 100) / 10.0;
    }

    future<void> f1 = async(launch::async, mult_func, "thread1", n1, arr1, arr2);
    future<void> f2 = async(launch::async, add_func, "thread2", n2, arr1, arr2);
    future<void> f3 = async(launch::async, rand_func, "thread3", n3);

    f1.get();
    f2.get();
    f3.get();

    cout << "\n\nGlavniy potok zavershil rabotu." << endl;
    return 0;
}

#include <iostream>
#include <thread>
#include <mutex>
#include <Windows.h>
#include <condition_variable>
#include <fstream>
#include <string>

using namespace std;

mutex mtx;
condition_variable cv;
bool ready = false;

// Поток, который ждёт сигнала и читает файл
void waitingThread()
{
    unique_lock<mutex> lock(mtx);
    cout << "Ожидающий поток: жду сигнал..." << endl;

    // ???? ???? ready ?? ?????? true
    while (!ready) {
        cv.wait(lock);
    }

    cout << "Ожидающий поток: сигнал получен! Читаю файл..." << endl;
    lock.unlock();

    // ?????? ????
    ifstream file("data.txt");
    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}

// Поток, который записывает данные в файл и подаёт сигнал
void signalingThread() {
    // Имитируем задержку перед началом работы
    Sleep(1000);

    {
        lock_guard<mutex> lk(mtx);
        ofstream file("data.txt");
        for (int i = 1; i <= 10; i++) {
            file << "Строка " << i << endl;
        }
        file.close();

        ready = true;
        cout << "Сигналящий поток: файл записан, ready = true" << endl;
    }

    cv.notify_one();
}

int main() {
    setlocale(LC_ALL, "ru");

    thread t1(waitingThread);
    thread t2(signalingThread);

    t1.join();
    t2.join();

    cout << "Готово." << endl;
    return 0;
}
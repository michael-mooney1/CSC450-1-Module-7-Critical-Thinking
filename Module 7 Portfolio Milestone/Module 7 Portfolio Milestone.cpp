#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

using namespace std;

mutex mtx;
condition_variable cv;
bool reachedTwenty = false;

void countUp() {
    for (int i = 0; i <= 20; i++) {
        {
            lock_guard<mutex> lock(mtx);
            cout << "Count up: " << i << endl;
        }
        this_thread::sleep_for(chrono::milliseconds(100));
    }

    {
        lock_guard<mutex> lock(mtx);
        reachedTwenty = true;
    }
    cv.notify_one();
}

void countDown() {
    unique_lock<mutex> lock(mtx);
    cv.wait(lock, [] { return reachedTwenty; });

    for (int i = 20; i >= 0; i--) {
        cout << "Count down: " << i << endl;
        lock.unlock();
        this_thread::sleep_for(chrono::milliseconds(100));
        lock.lock();
    }
}

int main()
{
    thread t1(countUp);
    thread t2(countDown);

    t1.join();
    t2.join();

    return 0;
}

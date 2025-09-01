// threads_counters.cpp
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

int main()
{
    std::mutex m;
    std::condition_variable cv;
    bool up_done = false; // protected by m

    // Thread 1: count up 1 to 20
    auto count_up = [&]
    {
        for (int i = 1; i <= 20; ++i)
        {
            std::lock_guard<std::mutex> lock(m);
            std::cout << "Up:   " << i << '\n';
        }
        {
            std::lock_guard<std::mutex> lock(m);
            up_done = true;
        }
        cv.notify_one(); // wake the down-counter
    };

    // Thread 2: wait until thread 1 finishes, then count down 20 to 0
    auto count_down = [&]
    {
        std::unique_lock<std::mutex> lock(m);
        cv.wait(lock, [&]
                { return up_done; }); // wait until up_done is true
        lock.unlock();

        for (int i = 20; i >= 0; --i)
        {
            std::lock_guard<std::mutex> lk(m);
            std::cout << "Down: " << i << '\n';
        }
    };

    std::thread t1(count_up);
    std::thread t2(count_down);

    t1.join();
    t2.join();
    return 0;
}

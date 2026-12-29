#include "thread_pool/ThreadPool.hpp"

#include <iostream>
#include <chrono>
#include <thread>

int main()
{
    ThreadPool pool(4);

    auto result = pool.submit([]()
    {
        std::this_thread::sleep_for(std::chrono::seconds(2));

        return 42;
    });

    std::cout << "Waiting for result...\n";

    int value = result.get();

    std::cout << "Result: " << value << '\n';

    return 0;
}
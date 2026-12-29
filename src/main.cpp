#include "thread_pool/ThreadPool.hpp"

#include <iostream>

int main()
{
    ThreadPool pool(4);

    for (int i = 0; i < 20; ++i)
    {
        pool.submit([i]()
    {
        std::cout << "Task " << i << " executing!\n";
    });
    }

    return 0;
}
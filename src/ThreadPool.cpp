#include "thread_pool/ThreadPool.hpp"

#include <iostream>
#include <stdexcept>

ThreadPool::ThreadPool(std::size_t thread_count)
{
    if (thread_count < 1){
        throw std::invalid_argument("Thread count must be greater than 0.");
    }

    workers_.reserve(thread_count);

    try
    {
        for (std::size_t i = 0; i < thread_count; ++i)
        {
            workers_.emplace_back([i]()
            {
                std::cout << "Worker " << i << " started.\n";
            });
        }
    }
    catch (...)
    {
        for (std::thread& worker : workers_)
        {
            if (worker.joinable())
            {
                worker.join();
            }
        }

        throw;
    }
}

void ThreadPool::submit()
{
    
}

ThreadPool::~ThreadPool()
{
    for (std::thread& worker : workers_)
    {
        if (worker.joinable())
        {
            worker.join();
        }
    }
}
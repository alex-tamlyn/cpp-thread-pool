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
            workers_.emplace_back(
                &ThreadPool::worker_loop,
                this,
                i
            );
        }
    }
    catch (...)
    {
        // Flag stop and join all existing threads on init fail.
        {
            std::lock_guard<std::mutex> lock(mutex_);
            stopping_ = true;
        }

        condition_.notify_all();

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

void ThreadPool::submit(std::function<void()> task)
{
    { // Mutex scope:
        std::lock_guard<std::mutex> lock(mutex_);

        if (stopping_){
            throw std::runtime_error("ThreadPool is stopping.");
        }

        tasks_.push(std::move(task));
    }

    condition_.notify_one();
}

void ThreadPool::worker_loop(std::size_t worker_id)
{
    std::cout << "Worker " << worker_id << " started.\n";

    while(true)
    {
        Task task;

        { // Mutex scope:
            std::unique_lock<std::mutex> lock(mutex_);

            condition_.wait(lock, [this]()
            { // Mutex and predicate to block and verify stop.
                return stopping_ || !tasks_.empty();
            });

            if (stopping_ && tasks_.empty())
            {
                std::cout << "Worker " << worker_id << " stopping.\n";
                return;
            }

            task = std::move(tasks_.front());
            tasks_.pop();
        }

        task();
    }
}

ThreadPool::~ThreadPool()
{
    {
        std::lock_guard<std::mutex> lock(mutex_);
        stopping_ = true;
    }

    condition_.notify_all();

    for (std::thread& worker : workers_)
    {
        if (worker.joinable())
        {
            worker.join();
        }
    }
}
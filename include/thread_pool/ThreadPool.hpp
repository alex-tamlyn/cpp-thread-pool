#pragma once

#include <cstddef>
#include <thread>
#include <vector>
#include <condition_variable>
#include <mutex>

class ThreadPool {
public:
    explicit ThreadPool(std::size_t thread_count);

    void submit();

    ~ThreadPool();

    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

private:
    void worker_loop(std::size_t worker_id);

    std::mutex mutex_;
    std::condition_variable condition_;
    bool stopping_ = false;

    std::vector<std::thread> workers_;
};
#pragma once

#include <cstddef>
#include <thread>
#include <vector>
#include <condition_variable>
#include <mutex>
#include <functional>
#include <queue>
#include <future>
#include <stdexcept>
#include <type_traits>
#include <utility>

class ThreadPool {
public:
    explicit ThreadPool(std::size_t thread_count);

    template <typename F>
    auto submit(F&& function)
        -> std::future<std::invoke_result_t<std::decay_t<F>&>>;

    ~ThreadPool();

    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

private:
    using Task = std::function<void()>;

    void worker_loop(std::size_t worker_id);
    
    std::vector<std::thread> workers_;

    std::queue<Task> tasks_;
    std::mutex mutex_;
    std::condition_variable condition_;
    bool stopping_ = false;
};

#include "ThreadPool.tpp"
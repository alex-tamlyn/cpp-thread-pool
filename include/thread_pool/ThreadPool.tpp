template <typename F>
auto ThreadPool::submit(F&& function)
    -> std::future<std::invoke_result_t<std::decay_t<F>&>>
{
    using ReturnType = std::invoke_result_t<std::decay_t<F>&>;

    auto task = std::make_shared<std::packaged_task<ReturnType()>>(
        std::forward<F>(function)
    );

    std::future<ReturnType> result = task->get_future();

    { // Mutex scope:
        std::lock_guard<std::mutex> lock(mutex_);

        if (stopping_){
            throw std::runtime_error("ThreadPool is stopping.");
        }

        tasks_.emplace([task]()
        {
            (*task)();
        });
    }

    condition_.notify_one();

    return result;
}
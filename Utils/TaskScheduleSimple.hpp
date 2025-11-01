#pragma once
#include "../Core/ITaskSchedule.hpp"
#include "../Core/Error.hpp"
#include <thread>
#include <atomic>
#include <chrono>
#include <functional>

class TaskScheduleSimple : public ITaskSchedule
{
public:
    TaskScheduleSimple(std::function<void()> task)
        : task_(task), running_(false), interval_(0), oneShot_(false) {}

    ErrorCode start() override
    {
        if (running_)
            return ErrorCode::NotReady;
        running_ = true;
        worker_ = std::thread([this]()
                              {
            if (oneShot_) {
                std::this_thread::sleep_for(std::chrono::milliseconds(interval_));
                if (running_) task_();
                running_ = false;
            } else {
                while (running_) {
                    auto start = std::chrono::steady_clock::now();
                    task_();
                    std::this_thread::sleep_until(start + std::chrono::milliseconds(interval_));
                }
            } });
        return ErrorCode::OK;
    }

    ErrorCode stop() override
    {
        if (!running_)
            return ErrorCode::NotReady;
        running_ = false;
        if (worker_.joinable())
            worker_.join();
        return ErrorCode::OK;
    }

    ErrorCode setInterval(uint32_t ms) override
    {
        interval_ = ms;
        oneShot_ = false;
        return ErrorCode::OK;
    }

    ErrorCode setOneShot(uint32_t ms) override
    {
        interval_ = ms;
        oneShot_ = true;
        return ErrorCode::OK;
    }

    bool isRunning() const override
    {
        return running_;
    }

    ~TaskScheduleSimple()
    {
        stop();
    }

private:
    std::function<void()> task_;
    std::thread worker_;
    std::atomic<bool> running_;
    uint32_t interval_;
    bool oneShot_;
};

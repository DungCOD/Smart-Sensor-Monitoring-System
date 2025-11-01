#pragma once
#include "../Core/ITaskSchedule.hpp"
#include "../Core/Error.hpp"
#ifdef USE_FREERTOS
#include "FreeRTOS.h"
#include "timers.h"
#endif
#include <functional>

class TaskScheduleFreeRTOS : public ITaskSchedule
{
public:
    TaskScheduleFreeRTOS(std::function<void()> task)
#ifdef USE_FREERTOS
        : task_(task), timerHandle_(nullptr), running_(false), intervalMs_(1000), oneShot_(false){}
#else
        : task_(task), running_(false), intervalMs_(1000), oneShot_(false)
    {
    }
#endif

          ErrorCode setInterval(uint32_t ms) override
    {
        intervalMs_ = ms;
        oneShot_ = false;
        return ErrorCode::OK;
    }

    ErrorCode setOneShot(uint32_t ms) override
    {
        intervalMs_ = ms;
        oneShot_ = true;
        return ErrorCode::OK;
    }

    ErrorCode start() override
    {
#ifdef USE_FREERTOS
        if (timerHandle_ == nullptr)
        {
            timerHandle_ = xTimerCreate(
                "TaskSched",
                pdMS_TO_TICKS(intervalMs_),
                oneShot_ ? pdFALSE : pdTRUE,
                this,
                reinterpret_cast<TimerCallbackFunction_t>(&TaskScheduleFreeRTOS::timerCallbackAdapter));
            if (timerHandle_ == nullptr)
                return ErrorCode::HardwareError;
        }
        else
        {
            xTimerChangePeriod(timerHandle_, pdMS_TO_TICKS(intervalMs_), 0);
            xTimerStop(timerHandle_, 0);
        }
        if (timerHandle_ != nullptr)
        {
            xTimerStart(timerHandle_, 0);
            running_ = true;
            return ErrorCode::OK;
        }
        return ErrorCode::HardwareError;
#else
        running_ = true;
        return ErrorCode::OK;
#endif
    }

    ErrorCode stop() override
    {
#ifdef USE_FREERTOS
        if (timerHandle_ != nullptr)
        {
            xTimerStop(timerHandle_, 0);
            running_ = false;
            return ErrorCode::OK;
        }
        return ErrorCode::NotReady;
#else
        running_ = false;
        return ErrorCode::OK;
#endif
    }

    bool isRunning() const override
    {
        return running_;
    }

    ~TaskScheduleFreeRTOS()
    {
#ifdef USE_FREERTOS
        if (timerHandle_ != nullptr)
        {
            xTimerDelete(timerHandle_, 0);
        }
#endif
    }

private:
    std::function<void()> task_;
#ifdef USE_FREERTOS
    TimerHandle_t timerHandle_;
#endif
    bool running_;
    uint32_t intervalMs_;
    bool oneShot_;

#ifdef USE_FREERTOS
    static void timerCallbackAdapter(TimerHandle_t xTimer)
    {
        auto *self = static_cast<TaskScheduleFreeRTOS *>(pvTimerGetTimerID(xTimer));
        if (self)
            self->task_();
        if (self && self->oneShot_)
            self->running_ = false;
    }
#endif
};

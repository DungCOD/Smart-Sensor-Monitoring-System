#pragma once
#include "../Core/ITaskSchedule.hpp"
#include <memory>
#include <functional>

#ifdef USE_FREERTOS // If using FreeRTOS, include the FreeRTOS task scheduler
#include "RTOS/TaskScheduleFreeRTOS.hpp"
using TaskSchedulerImpl = TaskScheduleFreeRTOS;
#else // Otherwise, use a simple task scheduler implementation
#include "../Utils/TaskScheduleSimple.hpp"
using TaskSchedulerImpl = TaskScheduleSimple;
#endif

struct ScheduleFactory // Factory for creating task schedulers
{
    static std::unique_ptr<ITaskSchedule> create(std::function<void()> task, uint32_t interval = 1000) // Create a task scheduler with the given task and interval
    {
        auto sched = std::make_unique<TaskSchedulerImpl>(task);
        sched->setInterval(interval);
        return sched;
    }
};
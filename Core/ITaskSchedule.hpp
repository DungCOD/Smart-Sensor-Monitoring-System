#pragma once
#include <cstdint>
#include "Error.hpp"

// Interface for task scheduling
class ITaskSchedule
{
public:
    virtual ErrorCode start() = 0;                  // Start the scheduled task
    virtual ErrorCode stop() = 0;                   // Stop or pause the scheduled task
    virtual ErrorCode setInterval(uint32_t ms) = 0; // Set periodic interval in milliseconds
    virtual ErrorCode setOneShot(uint32_t ms) = 0;  // Run task once after delay
    virtual bool isRunning() const = 0;             // Check if the task is active
    virtual ~ITaskSchedule() {}
};

#pragma once
#include "Error.hpp"

// 12. RTOS task abstraction (pure virtual)
class IRtosTask
{
public:
    virtual ~IRtosTask() = default;
    // Return ErrorCode so task logic can indicate success or failure
    virtual ErrorCode run() = 0;
};

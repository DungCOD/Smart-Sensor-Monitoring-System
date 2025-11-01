#pragma once
#include <cstdint>
#include "Error.hpp"

// Interface for sensor drivers
class ISensor
{
public:
    virtual ~ISensor() = default;
    virtual bool init() = 0;                    // Initialize the sensor (optional, can be empty for mock sensors)
    virtual ErrorCode read(int32_t &value) = 0; // fixed-point Q8.8
};

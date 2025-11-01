#pragma once
#include <cstdint>
#include "Error.hpp"

// Interface for I2C communication
class II2c
{
public:
    virtual ~II2c() = default;

    // Write data to I2C device at specified address
    virtual ErrorCode write(uint8_t addr, const uint8_t *data, size_t len) = 0;

    // Read data from I2C device at specified address
    virtual ErrorCode read(uint8_t addr, uint8_t *data, size_t len) = 0;
};

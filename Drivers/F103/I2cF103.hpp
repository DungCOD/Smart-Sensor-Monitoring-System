#pragma once
#include "Core/II2c.hpp"
#include "Core/Error.hpp"

class I2cF103 : public II2c
{
public:
    I2cF103(volatile uint32_t *base) : base_(base) {}

    ErrorCode write(uint8_t addr, const uint8_t *data, size_t len) override
    {
        // HAL_I2C_Master_Transmit...
        // Return ErrorCode::OK if success, else HardwareError/Timeout...
        return ErrorCode::OK; // or your actual hardware handling here
    }

    ErrorCode read(uint8_t addr, uint8_t *data, size_t len) override
    {
        // HAL_I2C_Master_Receive...
        // Return ErrorCode::OK if success, else HardwareError/Timeout...
        return ErrorCode::OK; // or your actual hardware handling here
    }

private:
    volatile uint32_t *base_;
};

#pragma once
#include "../../Core/ISensor.hpp"
#include "../../Core/Error.hpp"
#include <cstdint>
#ifdef USE_HW_DRIVER
#include "stm32f4xx_hal.h"
#endif
#include <stdlib.h>

class TempSensorI2C : public ISensor // Temperature sensor driver using I2C interface
{
public:
#ifdef USE_HW_DRIVER // For real hardware, use I2C interface
    TempSensorI2C(I2C_HandleTypeDef *hi2c, uint8_t deviceAddr)
        : hi2c_(hi2c), addr_(deviceAddr) {}

    bool init() override
    {
        // Optionally: check I2C ready, ping sensor, etc.
        return true;
    }

    ErrorCode read(int32_t &value) override
    {
        if (hi2c_ == nullptr)
            return ErrorCode::InvalidParam;
        uint8_t buf[2] = {0};
        // Read 2 byte temperature from sensor (e.g., addr 0x00, MSB first)
        if (HAL_I2C_Mem_Read(hi2c_, addr_, 0x00, I2C_MEMADD_SIZE_8BIT, buf, 2, 100) == HAL_OK)
        {
            int16_t raw = (buf[0] << 8) | buf[1];
            value = raw; // centi-degree Celsius (25.50°C -> value = 2550)
            return ErrorCode::OK;
        }
        return ErrorCode::HardwareError;
    }

private:
    I2C_HandleTypeDef *hi2c_;
    uint8_t addr_;

#else // For mock or PC simulation, use a fake value
    TempSensorI2C() : fakeVal_(2500), ready_(true) {} // 25.00°C

    bool init() override
    {
        ready_ = true;
        return true;
    }

    ErrorCode read(int32_t &value) override
    {
        if (!ready_)
            return ErrorCode::NotReady;
        fakeVal_ += ((rand() % 11) - 5); // fluctuate around ±0.05°C
        value = fakeVal_;
        return ErrorCode::OK;
    }

    void setRaw(int32_t v) { fakeVal_ = v; }
    void setNotReady() { ready_ = false; }

private:
    int32_t fakeVal_;
    bool ready_;
#endif
};

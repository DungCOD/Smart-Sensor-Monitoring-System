#pragma once

#include "../Core/ISensor.hpp"
#include "../Core/IGpio.hpp"
#include "../Core/Error.hpp"
#include <cstdint>
#include <iostream>

class DistanceSensorGpio : public ISensor // Universal GPIO-based distance sensor
{
public:
#ifdef USE_HW_DRIVER
    // For real hardware, pass IGpio* (echo pin or input pin)
    DistanceSensorGpio(IGpio *input) : input_(input), ready_(true) {}

    bool init() override
    {
        // If hardware init needed, do it here
        ready_ = true;
        return true;
    }

    ErrorCode read(int32_t &value) override
    {

        if (!ready_)
            return ErrorCode::NotReady;
        bool detected = input_->read();
        value = detected ? 3000 : 800; // Q8.8, e.g. 11.7m or 3.1m (as int)
        return ErrorCode::OK;
    }

    // (Optional) method to set ready state, if you want to simulate error
    void setNotReady() { ready_ = false; }

private:
    IGpio *input_;
    bool ready_;

#else // PC
    DistanceSensorGpio() : next_value_(0), ready_(true) {}

    bool init() override
    {
        ready_ = true;
        return true;
    }

    // Simulate reading distance in Q8.8 format
    ErrorCode read(int32_t &value) override
    {
        if (!ready_)
            return ErrorCode::NotReady;
        value = next_value_;
        return ErrorCode::OK;
    }

    void setNextValue(int32_t value) { next_value_ = value; }
    void setNotReady() { ready_ = false; }

private:
    int32_t next_value_; // Q8.8 format (fixed-point)
    bool ready_;
#endif
};

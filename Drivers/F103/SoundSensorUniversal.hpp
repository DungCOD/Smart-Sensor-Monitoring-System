#pragma once
#include "../Core/ISoundSensor.hpp"
#include "../Core/Error.hpp"
#include <cstdint>
#include <iostream>

class SoundSensorUniversal : public ISoundSensor // Universal sound sensor driver
{
public:
#ifdef USE_HW_DRIVER
#include "../Drivers/STM32F4xx_HAL_Driver/Inc/stm32f4xx_hal.h"
    SoundSensorUniversal(GPIO_TypeDef *port, uint16_t pin)
        : port_(port), pin_(pin) {}

    bool init() override
    {
        // Initialize hardware (ADC, GPIO, etc.) if needed
        return true;
    }

    ErrorCode read(int32_t &value) override
    {
        // Example: read from ADC channel
        if (port_ == nullptr || pin_ == 0)
            return ErrorCode::InvalidParam;
        int adc_value = 0; // TODO: Replace with real ADC read
        value = adc_value;
        return ErrorCode::OK;
    }

    void makeSound(int) override
    {
        // Not applicable for real hardware; could log or ignore
    }

    bool isDetected() const override
    {
        int adc_value = 0;       // TODO: Replace with real ADC read
        return adc_value >= 512; // Or another suitable threshold
    }

private:
    GPIO_TypeDef *port_;
    uint16_t pin_;

#else // MOCK / PC
    SoundSensorUniversal() : sound_(0), ready_(true) {}

    bool init() override
    {
        ready_ = true;
        return true;
    }

    ErrorCode read(int32_t &value) override
    {
        if (!ready_)
            return ErrorCode::NotReady;
        value = sound_;
        return ErrorCode::OK;
    }

    void makeSound(int sound) override
    {
        sound_ = sound;
    }

    bool isDetected() const override
    {
        return (sound_ >= 512);
    }

    void setNotReady() { ready_ = false; }

private:
    int sound_;
    bool ready_;
#endif
};

#pragma once
#include "../../Core/GpioBaseCRTP.hpp"
#ifdef USE_HW_DRIVER
#include "../STM32F4xx_HAL_Driver/Inc/stm32f4xx_hal.h"
#endif
#include <iostream>
#include "../../Core/Error.hpp"

class GpioUniversalCRTP : public GpioBaseCRTP<GpioUniversalCRTP> // Universal GPIO driver using CRTP
{
public:
#ifdef USE_HW_DRIVER // For real hardware, use GPIO port and pin
    GpioUniversalCRTP(GPIO_TypeDef *port, uint16_t pin)
        : port_(port), pin_(pin) {}

    inline ErrorCode setHighImpl()
    {
        HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_SET);
        return ErrorCode::OK;
    }
    inline ErrorCode setLowImpl()
    {
        HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_RESET);
        return ErrorCode::OK;
    }
    inline ErrorCode toggleImpl()
    {
        HAL_GPIO_TogglePin(port_, pin_);
        return ErrorCode::OK;
    }
    inline ErrorCode readImpl(bool &state) const
    {
        state = (HAL_GPIO_ReadPin(port_, pin_) == GPIO_PIN_SET);
        return ErrorCode::OK;
    }

private:
    GPIO_TypeDef *port_;
    uint16_t pin_;
#else // For PC simulation or mock
    GpioUniversalCRTP() : state_(false) {}

    inline ErrorCode setHighImpl()
    {
        state_ = true;
        std::cout << "[GPIO] setHigh -> LED ON" << std::endl;
        return ErrorCode::OK;
    }

    inline ErrorCode setLowImpl()
    {
        state_ = false;
        std::cout << "[GPIO] setLow -> LED OFF" << std::endl;
        return ErrorCode::OK;
    }

    inline ErrorCode toggleImpl()
    {
        state_ = !state_;
        std::cout << "[GPIO] toggle -> LED " << (state_ ? "ON" : "OFF") << std::endl;
        return ErrorCode::OK;
    }

    inline ErrorCode readImpl(bool &s) const
    {
        std::cout << "[GPIO] read -> LED " << (state_ ? "ON" : "OFF") << std::endl;
        s = state_;
        return ErrorCode::OK;
    }

private:
    bool state_;
#endif
};

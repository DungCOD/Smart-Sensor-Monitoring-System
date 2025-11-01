#pragma once
#include <memory>

#include "../Drivers/F103/GpioUniversalCRTP.hpp"
#include "../Drivers/F103/SoundSensorUniversal.hpp"
#include "../Drivers/F103/TempSensorI2C.hpp"
#include "../Drivers/F103/DistanceSensorGpio.hpp"

struct DriverFactory // Factory for creating driver instances
{
        static std::unique_ptr<IGpio> createGpio() // Create GPIO driver
        {
#ifdef USE_HW_DRIVER // For real hardware, use GPIO port and pin
                return std::make_unique<GpioUniversalCRTP>(GPIOC, GPIO_PIN_13);
#else // For mock or PC simulation, use a default constructor
                return std::make_unique<GpioUniversalCRTP>();
#endif
        }

        static std::unique_ptr<ISoundSensor> createSoundSensor()
        {
#ifdef USE_HW_DRIVER
                return std::make_unique<SoundSensorUniversal>(GPIOD, GPIO_PIN_3);
#else
                return std::make_unique<SoundSensorUniversal>();
#endif
        }

        static std::unique_ptr<ISensor> createTempSensor()
        {
#ifdef USE_HW_DRIVER
                return std::make_unique<TempSensorI2C>(GPIOC, GPIO_PIN_12);
#else
                return std::make_unique<TempSensorI2C>();
#endif
        }

        static std::unique_ptr<ISensor> createDistanceSensor()
        {
#ifdef USE_HW_DRIVER
                // Example: GPIO-based or SPI-based
                return std::make_unique<DistanceSensorUniversal>(GPIOC, GPIO_PIN_11);
#else
                return std::make_unique<DistanceSensorGpio>();
#endif
        }
};

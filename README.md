# Smart Sensor Monitoring System (Embedded OOP / RTOS C++ Architecture)

This project simulates an embedded system for reading and monitoring sensors, utilizing modern techniques such as OOP, Dependency Injection, CRTP, Factory Pattern, Fixed-Point Math, Scheduler abstraction, and is capable of running on both **PC (Mock)** and **STM32 (RTOS + HAL)**.

## Main Features

- Read temperature sensors (I2C), distance sensors (GPIO/SPI), and sound sensors (digital).
- Check and trigger warning LEDs if thresholds are exceeded.
- Compute average values using Fixed-Point (Q8.8).
- Blink LED upon detecting clapping (sound detected).
- Modular design, easily testable using GoogleTest.
- Factory pattern selects drivers and schedulers depending on environment (Mock vs Hardware).
- Compatible with both FreeRTOS (Real Hardware) and PC-based simulation.

## Folder Structure

STM32_OOP_DEMO/
├── App/ # main.cpp, app-level tasks
├── Business/ # MonitoringSensor,... (business logic)
├── Core/ # ISensor, ISoundSensor, IGpio, IRtosTask, ITaskSchedule, GpioBaseCRTP... (Interfaces)
├── Drivers/ # All real/simulated drivers: TempSensorI2C,DistanceSensorGpio, GpioUniversalCRTP, ...
├── Factory/ # DriverFactory.hpp, ScheduleFactory.hpp
├── Rtos/ # TaskScheduleFreeRTOS.hpp
├── Utils/ # FixedPoint.hpp, RingBuffer.hpp, ... (math, utility functions)
├── Tests/ # test_fixedpoint.cpp, test_sensor_business.cpp, test_gpio.cpp, test_uart.cpp, test_factory.cpp, ...
├── external/ # googletest/ (external testing library)
└── CMakeLists.txt # Common build file for both PC & Hardware

## Unit Tests (Mock on PC)

Open terminal:

```sh
cmake -B build -DHW_DRIVER=OFF
cmake --build build
./build/Debug/main
./build/Debug/test_ringbuffer
./build/Debug/test_fixedpoint
./build/Debug/test_sensor_business
./build/Debug/test_gpio
./build/Debug/test_factory
```

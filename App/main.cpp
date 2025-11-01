#include "../Factory/DriverFactory.hpp"
#include "../Factory/ScheduleFactory.hpp"
#include "../Business/MonitoringSensor.hpp"
#include <memory>
#include <cstdint>
#include <iostream>
#include <thread>
#include "../Core/Error.hpp"

int main()
{
    // 1. Create all drivers (via factory, returns std::unique_ptr)
    auto tempSensor = DriverFactory::createTempSensor();
    auto distSensor = DriverFactory::createDistanceSensor();
    auto soundSensor = DriverFactory::createSoundSensor();
    auto led = DriverFactory::createGpio();

    // 2. Construct business logic (dependency injection)
    MonitoringSensor monitoring(*tempSensor, *distSensor, *soundSensor, *led);

    // 3. Create scheduler (via factory, injects MonitoringSensor logic)
    // Run the monitoring task every 1000ms (1 second)
    auto scheduler = ScheduleFactory::create([&monitoring]
                                             {
        ErrorCode ec = monitoring.run();
        if (ec != ErrorCode::OK)
        {
            std::cerr << "[ERROR] MonitoringSensor run() failed with code: " << static_cast<int>(ec) << std::endl;
        } }, 1000);

#ifndef USE_HW_DRIVER
    // 4. Simulate environment on PC/mock: feed in values and simulate time
    ErrorCode schedErr = scheduler->start();
    if (schedErr != ErrorCode::OK)
    {
        std::cerr << "[ERROR] Failed to start scheduler. ErrorCode = " << static_cast<int>(schedErr) << std::endl;
        return -1;
    }
    for (uint32_t tick = 1; tick <= 30; ++tick)
    {
        // Simulate sensor values
        int tempVal = (tick < 10) ? 20 : (tick < 20) ? 90
                                                     : 110; // Normal -> High -> Very High
        int distVal = (tick % 15 < 10) ? 15 : 5;            // Alternating safe/dangerous

        // Set raw Q8_8 values
        dynamic_cast<TempSensorI2C *>(tempSensor.get())->setRaw(Q8_8(tempVal).raw());
        dynamic_cast<DistanceSensorGpio *>(distSensor.get())->setNextValue(Q8_8(distVal).raw());

        // Simulate clap at ticks 8 and 24
        if (tick == 8 || tick == 24)
            soundSensor->makeSound(600); // above 512 = clap
        else
            soundSensor->makeSound(0);

        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
    scheduler->stop();
    std::cout << "Stimulation is finished!" << std::endl;
#else
    // 5. On real hardware: main thread should idle/sleep
    ErrorCode schedErr = scheduler->start();
    if (schedErr != ErrorCode::OK)
    {
        std::cerr << "[ERROR] Failed to start scheduler. ErrorCode = " << static_cast<int>(schedErr) << std::endl;
        return -1;
    }
    while (1)
    {
        // Optionally idle or sleep
    }
#endif

    return 0;
}

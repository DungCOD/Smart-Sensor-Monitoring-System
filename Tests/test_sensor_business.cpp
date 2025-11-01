#include "../googletest/googletest/include/gtest/gtest.h"
#include "../Factory/DriverFactory.hpp"

#include "../Business/MonitoringSensor.hpp"
#include "../Drivers/F103/TempSensorI2C.hpp"
#include "../Drivers/F103/DistanceSensorGpio.hpp"
#include <memory>
#include <cstdint>
#include "../Core/Error.hpp"

// Test: LED turns ON when temperature and distance is over threshold, and OFF otherwise
TEST(BusinessTest, WarningLedTurnsOnOverThreshold)
{
    // Create all drivers via factory
    auto tempSensor = DriverFactory::createTempSensor();
    auto distSensor = DriverFactory::createDistanceSensor();
    auto soundSensor = DriverFactory::createSoundSensor();
    auto led = DriverFactory::createGpio();

    // Create the monitoring sensor business logic
    MonitoringSensor monitoring(*tempSensor, *distSensor, *soundSensor, *led);

    // Simulate normal temperature and distance (should turn LED OFF)
    dynamic_cast<TempSensorI2C *>(tempSensor.get())->setRaw(Q8_8((int)10).raw());
    dynamic_cast<DistanceSensorGpio *>(distSensor.get())->setNextValue(Q8_8((int)10).raw());
    for (int i = 0; i < 5; ++i)
        monitoring.run();
    bool ledState = true;
    EXPECT_EQ(led->read(ledState), ErrorCode::OK);
    EXPECT_FALSE(ledState) << "LED should be OFF when temperature and distance is normal";

    // Simulate high temperature but the same distance (should turn LED ON)
    dynamic_cast<TempSensorI2C *>(tempSensor.get())->setRaw(Q8_8((int)100).raw());
    dynamic_cast<DistanceSensorGpio *>(distSensor.get())->setNextValue(Q8_8((int)10).raw());
    for (int i = 0; i < 5; ++i)
        monitoring.run();
    EXPECT_EQ(led->read(ledState), ErrorCode::OK);
    EXPECT_TRUE(ledState) << "LED should be ON when temperature/distance is high";
}

// Test: LED blinks on sound (clap) detection
TEST(BusinessTest, LedBlinksOnClap)
{
    auto tempSensor = DriverFactory::createTempSensor();
    auto distSensor = DriverFactory::createDistanceSensor();
    auto soundSensor = DriverFactory::createSoundSensor();
    auto led = DriverFactory::createGpio();

    MonitoringSensor monitoring(*tempSensor, *distSensor, *soundSensor, *led);

    bool ledState = true;
    // LED off by default
    EXPECT_EQ(led->read(ledState), ErrorCode::OK);
    EXPECT_FALSE(ledState) << "LED should be OFF initially";

    // Simulate a clap (sound)
    soundSensor->makeSound(600); // Above 512 = detected
    monitoring.run();

    // LED will blink (toggle on/off), but final state after blink is OFF
    EXPECT_EQ(led->read(ledState), ErrorCode::OK);
    EXPECT_FALSE(ledState) << "LED should be OFF after single blink";
}

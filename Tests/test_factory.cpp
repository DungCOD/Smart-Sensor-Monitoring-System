#include <iostream>

#include "../googletest/googletest/include/gtest/gtest.h"
#include "../Factory/DriverFactory.hpp"

// Test: Create all drivers via factory
TEST(DriverFactoryTest, CreateAllDrivers)
{
    auto gpio = DriverFactory::createGpio();
    auto sound = DriverFactory::createSoundSensor();
    auto distance = DriverFactory::createDistanceSensor();
    auto temp = DriverFactory::createTempSensor();

    EXPECT_NE(gpio, nullptr) << "Factory GPIO fail!";
    EXPECT_NE(sound, nullptr) << "Factory SoundSensor fail!";
    EXPECT_NE(distance, nullptr) << "Factory DistanceSensor fail!";
    EXPECT_NE(temp, nullptr) << "Factory TemperatureSensor fail!";
}

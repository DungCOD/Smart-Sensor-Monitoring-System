#include "../googletest/googletest/include/gtest/gtest.h"
#include "../Factory/DriverFactory.hpp"
#include "../Core/Error.hpp"

// Test: GPIO setHigh, setLow, toggle functionality
TEST(GpioTest, SetHighLowToggle)
{
    auto gpio = DriverFactory::createGpio();
    bool state = false;

    // Test setHigh
    EXPECT_EQ(gpio->setHigh(), ErrorCode::OK);
    EXPECT_EQ(gpio->read(state), ErrorCode::OK);
    EXPECT_TRUE(state) << "GPIO setHigh failed";

    // Test setLow
    EXPECT_EQ(gpio->setLow(), ErrorCode::OK);
    EXPECT_EQ(gpio->read(state), ErrorCode::OK);
    EXPECT_FALSE(state) << "GPIO setLow failed";

    // Test toggle 1
    EXPECT_EQ(gpio->toggle(), ErrorCode::OK);
    EXPECT_EQ(gpio->read(state), ErrorCode::OK);
    EXPECT_TRUE(state) << "GPIO toggle 1 failed";

    // Test toggle 2
    EXPECT_EQ(gpio->toggle(), ErrorCode::OK);
    EXPECT_EQ(gpio->read(state), ErrorCode::OK);
    EXPECT_FALSE(state) << "GPIO toggle 2 failed";
}

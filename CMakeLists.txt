cmake_minimum_required(VERSION 3.16)
project(STM32_OOP_DEMO C CXX ASM)
set(CMAKE_CXX_STANDARD 17)

option(HW_DRIVER "Use hardware driver" OFF)

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/App
    ${CMAKE_SOURCE_DIR}/Core
    ${CMAKE_SOURCE_DIR}/Business
    ${CMAKE_SOURCE_DIR}/Drivers
    ${CMAKE_SOURCE_DIR}/Drivers/F103
    ${CMAKE_SOURCE_DIR}/RTOS
    ${CMAKE_SOURCE_DIR}/Factory
    ${CMAKE_SOURCE_DIR}/Utils
)

# Add CubeMX and HAL sources for hardware build
if(HW_DRIVER)
    file(GLOB HAL_SOURCES
        "Drivers/STM32F1xx_HAL_Driver/Src/*.c"
        "Src/*.c"
    )
    add_definitions(-DUSE_HW_DRIVER)
endif()

# --- Main Application ---
set(APP_SOURCES
    App/main.cpp
    Business/MonitoringSensor.hpp
    Core/IGpio.hpp
    Core/II2c.hpp
    Core/ISensor.hpp
    Core/ISoundSensor.hpp
    Core/IRtosTask.hpp
    Core/Error.hpp
    Core/GpioBaseCRTP.hpp
    Drivers/F103/SoundSensorUniversal.hpp
    Drivers/F103/TempSensorI2C.hpp
    Drivers/F103/DistanceSensorGpio.hpp
    Drivers/F103/GpioUniversalCRTP.hpp
    Factory/DriverFactory.hpp
    Factory/ScheduleFactory.hpp
    RTOS/TaskScheduleFreeRTOS.hpp
    Utils/RingBuffer.hpp
    Utils/FixedPoint.hpp
    Utils/TaskScheduleSimple.hpp
    ${HAL_SOURCES}
)

add_executable(main ${APP_SOURCES})

# Linker script for HW build (only if HW_DRIVER)
if(HW_DRIVER)
    set_target_properties(main PROPERTIES LINK_FLAGS "-T${CMAKE_SOURCE_DIR}/STM32F103C8Tx_FLASH.ld")
endif()

# --- GoogleTest for unit tests ---
add_subdirectory(googletest)

enable_testing()

# Function to add and link a test target with GoogleTest
function(add_gtest name src)
    add_executable(${name} ${src})
    target_link_libraries(${name} gtest_main)
    add_test(NAME ${name} COMMAND ${name})
    # Always compile for PC/mock (no HW_DRIVER)
    target_compile_definitions(${name} PRIVATE HW_DRIVER=0)
endfunction()

# --- Add all tests here ---
add_gtest(test_gpio             Tests/test_gpio.cpp)
add_gtest(test_factory          Tests/test_factory.cpp)
add_gtest(test_ringbuffer       Tests/test_ringbuffer.cpp)
add_gtest(test_fixedpoint       Tests/test_fixedpoint.cpp)
add_gtest(test_sensor_business  Tests/test_sensor_business.cpp)


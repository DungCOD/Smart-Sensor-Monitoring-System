#pragma once

#include "../Core/IRtosTask.hpp"
#include "../Core/ISensor.hpp"
#include "../Core/ISoundSensor.hpp"
#include "../Core/IGpio.hpp"
#include "../Utils/RingBuffer.hpp"
#include "../Utils/FixedPoint.hpp"
#include "../Core/Error.hpp"

#include <cstdint>
#include <chrono>
#include <thread>
#include <iostream>

class MonitoringSensor : public IRtosTask
{
public:
    MonitoringSensor(
        ISensor &temp,
        ISensor &dist,
        ISoundSensor &sound,
        IGpio &warningLed)
        : temp_(temp), dist_(dist), sound_(sound), led_(warningLed),
          tempBuf_(), distBuf_(),
          tempThreshold_(Q8_8(35.0f)),
          distThreshold_(Q8_8(50.0f)),
          currentTemp_(0), currentDist_(0), tick_(0)
    {
    }

    ErrorCode run() override
    {
        tick_++;

        int32_t t_raw = 0, d_raw = 0;

        // 1. Read and log temperature & distance sensors (Q8_8)
        ErrorCode errT = temp_.read(t_raw);
        if (errT == ErrorCode::OK)
        {
            Q8_8 val = Q8_8::fromRaw(t_raw);
            tempBuf_.push(val);
            currentTemp_ = val;
        }
        ErrorCode errD = dist_.read(d_raw);
        if (errD == ErrorCode::OK)
        {
            Q8_8 val = Q8_8::fromRaw(d_raw);
            distBuf_.push(val);
            currentDist_ = val;
        }

        // 2. Calculate moving average with fixed-point math (Q8_8)
        Q8_8 avgT = movingAvg(tempBuf_);
        Q8_8 avgD = movingAvg(distBuf_);

        // 3. Warning LED if any sensor over threshold
        bool overTemp = (avgT.raw() > tempThreshold_.raw());
        bool overDist = (avgD.raw() > distThreshold_.raw());
        ErrorCode ledErr = ErrorCode::OK;
        if (overTemp || overDist)
        {
            ledErr = led_.setHigh();
        }
        else
        {
            ledErr = led_.setLow();
        }

        // 4. Blink LED once if a clap (sound) is detected
        if (sound_.isDetected())
        {
            blinkLedOnce();
        }

        // 5. Log values for debugging or testing
#ifndef USE_HW_DRIVER
        bool ledState = false;
        led_.read(ledState);
        std::cout << "[Tick " << tick_ << "] "
                  << "Temp: " << currentTemp_.toFloat()
                  << " | AvgTemp: " << avgT.toFloat()
                  << " | Distance: " << currentDist_.toFloat()
                  << " | LED: " << (ledState ? "ON" : "OFF")
                  << std::endl;
#endif
        if (errT != ErrorCode::OK)
            return errT;
        if (errD != ErrorCode::OK)
            return errD;
        if (ledErr != ErrorCode::OK)
            return ledErr;
        return ErrorCode::OK;
    }

private:
    // Dependencies
    ISensor &temp_;
    ISensor &dist_;
    ISoundSensor &sound_;
    IGpio &led_;

    // Buffers for moving average (Q8_8)
    RingBuffer<Q8_8, 16> tempBuf_;
    RingBuffer<Q8_8, 16> distBuf_;

    // Thresholds for temperature and distance (Q8_8)
    const Q8_8 tempThreshold_;
    const Q8_8 distThreshold_;

    // Current sensor values (Q8_8)
    Q8_8 currentTemp_{0};
    Q8_8 currentDist_{0};
    uint32_t tick_{0};

    // Calculate moving average (Q8_8)
    Q8_8 movingAvg(const RingBuffer<Q8_8, 16> &buf) const
    {
        int32_t sum = 0;
        for (size_t i = 0; i < buf.size(); ++i)
            sum += buf.get(i).raw();
        return (buf.size() > 0) ? Q8_8::fromRaw(sum / buf.size()) : Q8_8();
    }

    // Blink LED once (blocking for simulation; replace for RTOS/non-blocking)
    void blinkLedOnce()
    {
        led_.toggle();
#ifndef USE_HW_DRIVER
        std::this_thread::sleep_for(std::chrono::milliseconds(120));
#endif
        led_.toggle();
#ifndef USE_HW_DRIVER
        std::this_thread::sleep_for(std::chrono::milliseconds(120));
#endif
        led_.setLow();
    }
};

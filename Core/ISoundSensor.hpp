#pragma once
#include "../Core/ISensor.hpp"

// Interface for sound sensors
class ISoundSensor : public ISensor
{
public:
    virtual ~ISoundSensor() = default;
    virtual void makeSound(int sound) = 0; // Simulate sound input (e.g., clap)
    virtual bool isDetected() const = 0;   // Check if sound is detected (e.g., clap above threshold)
};
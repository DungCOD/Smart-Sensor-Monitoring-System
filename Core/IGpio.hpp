#pragma once
#include "Error.hpp"

// Interface for GPIO operations
class IGpio
{
public:
    virtual ~IGpio() = default;

    // Set GPIO pin high (ON)
    virtual ErrorCode setHigh() = 0;

    // Set GPIO pin low (OFF)
    virtual ErrorCode setLow() = 0;

    // Toggle GPIO pin state
    virtual ErrorCode toggle() = 0;

    // Read GPIO pin state (true = ON, false = OFF), returns ErrorCode
    virtual ErrorCode read(bool &state) const = 0;

    // Convenience method: Implicit conversion to bool (returns ON/OFF, ignore error)
    virtual operator bool() const
    {
        bool val = false;
        read(val);
        return val;
    }
};

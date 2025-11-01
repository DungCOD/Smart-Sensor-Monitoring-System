#pragma once
#include "IGpio.hpp"

// CRTP base class for GPIO, implements IGpio interface with ErrorCode
// Inline methods for performance

template <typename Derived>
class GpioBaseCRTP : public IGpio
{
public:
    inline ErrorCode setHigh() override { return static_cast<Derived *>(this)->setHighImpl(); }
    inline ErrorCode setLow() override { return static_cast<Derived *>(this)->setLowImpl(); }
    inline ErrorCode toggle() override { return static_cast<Derived *>(this)->toggleImpl(); }
    inline ErrorCode read(bool &state) const override { return static_cast<const Derived *>(this)->readImpl(state); }
};

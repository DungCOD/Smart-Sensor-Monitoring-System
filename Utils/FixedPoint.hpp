#pragma once
#include <cstdint>

// Q8.8 fixed-point math
class Q8_8
{
public:
    Q8_8() : value_(0) {}
    Q8_8(float f) : value_(static_cast<int16_t>(f * 256.0f)) {}
    float toFloat() const { return value_ / 256.0f; }

    Q8_8 operator+(const Q8_8 &other) const { return Q8_8::fromRaw(value_ + other.value_); }
    Q8_8 operator-(const Q8_8 &other) const { return Q8_8::fromRaw(value_ - other.value_); }
    Q8_8 operator*(const Q8_8 &other) const { return Q8_8::fromRaw((value_ * other.value_) >> 8); }
    Q8_8 operator/(const Q8_8 &other) const { return Q8_8::fromRaw((static_cast<int32_t>(value_) << 8) / other.value_); }
    Q8_8 operator/(int n) const { return Q8_8::fromRaw(value_ / n); }

    static Q8_8 fromRaw(int16_t raw)
    {
        Q8_8 fp;
        fp.value_ = raw;
        return fp;
    }
    int16_t raw() const { return value_; }

private:
    int16_t value_; // [8 bits integer].[8 bits fraction]
};

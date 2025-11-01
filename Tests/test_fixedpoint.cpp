#include "../googletest/googletest/include/gtest/gtest.h"
#include "../Utils/FixedPoint.hpp"
#include "../Utils/RingBuffer.hpp"

// Test Q8_8 fixed-point construction and math
TEST(FixedPointTest, BasicOperations)
{
    Q8_8 a(5.25f); // 5.25
    Q8_8 b(1.5f);  // 1.5

    EXPECT_NEAR(a.toFloat(), 5.25, 0.01);
    EXPECT_NEAR(b.toFloat(), 1.5, 0.01);

    auto c = a + b;
    EXPECT_NEAR(c.toFloat(), 6.75, 0.01);

    auto d = a - b;
    EXPECT_NEAR(d.toFloat(), 3.75, 0.01);

    auto e = a * b;
    EXPECT_NEAR(e.toFloat(), 7.875, 0.02); // 5.25*1.5 = 7.875
}

// Test Q8_8 moving average with RingBuffer
TEST(FixedPointTest, MovingAverage)
{
    RingBuffer<Q8_8, 8> buf;
    buf.push(Q8_8(10.0f));
    buf.push(Q8_8(20.0f));
    buf.push(Q8_8(30.0f));
    buf.push(Q8_8(40.0f));
    int32_t sum = 0;
    for (size_t i = 0; i < buf.size(); ++i)
    {
        sum += buf.get(i).raw();
    }
    Q8_8 avg = Q8_8::fromRaw(sum / buf.size());
    EXPECT_NEAR(avg.toFloat(), 25.0, 0.01); // (10+20+30+40)/4 = 25
}

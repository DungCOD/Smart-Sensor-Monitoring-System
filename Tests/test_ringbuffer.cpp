#include "../googletest/googletest/include/gtest/gtest.h"
#include "../Utils/RingBuffer.hpp"

TEST(RingBufferTest, PushAndPop) // Test basic push/pop functionality
{
    RingBuffer<int, 4> buf;

    // Initially empty
    EXPECT_TRUE(buf.empty());
    EXPECT_FALSE(buf.full());

    // Push items
    EXPECT_TRUE(buf.push(1));
    EXPECT_TRUE(buf.push(2));
    EXPECT_TRUE(buf.push(3));
    // Buffer should be full
    EXPECT_TRUE(buf.full());
    EXPECT_FALSE(buf.push(4));

    int val;
    // Pop all items in order
    EXPECT_TRUE(buf.pop(val));
    EXPECT_EQ(val, 1);
    EXPECT_TRUE(buf.pop(val));
    EXPECT_EQ(val, 2);
    EXPECT_TRUE(buf.pop(val));
    EXPECT_EQ(val, 3);

    // Empty
    EXPECT_TRUE(buf.empty());
    EXPECT_FALSE(buf.pop(val)); // cannot pop
}

TEST(RingBufferTest, WrapAround) // Test wrap-around behavior
{
    RingBuffer<char, 3> buf;

    EXPECT_TRUE(buf.push('A'));
    EXPECT_TRUE(buf.push('B'));
    char v;
    EXPECT_TRUE(buf.pop(v));
    EXPECT_EQ(v, 'A');
    EXPECT_TRUE(buf.push('C'));

    EXPECT_TRUE(buf.pop(v));
    EXPECT_EQ(v, 'B');
    EXPECT_TRUE(buf.pop(v));
    EXPECT_EQ(v, 'C');
    EXPECT_TRUE(buf.empty());
}

TEST(RingBufferTest, ClearAndSize) // Test clear functionality and size
{
    RingBuffer<int, 8> buf;
    EXPECT_TRUE(buf.empty());
    for (int i = 0; i < 5; i++)
    {
        EXPECT_TRUE(buf.push(i));
    }
    EXPECT_EQ(buf.size(), 5);

    buf.clear();
    EXPECT_TRUE(buf.empty());
    EXPECT_EQ(buf.size(), 0);
}
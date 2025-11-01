#pragma once
#include <cstddef>
// 17. Static allocators, ring buffers (no dynamic memory)
template <typename T, size_t N>
class RingBuffer
{
public:
    RingBuffer() : head_(0), tail_(0) {}

    T get(size_t i) const
    {
        if (i >= size())
            return T();
        return data_[(head_ + i) % N];
    }

    bool push(const T &item)
    {
        size_t next_tail = (tail_ + 1) % N;
        if (next_tail == head_)
            return false;
        data_[tail_] = item;
        tail_ = next_tail;
        return true;
    }

    bool pop(T &item)
    {
        if (head_ == tail_)
            return false;
        item = data_[head_];
        head_ = (head_ + 1) % N;
        return true;
    }

    bool empty() const { return head_ == tail_; }
    bool full() const { return (tail_ + 1) % N == head_; }
    void clear() { head_ = tail_ = 0; }
    size_t size() const { return (tail_ + N - head_) % N; }

private:
    T data_[N];
    size_t head_, tail_;
};

// Include
#pragma once
#include <vector>
#include <cstdint>
#include <stdexcept>

// Stack
template <typename vType>
class Stack
{
    private:
        uint64_t pointer = 0;
        uint64_t maxSize;

        std::vector<vType> list;

    public:
        Stack(const uint64_t &size = 1024)
        { list.resize(size); maxSize = size; }

        inline void push(const vType &value)
        { if (pointer + 1 >= maxSize) [[unlikely]] throw std::runtime_error("Stack Overflow!"); list[pointer++] = value; }

        inline vType pop() 
        { if (empty()) [[unlikely]] throw std::runtime_error("Stack Underflow!"); return list[--pointer]; }

        inline vType top() const
        { if (empty()) [[unlikely]] throw std::runtime_error("Stack Underflow!"); return list[pointer - 1]; }

        inline uint64_t size() const noexcept
        { return pointer; }

        inline bool empty() const noexcept
        { return !pointer; }
};
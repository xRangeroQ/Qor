// Include
#pragma once
#include <vector>

// MemoryBlock
template <typename vType>
struct MemoryBlock
{
    vType value = 0;
    bool isValid = false;

    MemoryBlock(const vType &value = 0, const bool &isValid = false) :
        value(value), isValid(isValid) {}
};

// Memory
template <typename vType>
class Memory
{
    private:
        std::vector<MemoryBlock<vType>> list;

    public:
        Memory(const uint64_t &size = 0x10000)
            { list.resize(size); }

        inline void write(const uint64_t &index, const vType &value)
            { check(index); list[index] = {value, true}; }

        template <typename vFType>
        inline void write(uint64_t index, const vFType array[], const uint64_t size)
            { check(index); for (int i = 0; i < size; i++) write(i + index, array[i]); }

        inline MemoryBlock<vType> read(const uint64_t &index) const
            { check(index); return list[index]; }

    private:
        inline void check(const uint64_t &index) const
            { if (index >= list.size()) throw std::runtime_error("Memory Outbund!"); }

};
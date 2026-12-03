// Include
#pragma once
#include <array>
#include <cstdint>

// Instruction
struct Instruction
{
    const uint16_t               opCode  ;
    const std::array<int64_t, 2> opValues;
    // [ Value | Source Register?, Target Register? ]

    Instruction(const uint16_t &opCode = -1, std::array<int64_t, 2> opValues = {0, 0}) :
        opCode(opCode), opValues(opValues) {}
        
};
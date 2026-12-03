// Include
#pragma once
#include <vector>
#include <iomanip>
#include <sstream>
#include <cstdint>
#include <iostream>

// Custom Headers
#include "../Data/stack.hpp"
#include "../Data/memory.hpp"
#include "../Instruction/opcode.hpp"
#include "../Instruction/instruction.hpp"

// Register Options
enum Registers
{
    R0, R1, R2, R3, R4,
    R5, R6, R7, R8, R9,

    MAX_REGISTER
};

// Flag Options
enum Flags
{
    ZF,   // Zero Flag    [0, 1]
    CMF,  // Compare Flag [-1, 0, 1]

    MAX_FLAG
};

// Interpreter
class Interpreter
{
    private:
        std::vector<Instruction> byteCode;
        uint64_t                 ip = 0;
        
        int64_t         registers[MAX_REGISTER]{}; // [R0, R1, R2, R3...]
        int8_t          flags[MAX_FLAG] = {0, 0};  // [ZF, CMF...]

        Stack<int64_t>  stack;
        Memory<int64_t> memory;
        
    public:
        Interpreter(std::vector<Instruction> &byteCode) :
            byteCode(byteCode) {}

        inline std::vector<Instruction> &getByteCode()  { return byteCode;  }
        inline Stack<int64_t>           &getStack()     { return stack;     }
        inline Memory<int64_t>          &getMemory()    { return memory;    }
        inline const int64_t      *const getRegisters() { return registers; }
        inline const int8_t       *const getFlags()     { return flags;     }
        
        void                             runByteCode();
};
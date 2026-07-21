// Include
#pragma once
#include <cmath>
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <unordered_map>

// Custom Headers
#include "../Instruction/opcode.hpp"
#include "../Parser/parser.hpp"
#include "../Stack/stack.hpp"
#include "../Debug/debug.hpp"
#include "../qor.h"

// Interpreter
class Interpreter
{
    private:
        std::vector<Instruction> byteCode;

        Debug debug;
        Parser parser;
        std::unordered_map<std::string, uint64_t> labelAddress;

        const short memorySize = 32;
        std::vector<ldouble_t> memory = {std::vector<ldouble_t>(memorySize)};
        std::vector<bool> isMemoryValid = {std::vector<bool>(memorySize, false)};

        stack<ldouble_t> stack;
        size_t instructionPointer = 0;

    public:
        Interpreter(const char FileName[], bool isDebugEnabled = false);

        void ShowRawByteCode();
        void ShowByteCode();
        void Execute();
};
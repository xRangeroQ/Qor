// Include
#pragma once
#include <cmath>
#include <stack>
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <unordered_map>

#include "../Instruction/opcode.hpp"
#include "../Parser/parser.hpp"

// Interpreter
class Interpreter
{
    private:
        std::vector<Instruction> byteCode;

        Parser parser;
        std::unordered_map<std::string, uint64_t> labelAddress;

        const short memorySize = 32;
        std::vector<long double> memory = {std::vector<long double>(memorySize)};
        std::vector<bool> isMemoryValid = {std::vector<bool>(memorySize, false)};

        std::stack<long double> stack;
        size_t instructionPointer = 0;

    public:
        Interpreter(const char FileName[]);

        void ShowRawByteCode();
        void ShowByteCode();
        void Execute();
};
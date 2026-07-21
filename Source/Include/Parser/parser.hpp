// Include
#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <cstring>
#include <iostream>
#include <algorithm>
#include <unordered_map>

// Custom Headers
#include "../qor.h"
#include "../Instruction/opcode.hpp"

// Parser
class Parser
{
    private:
        std::vector<Instruction> *byteCodePtr;
        std::vector<char*> parsedFiles;
        std::unordered_map<std::string, uint64_t> *labelAddressPtr;

        size_t lineCounter = 0;

    public:
        ~Parser();

        void Initialize(std::vector<Instruction> *ByteCode, std::unordered_map<std::string, uint64_t> *LabelAddress);

        std::string_view CleanLine(const std::string_view &Line, const std::string_view &Filter);

        ldouble_t ParseDouble(const std::string_view &Content);
        int* ParseAddress(const ldouble_t &Address);

        void ParseFile(const char FileName[]);
};
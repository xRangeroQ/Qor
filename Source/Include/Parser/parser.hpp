// Include
#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include "../Instruction/opcode.hpp"

// Parser
class Parser
{
    private:
        std::fstream mainFile;

        std::vector<Instruction> *byteCodePtr;
        std::unordered_map<std::string, uint64_t> *labelAddressPtr;

        size_t lineCounter = 0;

    public:
        ~Parser();

        void Initialize(const char FileName[], std::vector<Instruction> *ByteCode, std::unordered_map<std::string, uint64_t> *LabelAddress);

        std::string_view CleanLine(const std::string_view &Line, const std::string_view &Filter);

        double ParseDouble(const std::string_view &Content);
        void ParseFile();
};
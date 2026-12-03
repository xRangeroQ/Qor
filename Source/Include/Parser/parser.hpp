// Include
#pragma once
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <string_view>
#include <unordered_map>
#include <magic_enum/magic_enum.hpp>

// Custom Headers
#include "../Instruction/opcode.hpp"
#include "../Instruction/instruction.hpp"

// Parser
class Parser
{
    private:
        std::fstream                              file;
        std::vector<Instruction>                  byteCode;
        std::unordered_map<std::string, uint64_t> labelMap;
        uint64_t                                  lineCounter;

    public:
        Parser(const char fileName[])
        { file.open(fileName, std::ios::in); if (file.is_open()) { observe(); build(); } }

        void                             observe();
        void                             build();

        inline std::vector<Instruction>                  &getByteCode() { return byteCode; }
        inline std::unordered_map<std::string, uint64_t> &getLabelMap() { return labelMap; }

        static std::string              trim(std::string &text);
        static std::vector<std::string> split(std::string &text, const char delimiter = ' ');
        inline int64_t                  convert(const std::string &text);

        inline int64_t                  getLabel(const std::string &text)
            { 
                const auto it = labelMap.find(text);
                if (it == labelMap.end())
                    throw std::runtime_error(text);

                return it->second;
            }

        inline static bool              isLabel(const std::string &text)
            { return (text.back() == ':') ? true : false; }
        
        inline static bool              isChar (const std::string &text)
            { return (text[0] == '\'' && text[2] == '\'') ? true : false; }

        inline static bool              isReg  (const std::string &text)
            { return (std::toupper(text[0]) == 'R') ? true : false; }

        inline static bool              isHex  (const std::string &text)
            { return (text.size() >= 2 && text[0] == '0' && (text[1] == 'x' || text[1] == 'X')) ? true : false; }
};
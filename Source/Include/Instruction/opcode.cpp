// Include
#include "opcode.hpp"

// Converter Methods
OpCode StringToOpcode(const std::string_view &Content)
{
    #define X(content) if (Content == #content) return OpCode::content;
        OP_CODES
    #undef X

    return OpCode::UNKNOWN;
}

std::string OpcodeToString(const OpCode &Content)
{
    switch (Content)
    {
        #define X(content) case OpCode::content: return #content;
            OP_CODES
        #undef X
        default: return "UNKNOWN";
    }
}
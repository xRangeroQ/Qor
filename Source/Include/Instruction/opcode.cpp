// Include
#include "opcode.hpp"
using namespace std;

// Converter Methods
OpCode StringToOpcode(const std::string_view &Content)
{
    if (Content.size() >= 64) return OpCode::UNKNOWN;
    char castedContent[64] = {0};

    for (int index = 0; index < Content.size(); index++)
        castedContent[index] = static_cast<char>(toupper(Content[index]));

    #define X(content) if (strcmp(castedContent, #content) == 0) return OpCode::content;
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

bool IsAddressNeeded(const OpCode &Content)
{
    switch (Content)
    {
        case JUMP: return true;
        case JE:   return true;
        case JNE:  return true;
        case CALL: return true;
        default: return false;
    }
}
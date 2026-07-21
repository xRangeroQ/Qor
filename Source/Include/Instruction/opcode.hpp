// Include
#pragma once
#include <string>
#include <cstring>

// Op Code List
#define OP_CODES \
    X(UNKNOWN) \
    X(HALT) \
    \
    X(PUSH) \
    X(POP) \
    \
    X(SUM) \
    X(SUB) \
    X(MUL) \
    X(DIV) \
    X(MOD) \
    \
    X(DUP) \
    X(SWAP) \
    \
    X(NOT) \
    X(OR) \
    X(AND) \
    \
    X(CMP) \
    X(JUMP) \
    X(JE) \
    X(JNE) \
    \
    X(CALL) \
    X(RETURN) \
    \
    X(INCLUDE) \
    \
    X(STORE) \
    X(LOAD) \
    \
    X(READ) \
    X(PRINT) \

// Enum Operation Code
enum OpCode
{
    #define X(opcode) opcode,
        OP_CODES
    #undef X
};

// Enum Flags List
enum Flags
{
    EMPTY = 0,
    IS_STRING = 1 << 0,
    IS_ADDRESS = 1 << 1,
    IS_RESOLVED = 1 << 3
};

// Struct Instruction
struct Instruction
{
    OpCode opcode = UNKNOWN;
    long double operand = 0;
    int flags = EMPTY;

    inline void Clear()
    { opcode = UNKNOWN; operand = 0; flags = EMPTY; }
};

// Converter Methods
OpCode StringToOpcode(const std::string_view &Content);
std::string OpcodeToString(const OpCode &Content);
bool IsAddressNeeded(const OpCode &Content);
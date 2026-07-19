// Include
#pragma once
#include <string>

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

// Struct Instruction
struct Instruction
{
    OpCode opcode = UNKNOWN;
    long double operand = 0;
};

// Converter Methods
OpCode StringToOpcode(const std::string_view &Content);
std::string OpcodeToString(const OpCode &Content);
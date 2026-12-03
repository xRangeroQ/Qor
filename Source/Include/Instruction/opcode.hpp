// Include
#pragma once

// Operation Code
enum OpCode : uint16_t
{
    NOP,    // No Operation              -> []
    HALT,   // End Program               -> []

    MOV_C,  // Move Constant             -> [Target Register,           Value]
    MOV_R,  // Move Register to Register -> [Target Register, Source Register]

    PUSH_C, // Push Constant      -> [Value]
    PUSH_R, // Push Register      -> [Source Register]
    POP,    // Pop                -> [Target Register]

    PUSH_A, // Push All Registers -> []
    POP_A,  // Pop All Registers  -> []

    PUSH_F, // Push Flags         -> []
    POP_F,  // Pop Flags          -> []

    ADD, // Arithmetic Addition -> Source Register                  << [Source Register, Target Register]
    SUB, // Arithmetic Subtract -> Source Register                  << [Source Register, Target Register]
    MUL, // Arithmetic Multiple -> Source Register                  << [Source Register, Target Register]
    DIV, // Arithmetic Divide   -> Source Register, Target Register << [Source Register, Target Register]

    SWP, // Swap      -> []
    DUP, // Duplicate -> []

    INC, // Increment           -> [Target Register]
    DEC, // Decrement           -> [Target Register]

    NOT,  // Bitwise Not  -> Source Register << [Source Register, Target Register]
    OR,   // Bitwise Or   -> Source Register << [Source Register, Target Register]
    XOR,  // Bitwise Xor  -> Source Register << [Source Register, Target Register]
    AND,  // Bitwise And  -> Source Register << [Source Register, Target Register]
    TEST, // Bitwise Test -> [Source Register, Target Register]
    
    JMP, // Jump             -> [Target Instruction]
    JZ,  // Jump If Zero     -> [Target Instruction]
    JNZ, // Jump If Not Zero -> [Target Instruction]
    
    CMP, // Compare           -> [Target Register 1, Target Register 2]
    JE,  // Jump If Equal     -> [Target Instruction]
    JNE, // Jump If Not Equal -> [Target Instruction]

    JA,   // Jump If Above/Greater              -> [Target Instruction]
    JNA,  // Jump If Not Above/Greater          -> [Target Instruction]
    JAE,  // Jump If Above/Greater Or Equal     -> [Target Instruction]
    JNAE, // Jump If Not Above/Greater Or Equal -> [Target Instruction]

    JB,   // Jump If Below                    -> [Target Instruction]
    JNB,  // Jump If Not Below/Lower          -> [Target Instruction]
    JBE,  // Jump If Below/Lower Or Equal     -> [Target Instruction]
    JNBE, // Jump If Not Below/Lower Or Equal -> [Target Instruction]

    CALL, // Call   -> [Target Instruction]
    RET,  // Return -> []

    STORE, // Store Register In Memory  -> [Source Register, Target Address Register]
    LOAD,  // Load Register From Memory -> [Target Register, Target Address Register]

    PRINT, // Print -> *Output << R0
};
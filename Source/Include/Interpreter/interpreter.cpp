// Include
#include "interpreter.hpp"
using namespace std;

// Run Byte Code
void Interpreter::runByteCode()
{
    bool runState = true;
    while (runState && ip < byteCode.size())
    {
        Instruction instruction = byteCode[ip++];
        
        switch (instruction.opCode)
        {
            case HALT: {
                runState = false;
                break;
            }

            case MOV_C: { 
                registers[instruction.opValues[0]] = instruction.opValues[1];
                break;
            }

            case MOV_R: {
                registers[instruction.opValues[0]] = registers[instruction.opValues[1]];
                break;
            }

            case PUSH_C: {
                stack.push(instruction.opValues[0]);
                break;
            }

            case PUSH_R: {
                stack.push(registers[instruction.opValues[0]]);
                break;
            }

            case POP: {
                registers[instruction.opValues[0]] = stack.pop();
                break;
            }
            
            case PUSH_A: {
                for (int i = 0; i < MAX_REGISTER; i++)
                    stack.push(registers[i]);
                break;
            }

            case POP_A: {
                for (int i = MAX_REGISTER - 1; i >= 0; i--)
                    registers[i] = stack.pop();
                break;
            }

            case PUSH_F: {
                for (int i = 0; i < MAX_FLAG; i++)
                    stack.push(flags[i]);
                break;
            }

            case POP_F: {
                for (int i = MAX_FLAG - 1; i >= 0; i--)
                    flags[i] = stack.pop();
                break;
            }

            case ADD: {
                registers[instruction.opValues[0]] += registers[instruction.opValues[1]];
                break;
            }

            case SUB: {
                registers[instruction.opValues[0]] -= registers[instruction.opValues[1]];
                break;
            }

            case MUL: {
                registers[instruction.opValues[0]] *= registers[instruction.opValues[1]];
                break;
            }

            case DIV: {
                const int64_t valueX = registers[instruction.opValues[0]];
                const int64_t valueY = registers[instruction.opValues[1]];

                if (valueY == 0) [[unlikely]] throw runtime_error("Zero Division Error!");
                registers[instruction.opValues[0]] = static_cast<int64_t>(valueX / valueY);
                registers[instruction.opValues[1]] = valueX % valueY;
                break;
            }

            case SWP: {
                const int64_t valueX = stack.pop();
                const int64_t valueY = stack.pop();

                stack.push(valueX);
                stack.push(valueY);
                break;
            }

            case DUP: {
                stack.push(stack.top());
                break;
            }

            case INC: {
                registers[instruction.opValues[0]]++;
                break;
            }
            
            case DEC: {
                registers[instruction.opValues[0]]--;
                break;
            }

            case NOT: {
                registers[instruction.opValues[0]] = ~registers[instruction.opValues[0]];
                break;
            }

            case OR: {
                registers[instruction.opValues[0]] = registers[instruction.opValues[0]] | registers[instruction.opValues[1]];
                break;
            }

            case XOR: {
                registers[instruction.opValues[0]] = registers[instruction.opValues[0]] ^ registers[instruction.opValues[1]];
                break;
            }

            case AND: {
                registers[instruction.opValues[0]] = registers[instruction.opValues[0]] & registers[instruction.opValues[1]];
                break;
            }

            case TEST: {
                const int64_t temp = registers[instruction.opValues[0]] & registers[instruction.opValues[1]];
                flags[ZF] = (temp == 0) ? 1 : 0;
                break;
            }

            case JMP: {
                ip = instruction.opValues[0];
                break;
            }

            case JZ: {
                if (flags[ZF])
                    ip = instruction.opValues[0];
                
                flags[ZF] = false;
                break;
            }

            case JNZ: {
                if (!flags[ZF])
                    ip = instruction.opValues[0];
                break;
            }

            case JE: {
                if (flags[CMF] == 0)
                    ip = instruction.opValues[0];

                flags[ZF] = false;
                break;
            }

            case JNE: {
                if (flags[CMF] != 0)
                    ip = instruction.opValues[0];
                break;
            }

            case JNBE:
            case JA: {
                if (flags[CMF] == 1)
                    ip = instruction.opValues[0];
                break;
            }

            case JNA: {
                if (flags[CMF] != 1)
                    ip = instruction.opValues[0];
                break;
            }

            case JAE: {
                if (flags[CMF] == 1 || flags[CMF] == 0)
                    ip = instruction.opValues[0];
                break;
            }

            case JNAE:
            case JB: {
                if (flags[CMF] == -1)
                    ip = instruction.opValues[0];
                break;
            }

            case JNB: {
                if (flags[CMF] != -1)
                    ip = instruction.opValues[0];
                break;
            }

            case JBE: {
                if (flags[CMF] == -1 || flags[CMF] == 0)
                    ip = instruction.opValues[0];
                break;
            }

            case CMP: {
                const int64_t valueX = registers[instruction.opValues[0]];
                const int64_t valueY = registers[instruction.opValues[1]];

                if      (valueX > valueY ) { flags[CMF] = 1;  flags[ZF] = false; }
                else if (valueX == valueY) { flags[CMF] = 0;  flags[ZF] = true;  }
                else if (valueX < valueY ) { flags[CMF] = -1; flags[ZF] = false; }

                break;
            }

            case CALL: {
                stack.push(ip);
                ip = instruction.opValues[0];
                break;
            }

            case RET: {
                ip = stack.pop();
                break;
            }

            case STORE: {
                const int64_t value   = registers[instruction.opValues[0]];
                const int64_t address = registers[instruction.opValues[1]];
                
                memory.write(address, value);
                break;
            }
            
            case LOAD: {
                const int64_t target  = instruction.opValues[0];
                const int64_t address = registers[instruction.opValues[1]];

                MemoryBlock data = memory.read(address);
                if (data.isValid) registers[target] = data.value;
                else              flags[ZF]         = true;

                break;
            }

            case PRINT: {
                cout << static_cast<char>(registers[R0]) << flush;
                break;
            }

        }

    }
}
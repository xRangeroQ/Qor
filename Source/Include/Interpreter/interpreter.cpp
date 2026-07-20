// Include
#include "interpreter.hpp"
using namespace std;

// Class Startup and Terminate
Interpreter::Interpreter(const char FileName[])
{ parser.Initialize(FileName, &byteCode, &labelAddress); parser.ParseFile(); }

// Show Raw Byte Code
void Interpreter::ShowRawByteCode()
{
    cout << "--- [ RAW BYTE CODE ] ---" << '\n' << '[';
    for (size_t index = 0; index < byteCode.size(); index++)
    {
        const Instruction &i = byteCode[index];

        cout <<  i.opcode << ", " << i.operand;
        if ((index + 1) != byteCode.size()) cout << ", ";
    }
    cout << ']' << endl << endl;;
}

// Show Byte Code
void Interpreter::ShowByteCode()
{
    size_t index = 0;
    cout << "--- [ BYTE CODE ] ---" << '\n';

    for (const Instruction &i : byteCode)
    {
        cout << '[' << index << "] " << OpcodeToString(i.opcode) << "(" << i.opcode << ") | " << i.operand << '\n';
        index++;
    }
    cout << endl;
}

// Execute
void Interpreter::Execute()
{
    bool isNeedSeperate = false;
    while (instructionPointer < byteCode.size())
    {
        Instruction &instruction = byteCode[instructionPointer];
        
        // [ DEBUG INFORMATION ] //
        if (instructionPointer == 0) cout << "---------------------------- [ RUNTIME PHASE ] ----------------------------" << '\n';
        if (isNeedSeperate) { cout << "---------------------------------------------------------------------------" << endl; isNeedSeperate = false; }
        cout << "Current Instruction >> " << OpcodeToString(instruction.opcode) << " | ";
        if (instruction.flags & IS_ADDRESS) { uint64_t addr; memcpy(&addr, &instruction.operand, sizeof(addr)); cout << hex << (int*)addr << '\n'; }
        else cout << instruction.operand << '\n';
        cout << "Instruction Pointer >> " << instructionPointer << '\n';
        cout << "Stack Size >> " << stack.size() << '\n';
        cout << "---------------------------------------------------------------------------" << endl;

        switch (instruction.opcode)
        {
            case UNKNOWN: throw logic_error("Unknown instruction!");
            case HALT: instructionPointer = byteCode.size(); break;

            case PUSH:  stack.push(instruction.operand); break;
            case POP:
            { if (stack.empty()) throw runtime_error("Stack underflow!"); stack.pop(); break; }

            case SUM:
            { 
                if (stack.size() < 2) throw runtime_error("Stack underflow");

                double firstNumber = stack.top(); stack.pop();
                double secondNumber = stack.top(); stack.pop();

                stack.push(firstNumber + secondNumber);
                break;
            }

            case SUB:
            { 
                if (stack.size() < 2) throw runtime_error("Stack underflow");

                double firstNumber = stack.top(); stack.pop();
                double secondNumber = stack.top(); stack.pop();

                stack.push(firstNumber - secondNumber);
                break;
            }

            case MUL:
            { 
                if (stack.size() < 2) throw runtime_error("Stack underflow");

                double firstNumber = stack.top(); stack.pop();
                double secondNumber = stack.top(); stack.pop();

                stack.push(firstNumber * secondNumber);
                break;
            }

            case DIV:
            { 
                if (stack.size() < 2) throw runtime_error("Stack underflow");

                double firstNumber = stack.top(); stack.pop();
                double secondNumber = stack.top(); stack.pop();

                stack.push(firstNumber / secondNumber);
                break;
            }
            
            case MOD:
            { 
                if (stack.size() < 2) throw runtime_error("Stack underflow");

                double firstNumber = stack.top(); stack.pop();
                double secondNumber = stack.top(); stack.pop();

                stack.push(fmodl(firstNumber, secondNumber));
                break;
            }

            case DUP:
            { if (!stack.empty()) throw runtime_error("Stack underflow"); stack.push(stack.top()); break; }

            case SWAP:
            {
                if (stack.size() < 2) throw runtime_error("Stack underflow");

                double firstNumber = stack.top(); stack.pop();
                double secondNumber = stack.top(); stack.pop();

                stack.push(firstNumber);
                stack.push(secondNumber);
                break;
            }
            
            case NOT:
            {
                if (stack.empty()) throw runtime_error("Stack underflow");
                
                double firstNumber = stack.top(); stack.pop();
                stack.push(!firstNumber);

                break;
            }
            
            case OR:
            {
                if (stack.size() < 2) throw runtime_error("Stack underflow");
        
                double firstNumber = stack.top(); stack.pop();
                double secondNumber = stack.top(); stack.pop();
        
                stack.push(firstNumber || secondNumber);
                break;
            }

            case AND:
            {
                if (stack.size() < 2) throw runtime_error("Stack underflow");
        
                double firstNumber = stack.top(); stack.pop();
                double secondNumber = stack.top(); stack.pop();
        
                stack.push(firstNumber && secondNumber);
                break;
            }

            case JUMP:
            {
                if (!(instruction.flags & IS_RESOLVED))
                {
                    uint64_t addr;
                    memcpy(&addr, &instruction.operand, sizeof(addr));

                    int* target = reinterpret_cast<int*>(addr);
                    instruction.operand = *target;

                    instruction.flags |= IS_RESOLVED;
                }

                instructionPointer = instruction.operand;
                continue;
            }

            case JE:
            case JNE:
            case CALL:
            case RETURN:
            case INCLUDE:
                break;

            case STORE:
            {
                if (stack.size() < 2) throw runtime_error("Stack underflow");

                double address = stack.top(); stack.pop();
                double value = stack.top(); stack.pop();

                if (address >= memory.size())
                {
                    memory.resize(address * 2);
                    isMemoryValid.resize(address * 2, false);
                }

                memory[address] = value;
                isMemoryValid[address] = true;

                break;
            }

            case LOAD:
            {
                if (stack.empty()) throw runtime_error("Stack underflow");

                double address = stack.top(); stack.pop();
                if (isMemoryValid[address]) stack.push(memory[address]);

                break;
            }

            case READ:
            {
                string input;
                cin >> input;

                stack.push(parser.ParseDouble(input));
                break;
            }

            case PRINT:
            { if (stack.empty()) throw runtime_error("Stack underflow!"); cout << "Qor Output >> " << stack.top() << endl; stack.pop(); isNeedSeperate = true; break; }
        }
        
        instructionPointer++;
        _sleep(1000);
    }
}
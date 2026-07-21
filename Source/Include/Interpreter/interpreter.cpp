// Include
#include "interpreter.hpp"
using namespace std;

// Class Startup and Terminate
Interpreter::Interpreter(const char FileName[], bool isDebugEnabled)
{ debug.Initialize(std::cout.rdbuf(), "Qor", isDebugEnabled); parser.Initialize(&byteCode, &labelAddress); parser.ParseFile(FileName); }

// Show Raw Byte Code
void Interpreter::ShowRawByteCode()
{
    cout << "--- [ RAW BYTE CODE ] ---" << '\n' << '[';
    for (size_t index = 0; index < byteCode.size(); index++)
    {
        const Instruction &i = byteCode[index];

        cout <<  i.opcode << ", ";
        if ((i.flags & IS_ADDRESS) && !(i.flags & IS_RESOLVED)) cout << hex << *parser.ParseAddress(i.operand);
        else cout << dec << i.operand;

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
        cout << '[' << index << "] " << OpcodeToString(i.opcode) << "(" << i.opcode << ") | ";
        if ((i.flags & IS_ADDRESS) && !(i.flags & IS_RESOLVED)) cout << hex << *parser.ParseAddress(i.operand) << '\n';
        else cout << dec << i.operand << '\n';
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
        if ((instruction.flags & IS_ADDRESS) && !(instruction.flags & IS_RESOLVED)) cout << hex << *parser.ParseAddress(instruction.operand) << '\n';
        else cout << dec << instruction.operand << '\n';
        cout << "Instruction Pointer >> " << instructionPointer << '\n';
        cout << "Stack Size >> " << stack.size() << '\n';
        cout << "---------------------------------------------------------------------------" << endl;

        switch (instruction.opcode)
        {
            case UNKNOWN: throw logic_error("Unknown instruction!");
            case HALT: instructionPointer = byteCode.size(); break;

            case PUSH:  stack.push(instruction.operand); break;
            case POP:
            { stack.pop(); break; }

            case SUM:
            { 
                ldouble_t firstNumber = stack.ctop();
                ldouble_t secondNumber = stack.ctop();

                stack.push(firstNumber + secondNumber);
                break;
            }

            case SUB:
            { 
                ldouble_t firstNumber = stack.ctop();
                ldouble_t secondNumber = stack.ctop();

                stack.push(firstNumber - secondNumber);
                break;
            }

            case MUL:
            { 
                ldouble_t firstNumber = stack.ctop();
                ldouble_t secondNumber = stack.ctop();

                stack.push(firstNumber * secondNumber);
                break;
            }

            case DIV:
            { 
                ldouble_t firstNumber = stack.ctop();
                ldouble_t secondNumber = stack.ctop();

                stack.push(firstNumber / secondNumber);
                break;
            }
            
            case MOD:
            { 
                ldouble_t firstNumber = stack.ctop();
                ldouble_t secondNumber = stack.ctop();

                stack.push(fmodl(firstNumber, secondNumber));
                break;
            }

            case DUP:
            { stack.push(stack.top()); break; }

            case SWAP:
            {
                ldouble_t firstNumber = stack.ctop();
                ldouble_t secondNumber = stack.ctop();

                stack.push(firstNumber);
                stack.push(secondNumber);
                break;
            }
            
            case NOT:
            {
                ldouble_t firstNumber = stack.ctop();
                stack.push(!firstNumber);

                break;
            }
            
            case OR:
            {
                ldouble_t firstNumber = stack.ctop();
                ldouble_t secondNumber = stack.ctop();
        
                stack.push(firstNumber || secondNumber);
                break;
            }

            case AND:
            {
                ldouble_t firstNumber = stack.ctop();
                ldouble_t secondNumber = stack.ctop();
                
                stack.push(firstNumber && secondNumber);
                break;
            }
            
            case CMP:
            {
                ldouble_t valueA = stack.ctop();
                ldouble_t valueB = stack.ctop();

                stack.push(valueA == valueB);
                break;
            }

            case JE:
            case JNE:
            case CALL:
            case JUMP:
            {
                
                if (!(instruction.flags & IS_RESOLVED))
                {
                    const int* address = parser.ParseAddress(instruction.operand);
                    if (*address == -1) throw logic_error("The number of lines for this label is invalid.");
                    
                    instruction.operand = *address;
                    instruction.flags |= IS_RESOLVED;
                }

                if (instruction.opcode == JUMP || instruction.opcode == CALL) {
                    if (instruction.opcode == CALL) stack.enter_frame(instructionPointer);
                    instructionPointer = instruction.operand;
                }
                else
                    if      (instruction.opcode == JE  && stack.ctop())  { instructionPointer = instruction.operand; continue; }
                    else if (instruction.opcode == JNE && !stack.ctop()) { instructionPointer = instruction.operand; continue; }
                    else     instructionPointer++;

                continue;
            }

            case RETURN:
                instructionPointer = stack.leave_frame();
                continue;

            case INCLUDE:
                break;

            case STORE:
            {
                ldouble_t address = stack.ctop();
                ldouble_t value = stack.ctop();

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
                ldouble_t address = stack.ctop();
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
            { debug.SetTempEnabled(); cout << stack.ctop() << endl; isNeedSeperate = true; break; }
        }
        
        instructionPointer++;
    }
}
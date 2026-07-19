// Include
#include "parser.hpp"
using namespace std;

// Class Startup and Terminate
void Parser::Initialize(const char FileName[], std::vector<Instruction> *ByteCode)
{ mainFile.open(FileName, ios::in); if (!mainFile.is_open()) throw runtime_error("The program crashed due to an unexpected error while opening the file."); byteCodePtr = ByteCode; }

Parser::~Parser()
{ if (!mainFile.is_open()) mainFile.close(); }

// Clean Line
string_view Parser::CleanLine(const string_view &Line, const string_view &Filter)
{
    const string_view filter = " \n\t\r";
    string_view clippedLine = Line;

    const auto lineStart = clippedLine.find_first_not_of(filter);
    if (lineStart == string_view::npos) return "";
    clippedLine.remove_prefix(lineStart);

    const auto lineEnd = clippedLine.find_last_not_of(filter);
    if (lineEnd != string_view::npos) clippedLine = clippedLine.substr(0, lineEnd + 1);

    return clippedLine;
}

// Parse Double
double Parser::ParseDouble(const string_view &Content)
{
    double result = 0.0;
    double fraction = 0.1;
    bool isFraction = false;
    bool isNegative = false;

    if (Content.empty()) return 0.0;
    size_t index = 0;

    if (Content[index] == '-')
    { isNegative = true; index++; }

    else if (Content[index] == '+')
    index++;

    for(; index < Content.size(); ++index)
    {
        char ch = Content[index];

        if (ch < '0' || ch > '9') break;
        if (!isFraction) result = result * 10 + (ch - '0');
        else if (ch == '.') isFraction = true;
        else { result += (ch - '0') * fraction; fraction *= 0.1; }
    }

    return isNegative ? -result : result;
}

// Parse File
void Parser::ParseFile()
{
    string line;
    vector<Instruction> &byteCode = (*byteCodePtr);

    const char lineFilter[] = " \n\t\r";
    char wordFilter[sizeof(lineFilter) + 1];

    wordFilter[0] = ';';
    memcpy(wordFilter + 1, lineFilter, sizeof(lineFilter));

    cout << "--- [ PARSE PHASE ] ---" << endl;
    while (getline(mainFile, line))
    {
        lineCounter++;
        string_view clippedLine = CleanLine(line, lineFilter);
        
        bool hasOperand = false;
        Instruction instruction;
        
        while (!clippedLine.empty())
        {
            bool isNewLap = true;
            string_view word;
            size_t wordEnd = clippedLine.find_first_of(wordFilter);
            
            if (wordEnd == string_view::npos) {
                word = clippedLine;
                clippedLine = "";
            } else {
                word = clippedLine.substr(0, wordEnd);
                if (clippedLine[wordEnd] == ';') wordEnd++;
                clippedLine.remove_prefix(wordEnd);
            }

            if (word.empty()) 
            {
                clippedLine = CleanLine(clippedLine, lineFilter);
                continue;
            }
            
            if (word[0] == '$')
            { hasOperand = true; isNewLap = false; word.remove_prefix(1); }
            
            if (isNewLap && hasOperand) { instruction.operand = ParseDouble(word); hasOperand = false; }
            else instruction.opcode = StringToOpcode(word);
            
            clippedLine = CleanLine(clippedLine, lineFilter);
            cout << "Qor Parser >> " << word << " | " << OpcodeToString(instruction.opcode) << " | Has Operand? " << hasOperand << endl;
        }
        
        if (instruction.opcode == UNKNOWN)
        { 
            cout << "--- [ COMPILE ERROR ] ---" << '\n';
            cout << "   - Line " << lineCounter << '\n';

            exit(EXIT_FAILURE);
        }

        byteCode.push_back(instruction);
    }
    cout << endl;
}
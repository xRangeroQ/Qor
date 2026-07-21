// Include
#include "parser.hpp"
using namespace std;

// Class Startup and Terminate
void Parser::Initialize(std::vector<Instruction> *ByteCode, std::unordered_map<std::string, uint64_t> *LabelAddress)
{ byteCodePtr = ByteCode; labelAddressPtr = LabelAddress; }

Parser::~Parser()
{  }

// Clean Line
string_view Parser::CleanLine(const string_view &Line, const string_view &Filter)
{
    const string_view filter = " \n\t\r";
    string_view clippedLine = Line;

    const auto lineStart = clippedLine.find_first_not_of(Filter);
    if (lineStart == string_view::npos) return "";
    clippedLine.remove_prefix(lineStart);

    const auto lineEnd = clippedLine.find_last_not_of(Filter);
    if (lineEnd != string_view::npos) clippedLine = clippedLine.substr(0, lineEnd + 1);

    return clippedLine;
}

// Parse Double
ldouble_t Parser::ParseDouble(const string_view &Content)
{
    ldouble_t result = 0.0;
    ldouble_t fraction = 0.1;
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

        if (ch == '.') { isFraction = true; continue; }
        if (ch < '0' || ch > '9') break;

        if (!isFraction) result = result * 10 + (ch - '0');
        else { result += (ch - '0') * fraction; fraction *= 0.1; }
    }

    return isNegative ? -result : result;
}

// Parse Address
int* Parser::ParseAddress(const ldouble_t &Address)
{
    uint64_t addr = 0;
    memcpy(&addr, &Address, sizeof(addr));

    return reinterpret_cast<int*>(addr);
}

// Parse File
void Parser::ParseFile(const char FileName[])
{
    fstream file;
    file.open(FileName, ios::in);

    if (!file.is_open())
    {
        cout << "The program crashed due to an unexpected error while opening the file." << endl;
        exit(EXIT_FAILURE);
    }

    string line;

    vector<Instruction> &byteCode = (*byteCodePtr);
    unordered_map<string, uint64_t> &labelAddress = (*labelAddressPtr);

    const char lineFilter[] = " \n\t\r";
    char wordFilter[sizeof(lineFilter) + 1];

    wordFilter[0] = ';';
    memcpy(wordFilter + 1, lineFilter, sizeof(lineFilter));

    // Place static main entrance
    if (byteCode.empty())
    {
        Instruction mainInstruction;

        int* mainAddress = new int(-1);
        uint64_t mainAddressFormatted = reinterpret_cast<uint64_t>(mainAddress);

        mainInstruction.opcode = JUMP;
        mainInstruction.flags |= IS_ADDRESS;
        memcpy(&mainInstruction.operand, &mainAddressFormatted, sizeof(mainAddressFormatted));

        labelAddress["main"] = mainAddressFormatted;
        byteCode.push_back(mainInstruction);
    }

    cout << "--- [ PARSE PHASE ] ---" << endl;
    while (getline(file, line))
    {
        lineCounter++;
        bool hasOpcode = false;
        
        string_view clippedLine = CleanLine(line, lineFilter);
        Instruction instruction;
        
        while (!clippedLine.empty())
        {
            string_view word;
            bool isTerminator = false;
            size_t wordEnd = clippedLine.find_first_of(wordFilter);
            
            if (wordEnd == string_view::npos) {
                word = clippedLine;
                clippedLine = "";
            } else {
                word = clippedLine.substr(0, wordEnd);
                if (clippedLine[wordEnd] == ';') { wordEnd++; isTerminator = true; }
                clippedLine.remove_prefix(wordEnd);
            }
            
            if (word.empty()) continue;

            if (word.back() == ':')
            {
                word.remove_suffix(1);
                string label = string(word);

                if (labelAddress.find(label) != labelAddress.end())
                {
                    int* rawAddress = reinterpret_cast<int*>(labelAddress[label]);
                    *rawAddress = byteCode.size();
                } 
                else
                {
                    int* rawAddress = new int(byteCode.size());
                    labelAddress[label] = reinterpret_cast<uint64_t>(rawAddress);
                }
                continue;
            }
            
            if (instruction.opcode == UNKNOWN)
                instruction.opcode = StringToOpcode(word); 
            
            else if (IsAddressNeeded(instruction.opcode))
            {
                instruction.flags |= IS_ADDRESS;
                string label = string(word);

                auto it = labelAddress.find(label);
                if (it != labelAddress.end())
                    { memcpy(&instruction.operand, &it->second, sizeof(it->second)); }

                else
                {
                    int* labelLine = new int(-1);
                    uint64_t addr = reinterpret_cast<uint64_t>(labelLine);

                    memcpy(&instruction.operand, &addr, sizeof(addr));
                    labelAddress[label] = addr;
                }
            }

            else if (instruction.opcode == INCLUDE)
            {
                char* fileName = new char[word.size() + 1];
                memcpy(fileName, word.data(), word.size());
                fileName[word.size()] = '\0';

                cout << "Qor Parser >> " << fileName << endl;
                if (!any_of(parsedFiles.begin(), parsedFiles.end(), [&](char* Content) { return strcmp(fileName, Content) == 0; }))
                    { ParseFile(fileName); parsedFiles.push_back(fileName); }
                else
                    delete[] fileName;
            }

            else instruction.operand = ParseDouble(word);
            hasOpcode = true;

            
            clippedLine = CleanLine(clippedLine, lineFilter);
            cout << "Qor Parser >> " << word << " | " << OpcodeToString(instruction.opcode) << endl;

            if (isTerminator)
            { byteCode.push_back(instruction); instruction.Clear(); hasOpcode = false; }
        }
        
        if (!hasOpcode) continue;
        if (instruction.opcode == UNKNOWN)
        { 
            cout << '\n' << "--- [ PARSE ERROR ] ---" << '\n';
            cout << "   - Line " << lineCounter << '\n';

            exit(EXIT_FAILURE);
        }

        byteCode.push_back(instruction);
    }

    cout << endl;
    if (file.is_open()) file.close();
}
// Include
#include "parser.hpp"
using namespace std;

// Observe
void Parser::observe()
{
    string line;
           lineCounter = 0;

    while(getline(file, line))
    {
        line = trim(line);
        if (line == "" || line[0] == '!') continue;

        if (isLabel(line))
            { line.pop_back(); labelMap[line] = lineCounter; }
        else                   lineCounter++;
    }

    file.clear();
    file.seekg(0);
}

// Build
void Parser::build()
{
    string         line;
                   lineCounter = 0;
    vector<string> tokens;
    
    while(getline(file, line))
    {
        lineCounter++;

        line = trim(line);
        if (line == "" || line[0] == '!') continue;

        tokens = split(line); if (isLabel(tokens[0])) continue;
        transform(tokens[0].begin(), tokens[0].end(), tokens[0].begin(),
                [](uint8_t c) { return static_cast<uint8_t>(toupper(c)); });
        
        
        if (tokens[0] == "MOV" || tokens[0] == "PUSH")
        {
            tokens[0].push_back('_');

            if (isReg(tokens[2])) tokens[0].push_back('R');
            else                  tokens[0].push_back('C');
        }
        
        auto opCodeC = magic_enum::enum_cast<OpCode>(tokens[0]);
        if (!opCodeC.has_value())
        {
            cerr << ">> Invalid Operation Code!"          << '\n'
                 << setw(8) << ' ' << "Token -> " << tokens[0]   << '\n'
                 << setw(8) << ' ' << "Line  -> " << lineCounter << endl;

            throw runtime_error("Parse Error!");
        }
        
        OpCode            opCode   = opCodeC.value();
        array<int64_t, 2> opValues = {0, 0};

        for (int i = 1; i + 1 <= tokens.size(); i++)
            opValues[i - 1] = convert(tokens[i]);

        byteCode.push_back({opCode, opValues});
    }
}

// Trim
string Parser::trim(string &text)
{
    const auto start = text.find_first_not_of(" \r\t\n");
    if (start == string::npos)
        return {};

    const auto end   = text.find_last_not_of(" \r\t\n");

    return text.substr(start, end - start + 1);
}

// Split
vector<string> Parser::split(std::string &text, const char delimiter)
{
    vector<string> result;
    uint64_t       start   = 0;
    bool           isQuote = false;

    while (true)
    {
        const uint64_t pos = text.find(delimiter, start);
        if      (pos == string::npos)
        {
            result.emplace_back(text.substr(start));
            break;
        }
        else if (text.front() == '"') isQuote = true;
        else if (text.back()  == '"') isQuote = false;

        if (isQuote) continue;
        result.emplace_back(text.substr(start, pos - start));
        start = pos + 1;
    }

    return result;
}

// Convert
int64_t Parser::convert(const string &text)
{
    if      (isChar(text))      return text[1];
    else if (isReg(text))       return text[1] - '0';
    else if (!isdigit(text[0])) return getLabel(text);
    else if (isHex(text))       return stoll(text.substr(2, text.size() - 2), nullptr, 16);
    else                        return stoll(text);
}
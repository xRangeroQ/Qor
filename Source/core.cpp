// Include
#include <iostream>
#ifdef _WIN32
    #include <Windows.h>
#endif
using namespace std;

// Custom Headers
#include "Include/Interpreter/interpreter.hpp"
#include "Include/Parser/parser.hpp"


// Main
int main(int argc, char* argv[])
{
    if (argc < 2) 
    {
        cerr << "Missing Arguments!" << endl;
        return 1;
    }

    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
    #endif

    Parser mainParser(argv[1]);
    Interpreter interpreter(mainParser.getByteCode());

    // for (auto x : mainParser.getByteCode())
    //     cout << x.opCode << ' ' << x.opValues[0] << ' ' << x.opValues[1] << endl;

    interpreter.getMemory().write<char>(0x0000, "Hello World!", 13);
    interpreter.runByteCode();
    return 0;
}
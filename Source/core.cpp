// Include
#include <iostream>
#include "Include/qor.h"
using namespace std;

// Main Entrance Function
int main(int argc, char* argv[])
{
    if (argc < 2)
    { cerr << "Invalid arguments!" << endl; return -1; }

    Interpreter interpreter(argv[1]);
    interpreter.ShowByteCode();

    cin.get();

    interpreter.Execute();
    return 0;
}
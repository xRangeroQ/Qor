// Include
#include <iostream>
#include "Include/qor.h"
using namespace std;

// Main Entrance Function
int main(int argc, char* argv[])
{
    if (argc < 2)
    { cerr << "Invalid arguments!" << endl; return -1; }

    try {
        Interpreter interpreter(argv[1]);
    
        interpreter.ShowByteCode();
        interpreter.ShowRawByteCode();
    
        interpreter.Execute();
    } catch (exception &e)
    {
        cout << "Something went wrong! " << e.what() << endl;
    }
    
    return 0;
}
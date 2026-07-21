// Include
#include <iostream>
#include "Include/Interpreter/interpreter.hpp"
using namespace std;

// Main Entrance Function
int main(int argc, char* argv[])
{
    if (argc < 2)
    { cerr << "Invalid arguments!" << endl; return -1; }

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    try {
        Interpreter interpreter(argv[1], (argc < 3) ? false : atoi(argv[2]));
    
        interpreter.ShowRawByteCode();
        interpreter.ShowByteCode();
    
        interpreter.Execute();
    } catch (exception &e)
    {
        cout << "Something went wrong! " << e.what() << endl;
    }

    return 0;
}
#include "Engine.h"
#include <iostream>
#include <string>

int main()
{
    Engine engine;
    std::string input;
    while (std::getline(std::cin, input))
    {
        engine.line(input, std::cout);
    }
    return 0;
}

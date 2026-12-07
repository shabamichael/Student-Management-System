#include "input_validator.h"
#include <iostream>
#include <sstream>
#include <string>

namespace validation
{
    double getValidFloat(const std::string& prompt)
    {
        while (true)
        {
            std::cout << prompt;

            std::string input;
            std::getline(std::cin, input);

            std::istringstream stream(input);
            double value = 0.0;

            if (stream >> value)
            {
                stream >> std::ws;
                if (stream.eof())
                {
                    return value;
                }
            }

            std::cout << "Invalid input. Please enter a valid number.\n";
        }
    }
}

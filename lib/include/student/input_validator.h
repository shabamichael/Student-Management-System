
#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <concepts>
#include <string>
#include <type_traits>
#include "exceptions.h"

namespace validation
{
double getValidFloat(const std::string& prompt);

class validationCheck
{
public:
    template <typename T>
        requires std::is_arithmetic_v<T>
    T getValidDataType(T value, T min, T max) const
    {
        if (value < min || value > max)
        {
            if constexpr (std::is_integral_v<T>)
            {
                throw RollNoValueException(
                    "Roll number must be between " +
                    std::to_string(static_cast<long long>(min)) +
                    " and " +
                    std::to_string(static_cast<long long>(max)) +
                    ".");
            }
            else
            {
                throw AttendanceValueException(
                    "Value must be between " +
                    std::to_string(min) +
                    " and " +
                    std::to_string(max) +
                    ".");
            }
        }

        return value;
    }
};
}

#endif

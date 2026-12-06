
#include "input_validator.h"

#include <string>
#include <stdexcept>

namespace validation
{
    template <typename T>
    requires std::same_as<T, int> ||
             std::same_as<T, double>

    T validationCheck::getValidDataType(
        T value, T min, T max)
    {
        if (value < min || value > max)
        {
            if constexpr (std::same_as<T, int>)
            {
                throw RollNoValueException(
                    "Roll number must be between 1 and 200. Received: "
                    + std::to_string(value)
                );
            }
            else if constexpr (std::same_as<T, double>)
            {
                throw AttendanceValueException(
                    "Attendance must be between 0 and 100. Received: "
                    + std::to_string(value)
                );
            }
        }

        return value;
    }

    // Explicit template instantiations

    template int validationCheck::getValidDataType<int>(
        int, int, int
    );

    template double validationCheck::getValidDataType<double>(
        double, double, double
    );

    void validationCheck::check_existing_student()
    {
        // Reserved for future duplicate-student validation.
    }
}

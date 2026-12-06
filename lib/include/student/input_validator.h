
#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <concepts>
#include "exceptions.h"

namespace validation
{
    class validationCheck
    {
    public:
        template <typename T>
        requires std::same_as<T, int> ||
                 std::same_as<T, double>

        T getValidDataType(T value, T min, T max);

        void check_existing_student();
    };

    // Explicit template instantiation declarations
    extern template int validationCheck::getValidDataType<int>(
        int, int, int
    );

    extern template double validationCheck::getValidDataType<double>(
        double, double, double
    );
}

#endif

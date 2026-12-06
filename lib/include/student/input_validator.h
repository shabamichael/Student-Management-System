
#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <concepts>
#include "exceptions.h"

namespace validation
{
double getValidFloat(const std::string& prompt);
}

#endif

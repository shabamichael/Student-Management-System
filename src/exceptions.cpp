
#include "exceptions.h"

// Base exception constructor
ValidationException::ValidationException(
    ErrorStatus status,
    const std::string& message
)
    : std::runtime_error(message), status(status)
{
}

ErrorStatus ValidationException::getStatus() const noexcept
{
    return status;
}

// Roll number exception
RollNoValueException::RollNoValueException(
    const std::string& message
)
    : ValidationException(ErrorStatus::RollNoValue, message)
{
}

// Attendance exception
AttendanceValueException::AttendanceValueException(
    const std::string& message
)
    : ValidationException(ErrorStatus::AttendanceValue, message)
{
}

// String input exception
StringInputException::StringInputException(
    const std::string& message
)
    : ValidationException(ErrorStatus::StringNotAllowed, message)
{
}

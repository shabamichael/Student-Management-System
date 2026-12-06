
#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

// Error status codes
enum class ErrorStatus
{
    OK,
    RollNoValue,
    AttendanceValue,
    StringNotAllowed,
    NegativeValueError
};

// Base custom exception
class ValidationException : public std::runtime_error
{
private:
    ErrorStatus status;

public:
    explicit ValidationException(
        ErrorStatus status,
        const std::string& message
    );

    ErrorStatus getStatus() const noexcept;
};

// Roll number exception
class RollNoValueException : public ValidationException
{
public:
    explicit RollNoValueException(const std::string& message);
};

// Attendance exception
class AttendanceValueException : public ValidationException
{
public:
    explicit AttendanceValueException(const std::string& message);
};

// String input exception
class StringInputException : public ValidationException
{
public:
    explicit StringInputException(const std::string& message);
};

#endif

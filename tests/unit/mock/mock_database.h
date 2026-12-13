#pragma once

#include <gmock/gmock.h>
#include "database_interface.h"

class MockDatabase : public DatabaseInterface
{
public:
    MOCK_METHOD(bool, isConnected, (), (const, noexcept, override));

    MOCK_METHOD(
        bool,
        executeFile,
        (const std::string& filename),
        (override)
    );

    MOCK_METHOD(
        bool,
        saveStudent,
        (const StudentEntity::Student& student),
        (override)
    );

    MOCK_METHOD(
        std::optional<StudentEntity::Student>,
        findStudentByRollNo,
        (int rollNo),
        (const, override)
    );
};
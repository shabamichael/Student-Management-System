#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <sstream>
#include <iostream>
#include <optional>

#include "student_management.h"
#include "mock_database.h"

using testing::Return;
using testing::StrictMock;


//B. Create StudentManagementSystem mock tests
class StudentSearchTest : public testing::Test
{
protected:
    StrictMock<MockDatabase> mockDatabase;

    StudentManagementSystem studentManagement{mockDatabase};

    std::ostringstream output;
    std::streambuf* originalBuffer = nullptr;

    void SetUp() override
    {
        originalBuffer = std::cout.rdbuf(output.rdbuf());
    }

    void TearDown() override
    {
        std::cout.rdbuf(originalBuffer);
    }
};

//1. Testing Student found
TEST_F(StudentSearchTest, SearchStudentFound)
{
    StudentEntity::Student expectedStudent{
        1, "Ada", "Lovelace", "A", 95.5
    };

    EXPECT_CALL(mockDatabase, findStudentByRollNo(1))
        .WillOnce(Return(
            std::optional<StudentEntity::Student>{expectedStudent}
        ));

    studentManagement.searchStudent(1);

    EXPECT_NE(
        output.str().find("Student Found"),
        std::string::npos
    );

    EXPECT_NE(
        output.str().find("Ada"),
        std::string::npos
    );

    EXPECT_NE(
        output.str().find("Lovelace"),
        std::string::npos
    );

    EXPECT_NE(
        output.str().find("95.5"),
        std::string::npos
    );
}

//Test 2: Student not found
TEST_F(StudentSearchTest, SearchStudentNotFound)
{
    EXPECT_CALL(mockDatabase, findStudentByRollNo(100))
        .WillOnce(Return(
            std::optional<StudentEntity::Student>{std::nullopt}
        ));

    studentManagement.searchStudent(100);

    EXPECT_NE(
        output.str().find("Student with roll number 100 not found."),
        std::string::npos
    );
}

//Test 3: Verify the correct roll number is passed
TEST_F(StudentSearchTest, SearchStudentPassesCorrectRollNumber)
{
    EXPECT_CALL(mockDatabase, findStudentByRollNo(25))
        .Times(1)
        .WillOnce(Return(
            std::optional<StudentEntity::Student>{std::nullopt}
        ));

    studentManagement.searchStudent(25);
}
#include <gtest/gtest.h>
#include "database.h"
#include "student.h"

class DatabaseSearchTest : public testing::Test
{
protected:
    Database database{":memory:"};

    void SetUp() override
    {
        ASSERT_TRUE(database.isConnected());

        ASSERT_TRUE(
            database.executeFile("tests/test_data/test_schema.sql")
        );

        // Insert test students
        ASSERT_TRUE(database.saveStudent(
            StudentEntity::Student{
                1, "Ada", "Lovelace", "A", 95.5
            }
        ));

        ASSERT_TRUE(database.saveStudent(
            StudentEntity::Student{
                2, "Grace", "Hopper", "B", 88.0
            }
        ));
    }
};

TEST_F(DatabaseSearchTest, FindStudentByRollNo)
{
    auto student = database.findStudentByRollNo(1);

    ASSERT_TRUE(student.has_value());

    EXPECT_EQ(student->getRollNo(), 1);
    EXPECT_EQ(student->getFirstName(), "Ada");
    EXPECT_EQ(student->getLastName(), "Lovelace");
    EXPECT_EQ(student->getGrade(), "A");
    EXPECT_DOUBLE_EQ(student->getAttendance(), 95.5);
}


TEST_F(DatabaseSearchTest, ReturnNulloptWhenStudentNotFound)
{
    auto student = database.findStudentByRollNo(100);

    EXPECT_FALSE(student.has_value());
}


TEST_F(DatabaseSearchTest, FindCorrectStudentAmongMultipleStudents)
{
    auto student = database.findStudentByRollNo(2);

    ASSERT_TRUE(student.has_value());

    EXPECT_EQ(student->getRollNo(), 2);
    EXPECT_EQ(student->getFirstName(), "Grace");
    EXPECT_EQ(student->getLastName(), "Hopper");
}
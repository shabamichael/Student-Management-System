#include "database_interface.h"
#include "student_management.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

class MockDatabase : public DatabaseInterface {
public:
    MOCK_METHOD(bool, isConnected, (), (const, noexcept, override));
    MOCK_METHOD(bool, executeFile, (const std::string& filename), (override));
    MOCK_METHOD(bool, saveStudent,
        (const StudentEntity::Student& student), (override));
    MOCK_METHOD(
        std::vector<StudentEntity::Student>,
        displayAllStudents,
        (),
        (const, override)
    );
};

TEST(DatabaseMockTest, SaveStudentCallsDatabaseOperations) {
    MockDatabase database;
    StudentManagement::StudentManagementSystem management(database);
    StudentEntity::Student student(1, "Ada", "Lovelace", "A", 95.0);

    EXPECT_CALL(database, isConnected()).WillOnce(testing::Return(true));
    EXPECT_CALL(database, executeFile("database/schema.sql"))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(database, saveStudent(testing::_))
        .WillOnce(testing::Return(true));

    EXPECT_TRUE(management.saveToDatabase(student));
}

TEST(DatabaseMockTest, DisconnectedDatabaseSkipsSchemaAndSave) {
    MockDatabase database;
    StudentManagement::StudentManagementSystem management(database);
    StudentEntity::Student student(2, "Grace", "Hopper", "A", 98.0);

    EXPECT_CALL(database, isConnected()).WillOnce(testing::Return(false));
    EXPECT_CALL(database, executeFile(testing::_)).Times(0);
    EXPECT_CALL(database, saveStudent(testing::_)).Times(0);

    EXPECT_FALSE(management.saveToDatabase(student));
}

TEST(DatabaseMockTest, SchemaFailureSkipsSave) {
    MockDatabase database;
    StudentManagement::StudentManagementSystem management(database);
    StudentEntity::Student student(3, "Katherine", "Johnson", "A", 99.0);

    EXPECT_CALL(database, isConnected()).WillOnce(testing::Return(true));
    EXPECT_CALL(database, executeFile("database/schema.sql"))
        .WillOnce(testing::Return(false));
    EXPECT_CALL(database, saveStudent(testing::_)).Times(0);

    EXPECT_FALSE(management.saveToDatabase(student));
}

//Mock test: Return a list of students
TEST(DatabaseMockTest, ReturnAllStudents)
{
    MockDatabase mockDatabase;
    std::vector<StudentEntity::Student> expectedStudents
    
    {
        {1, "Ada", "Adaku", "A", 95.0},
        {2, "Grace", "Gracefully", "B", 88.0},
        {3, "Katherine", "Kathy", "A", 92.0}
    };

    EXPECT_CALL(mockDatabase, displayAllStudents())
        .Times(1)
        .WillOnce(testing::Return(expectedStudents));

    const auto students = mockDatabase.displayAllStudents();
    ASSERT_EQ(students.size(), 3);

    EXPECT_EQ(students[0].getFirstName(), "Ada");
    EXPECT_EQ(students[1].getFirstName(), "Grace");
    EXPECT_EQ(students[2].getFirstName(), "Katherine");
}


//Test an empty student list
TEST(MockDatabaseTest , ReturnEmptyStudentList)
{
    MockDatabase mockDatabase;

    EXPECT_CALL(mockDatabase, displayAllStudents())
        .Times(1)
        .WillOnce(testing::Return(
            std::vector<StudentEntity::Student>{}
        ));
    const auto students = mockDatabase.displayAllStudents();
    EXPECT_TRUE(students.empty());
}

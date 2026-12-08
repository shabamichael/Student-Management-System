#include "database.h"
#include "student.h"
#include "student_management.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

class MockDatabase : public DatabaseInterface {
public:
    MOCK_METHOD(bool, isConnected, (), (const, noexcept, override));
    MOCK_METHOD(bool, executeFile, (const std::string& filename), (override));
    MOCK_METHOD(bool, saveStudent,
        (const StudentEntity::Student& student), (override));
};

TEST(DatabaseMockTest, SaveStudentCallsDatabaseOperations) {
    MockDatabase database;
    StudentManagement::StudentManagementSystem system(database);
    StudentEntity::Student student(1, "Ada", "Lovelace", "A", 95.0);

    EXPECT_CALL(database, isConnected()).WillOnce(testing::Return(true));
    EXPECT_CALL(database, executeFile("database/schema.sql"))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(database, saveStudent(testing::_))
        .WillOnce(testing::Return(true));

    EXPECT_TRUE(system.saveToDatabase(student));
}

TEST(DatabaseMockTest, DisconnectedDatabaseSkipsSchemaAndSave) {
    MockDatabase database;
    StudentManagement::StudentManagementSystem system(database);
    StudentEntity::Student student(2, "Grace", "Hopper", "A", 98.0);

    EXPECT_CALL(database, isConnected()).WillOnce(testing::Return(false));
    EXPECT_CALL(database, executeFile(testing::_)).Times(0);
    EXPECT_CALL(database, saveStudent(testing::_)).Times(0);

    EXPECT_FALSE(system.saveToDatabase(student));
}

TEST(DatabaseMockTest, SchemaFailureSkipsSave) {
    MockDatabase database;
    StudentManagement::StudentManagementSystem system(database);
    StudentEntity::Student student(3, "Katherine", "Johnson", "A", 99.0);

    EXPECT_CALL(database, isConnected()).WillOnce(testing::Return(true));
    EXPECT_CALL(database, executeFile("database/schema.sql"))
        .WillOnce(testing::Return(false));
    EXPECT_CALL(database, saveStudent(testing::_)).Times(0);

    EXPECT_FALSE(system.saveToDatabase(student));
}

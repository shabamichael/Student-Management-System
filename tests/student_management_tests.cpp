#include "student_management.h"

#include <gtest/gtest.h>

TEST(StudentManagementTest, StartsEmpty) {
  const StudentManagement::StudentManagementSystem management;

  EXPECT_EQ(management.getTotalStudentCount(), 0);
}

TEST(StudentManagementTest, AddsStudentsAndReportsStatistics) {
  StudentManagement::StudentManagementSystem management;

  const StudentEntity::Student first(1, "Ada", "Lovelace", "A", 75.0);
  const StudentEntity::Student second(2, "Grace", "Hopper", "B", 92.0);
  const StudentEntity::Student third(3, "Katherine", "Johnson", "A", 63.0);

  management.addStudent(first);
  management.addStudent(second);
  management.addStudent(third);

  EXPECT_EQ(management.getTotalStudentCount(), 3);
  EXPECT_EQ(management.getLastStudentRegistered().getRollNo(), 3);
  EXPECT_EQ(management.getStudentWithHighestAttendance().getRollNo(), 2);
  EXPECT_EQ(management.getStudentWithLowestAttendance().getRollNo(), 3);
}

TEST(StudentManagementTest, IgnoresDuplicateRollNumbers) {
  StudentManagement::StudentManagementSystem management;
  management.addStudent(
      StudentEntity::Student(2, "Grace", "Hopper", "B", 92.0));
  management.addStudent(
      StudentEntity::Student(2, "Duplicate", "Student", "F", 0.0));

  EXPECT_EQ(management.getTotalStudentCount(), 1);
}

TEST(StudentManagementTest, DeletingStudentUpdatesAttendanceResults) {
  StudentManagement::StudentManagementSystem management;
  management.addStudent(
      StudentEntity::Student(1, "Ada", "Lovelace", "A", 75.0));
  management.addStudent(
      StudentEntity::Student(2, "Grace", "Hopper", "B", 92.0));
  management.addStudent(
      StudentEntity::Student(3, "Katherine", "Johnson", "A", 63.0));
  management.deleteStudent(2);

  EXPECT_EQ(management.getTotalStudentCount(), 2);
  EXPECT_EQ(management.getStudentWithHighestAttendance().getRollNo(), 1);
}
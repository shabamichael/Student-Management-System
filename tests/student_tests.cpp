#include "student.h"
#include <gtest/gtest.h> //GoogleTest header

//Test suite for the constructor
TEST(StudentTest, ConstructorInitializesProperties) 
{
  const StudentEntity::Student student(17, "Ada", "Lovelace", "A", 98.5);

  EXPECT_EQ(student.getRollNo(), 17);
  EXPECT_EQ(student.getFirstName(), "Ada");
  EXPECT_EQ(student.getLastName(), "Lovelace");
  EXPECT_EQ(student.getGrade(), "A");
  EXPECT_DOUBLE_EQ(student.getAttendance(), 98.5);
}

//Test suite for the setters and getters
TEST(StudentTest, SettersUpdateProperties) {
  StudentEntity::Student student(17, "Ada", "Lovelace", "A", 98.5);

  student.setFirstName("Augusta");
  student.setLastName("Byron");
  student.setGrade("A+");
  student.setAttendance(99.5);

  EXPECT_EQ(student.getFirstName(), "Augusta");
  EXPECT_EQ(student.getLastName(), "Byron");
  EXPECT_EQ(student.getGrade(), "A+");
  EXPECT_DOUBLE_EQ(student.getAttendance(), 99.5);
}
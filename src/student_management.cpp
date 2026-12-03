#include "student_management.h"
#include "student.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sqlite3.h>
#include <string>
#include <vector>

namespace entity = StudentEntity;

// Business logic
// Manages student records
namespace StudentManagement {
  // Function to add a new student to the system
  void StudentManagementSystem::addStudent(const entity::Student &student) {
  // Check if the student with the same roll number already exists
  for (const entity::Student &existing_student : students) 
  {
    if (existing_student.getRollNo() == student.getRollNo()) 
    {
      std::cout << "\n\033[31mRoll no unavailable!\033[0m\n"
                << "Student with roll number " 
                << student.getRollNo()
                << " already exists.\n";
      return;
    }
  }
  students.emplace_back(student);  // Add the student to the vector
  saveToFile(student);             // Save the student to file
  saveToDatabase(student);         // Save the student to database
}

// Saves the student to a file
void StudentManagementSystem::saveToFile(const entity::Student &student) const {
  std::ofstream outStream;
  outStream.open("students.txt", std::ios::app);
  if (!outStream) 
  {
    std::cerr << "Error opening file for saving.\n";
    return;
  }
  outStream << student.getRollNo() << "," 
            << student.getFirstName() << ","
            << student.getLastName() << "," 
            << student.getGrade() << ","
            << student.getAttendance() << "\n";
  outStream.close();
  std::cout << "\n\033[32mStudent added successfully!\033[0m\n";
}

// Save the student to a database
void StudentManagementSystem::saveToDatabase(
    const entity::Student &student) const {}

void StudentManagementSystem::displayAllStudents() const {
  if (students.empty()) {
    std::cout << "No students registered.\n";
    return;
  }
  for (const entity::Student &student : students) {
    std::cout << "Roll: " << student.getRollNo()
              << ", Name: " << student.getFirstName() << " "
              << student.getLastName() << ", Grade: " << student.getGrade()
              << ", Attendance: " << student.getAttendance() << "\n";
  }
}

void StudentManagementSystem::searchStudent(int rollNo) const {
  for (const entity::Student &student : students) {
    if (student.getRollNo() == rollNo) {
      std::cout << "Roll: " << student.getRollNo()
                << ", Name: " << student.getFirstName() << " "
                << student.getLastName() << ", Grade: " << student.getGrade()
                << ", Attendance: " << student.getAttendance() << "\n";
      return;
    }
  }
  std::cout << "Student with roll number " << rollNo << " not found.\n";
}

void StudentManagementSystem::updateStudent(int rollNo) {
  for (entity::Student &student : students) {
    if (student.getRollNo() == rollNo) {
      std::string grade;
      double attendance;
      std::cout << "New grade: ";
      std::cin >> grade;
      std::cout << "New attendance: ";
      std::cin >> attendance;
      student.setGrade(grade);
      student.setAttendance(attendance);
      std::cout << "Student updated successfully.\n";
      return;
    }
  }
  std::cout << "Student with roll number " << rollNo << " not found.\n";
}

void StudentManagementSystem::deleteStudent(int rollNo) {
  for (auto it = students.begin(); it != students.end(); ++it) {
    if (it->getRollNo() == rollNo) {
      students.erase(it);
      std::cout << "Student deleted successfully.\n";
      return;
    }
  }
  std::cout << "Student with roll number " << rollNo << " not found.\n";
}

int StudentManagementSystem::getTotalStudentCount() const {
  return static_cast<int>(students.size());
}

entity::Student StudentManagementSystem::getLastStudentRegistered() const {
  return students.empty() ? entity::Student() : students.back();
}

entity::Student StudentManagementSystem::getStudentWithHighestAttendance() const {
  if (students.empty()) {
    return entity::Student();
  }
  return *std::max_element(students.begin(), students.end(),
                           [](const entity::Student &left,
                              const entity::Student &right) {
                             return left.getAttendance() <
                                    right.getAttendance();
                           });
}

entity::Student StudentManagementSystem::getStudentWithLowestAttendance() const {
  if (students.empty()) {
    return entity::Student();
  }
  return *std::min_element(students.begin(), students.end(),
                           [](const entity::Student &left,
                              const entity::Student &right) {
                             return left.getAttendance() <
                                    right.getAttendance();
                           });
}
}  // namespace StudentManagement

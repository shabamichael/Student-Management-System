
#ifndef STUDENT_MANAGEMENT_H
#define STUDENT_MANAGEMENT_H

#include <string>
#include <vector>

#include "student.h"
#include "database.h"


namespace entity = StudentEntity;

// Business logic
// Manages student records
namespace StudentManagement
{
    class StudentManagementSystem
    {
    public:

        StudentManagementSystem();
        explicit StudentManagementSystem(DatabaseInterface& db);

        // Adds a new student to the system
        void addStudent(const entity::Student& student);

        // Collects and validates student input
        entity::Student getStudentInput();

        // Saves the student to a file
        void saveToFile(const entity::Student& student) const;

        // Saves the student to a database
        bool saveToDatabase(const entity::Student& student) const;

        // Displays all students
        void displayAllStudents() const;

        // Searches for a student by roll number
        void searchStudent(int rollNo) const;

        // Updates student information
        void updateStudent(int rollNo);

        // Deletes a student
        void deleteStudent(int rollNo);

        // Gets the total number of students
        int getTotalStudentCount() const;

        // Gets the last student registered
        entity::Student getLastStudentRegistered() const;

        // Gets the student with the highest attendance
        entity::Student getStudentWithHighestAttendance() const;

        // Gets the student with the lowest attendance
        entity::Student getStudentWithLowestAttendance() const;

    private:
        DatabaseInterface& database;
        std::vector<entity::Student> students;
    };
}

#endif

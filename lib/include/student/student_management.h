#ifndef STUDENT_MANAGEMENT_H
#define STUDENT_MANAGEMENT_H

#include <string>
#include "student.h"
#include <vector>

namespace entity = StudentEntity;

//Business logic
//Manages student records
namespace StudentManagement
{
    class StudentManagementSystem
    {
    public:
        StudentManagementSystem() = default;

        // Adds a new student to the system
        void addStudent(const entity::Student& student);

		//Saves the student to a file
        void saveToFile(const entity::Student& student) const;

        //Save the student to a database
		void saveToDatabase(const entity::Student& student) const;

        // Displays all students in the system
        void displayAllStudents() const;

        // Searches for a student by roll number
        void searchStudent(int rollNo) const;

        // Updates student information
        void updateStudent(int rollNo);

        // Deletes a student from the system
        void deleteStudent(int rollNo);

        // Gets the total count of students
        int getTotalStudentCount() const;

        // Gets the last student registered
        entity::Student getLastStudentRegistered() const;

        // Gets the student with the highest attendance
        entity::Student getStudentWithHighestAttendance() const;

        // Gets the student with the lowest attendance
        entity::Student getStudentWithLowestAttendance() const;

    private:
        std::vector<entity::Student> students;
    };
}

#endif
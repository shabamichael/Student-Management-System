#include "student_management.h"
#include <string>
#include "student.h"
#include <vector>
#include <iostream>

namespace entity = StudentEntity;

//Business logic
//Manages student records
namespace StudentManagement
{
    class StudentManagementSystem
    {
    public:
        StudentManagementSystem() {}

        // Function to add a new student to the system
        void addStudent(const entity::Student& student)
        {
            // Check if the student with the same roll number already exists
            for (const auto& existing_student : students)
            {
                if (existing_student.getRollNo() == student.getRollNo())
                {
					std::cout << "Student with roll number " << student.getRollNo() << " already exists." << std::endl;
					return;
                }
            }
           // students.push_back(student); // Add the student to the vector
			students.emplace_back(student) ; // Add the student to the vector
			saveToFile(student); // Save the student to file
			saveToDatabase(student); // Save the student to database
        }


        //Saves the student to a file
        void saveToFile(const entity::Student& student) const
        {

        }

        //Save the student to a database
        void saveToDatabase(const entity::Student& student) const
        {

        }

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

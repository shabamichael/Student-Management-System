#include <iostream>
#include <string>

#include "student.h"
#include "student_management.h"

int main() {
    int choice;
    StudentManagement::StudentManagementSystem system;

    do {
        std::cout << "\nWelcome to the Student Management System!\n"
                  << "----------------------------------------\n"
                  << "1. Add Student\n"
                  << "2. Display All Students\n"
                  << "3. Search Student\n"
                  << "4. Update Student\n"
                  << "5. Delete Student\n"
                  << "6. Exit\n"
                  << "----------------------------------------\n"
                  << "Please enter your choice: ";
        std::cin >> choice;
        std::cout << "\n";

        switch (choice) {
            case 1: 
            {
                int rollNo;
                std::string firstName;
                std::string lastName;
                std::string grade;
                double attendance;
                std::cout << "Roll number: ";
                std::cin >> rollNo;
                std::cout << "First name: ";
                std::cin >> firstName;
                std::cout << "Last name: ";
                std::cin >> lastName;
                std::cout << "Grade: ";
                std::cin >> grade;
                std::cout << "Attendance: ";
                std::cin >> attendance;
                
                system.addStudent(StudentEntity::Student(
                    rollNo, firstName, lastName, grade, attendance));
                break;
            }
            case 2:
                system.displayAllStudents();
                break;
            case 3: {
                int rollNo;
                std::cout << "Roll number: ";
                std::cin >> rollNo;
                system.searchStudent(rollNo);
                break;
            }
            case 4: {
                int rollNo;
                std::cout << "Roll number: ";
                std::cin >> rollNo;
                system.updateStudent(rollNo);
                break;
            }
            case 5: {
                int rollNo;
                std::cout << "Roll number: ";
                std::cin >> rollNo;
                system.deleteStudent(rollNo);
                break;
            }
            case 6:
                std::cout << "Exiting the program. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }
    } while (choice != 6);

    return 0;
}

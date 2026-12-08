
#include <iostream>
#include <limits>

#include "student_management.h"

int main()
{
    Database database("database/students.db");
    StudentManagement::StudentManagementSystem system(database);

    int choice = 0;

    do
    {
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

        // Invalid inputs scenario
        // discard character from the input stream
        if (!(std::cin >> choice))
        {
            std::cout << "Invalid input. Please enter a number.\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice)
        {
            case 1:
            {
                try
                {
                    // Input and validation are handled inside
                    // StudentManagementSystem.
                    StudentEntity::Student student =
                        system.getStudentInput();

                    system.addStudent(student);
                }
                catch (const std::exception& exception)
                {
                    std::cerr << "Error: " << exception.what() << '\n';
                }

                break;
            }

            case 2:
            {
                system.displayAllStudents();
                break;
            }

            case 3:
            {
                int rollNo;

                std::cout << "Enter student roll number: ";

                if (!(std::cin >> rollNo))
                {
                    std::cout << "Invalid roll number.\n";
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }

                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n');

                system.searchStudent(rollNo);
                break;
            }

            case 4:
            {
                int rollNo;

                std::cout << "Enter student roll number: ";

                if (!(std::cin >> rollNo))
                {
                    std::cout << "Invalid roll number.\n";
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }

                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n');

                system.updateStudent(rollNo);
                break;
            }

            case 5:
            {
                int rollNo;

                std::cout << "Enter student roll number: ";

                if (!(std::cin >> rollNo))
                {
                    std::cout << "Invalid roll number.\n";
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(), '\n');
                    break;
                }

                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n');

                system.deleteStudent(rollNo);
                break;
            }

            case 6:
            {
                std::cout << "Exiting the program. Goodbye!\n";
                break;
            }

            default:
            {
                std::cout << "Invalid choice. Please try again.\n";
                break;
            }
        }

    } while (choice != 6);

    return 0;
}

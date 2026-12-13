
#include "student_management.h"
#include "input_validator.h"
#include "exceptions.h"
#include "database.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <optional>


namespace entity = StudentEntity;

namespace
{
    // Reads a numeric value and rejects invalid input such as "abc" or "12xyz".
    template <typename T>
    T readNumber(const std::string& prompt)
    {
        T value{};

        while (true)
        {
            std::cout << prompt;

            std::string input;
            std::getline(std::cin, input);

            std::istringstream stream(input);

            if (stream >> value)
            {
                stream >> std::ws;

                if (stream.eof())
                {
                    return value;
                }
            }

            std::cout << "\033[31mInvalid input. Please enter a valid number.\033[0m\n";
        }
    }

    // Reads a number and applies the range validation.
    template <typename T>
    T readValidatedNumber(
        const std::string& prompt,
        T min,
        T max,
        validation::validationCheck& validator)
    {
        while (true)
        {
            T value = readNumber<T>(prompt);
            try
            {
                return validator.getValidDataType(value, min, max);
            }
            catch (const std::exception& error)
            {
                std::cout << "\033[31m" << error.what() << "\033[0m\n";
            }
        }
    }

    std::string readText(const std::string& prompt)
    {
        std::string value;

        while (true)
        {
            std::cout << prompt;
            std::getline(std::cin, value);

            if (!value.empty())
            {
                return value;
            }
            std::cout << "\033[31mInput cannot be empty. Try again.\033[0m\n";
        }
    }
}

namespace StudentManagement
{

    namespace
    {
        Database& getDefaultDatabase()
        {
            static Database database("database/students.db");
            return database;
        }
    }

    StudentManagementSystem::StudentManagementSystem()
        : database(getDefaultDatabase())
    {}

    StudentManagementSystem::StudentManagementSystem(DatabaseInterface& db)
        : database(db)
    {}

    // Collects and validates student information.
    entity::Student StudentManagementSystem::getStudentInput()
    {
        validation::validationCheck validator;

        std::cout << "\n========== Register Student ==========\n";

        int rollNo = readValidatedNumber<int>(
            "Enter roll number (1-200): ",
            1,
            200,
            validator
        );

        std::string firstName = readText("Enter first name: ");
        std::string lastName = readText("Enter last name: ");
        std::string grade = readText("Enter grade: ");

        double attendance = readValidatedNumber<double>(
            "Enter attendance (0-100): ",
            0.0,
            100.0,
            validator
        );

        return entity::Student(
            rollNo,
            firstName,
            lastName,
            grade,
            attendance
        );
    }


    //1. Adds a student after checking for duplicate roll numbers.
    void StudentManagementSystem::addStudent(const entity::Student& student)
    {
        for (const entity::Student& existingStudent : students)
        {
            if (existingStudent.getRollNo() == student.getRollNo())
            {
                std::cout << "\n\033[31mRoll number unavailable!\033[0m\n"
                          << "Student with roll number "
                          << student.getRollNo()
                          << " already exists.\n";
                return;
            }
        }

        students.emplace_back(student);

        saveToFile(student);
        
        // Save student to SQLite
        if (saveToDatabase(student))
        {
            std::cout << "Student saved successfully!\n";
            std::cout << "\n\033[32mStudent added to the system successfully!\033[0m\n";
        } else 
        {
            std::cout << "Unable to save student.\n";
        }
    }


    // Saves a student to a text file.
    void StudentManagementSystem::saveToFile(
        const entity::Student& student) const
    {
        std::ofstream outStream("students.txt", std::ios::app);

        if (!outStream)
        {
            std::cerr << "\033[31mError opening file for saving.\033[0m\n";
            return;
        }

        outStream << student.getRollNo() << ","
                  << student.getFirstName() << ","
                  << student.getLastName() << ","
                  << student.getGrade() << ","
                  << student.getAttendance() << '\n';

        if (!outStream)
        {
            std::cerr << "\033[31mError writing student data to file.\033[0m\n";
        }
    }

    // Saves a student to sqlite db.
    bool StudentManagementSystem::saveToDatabase(
        const entity::Student& student) const
    {
        if (!database.isConnected())
        {
            std::cerr << "Could not connect to the database.\n";
            return false;
        }

        if (!database.executeFile("database/schema.sql"))
        {
            std::cerr << "Database initialization failed.\n";
            return false;
        }

        return database.saveStudent(student);
    }

    // 2. Displays all registered students.
    void StudentManagementSystem::displayAllStudents() const
    {
        if (students.empty())
        {
            std::cout << "\nNo students registered.\n";
            return;
        }
        std::cout << "\n========== Registered Students ==========\n";
        for (const entity::Student& student : students)
        {
            std::cout << "Roll number: " << student.getRollNo()
                      << "\nName: " << student.getFirstName()
                      << " " << student.getLastName()
                      << "\nGrade: " << student.getGrade()
                      << "\nAttendance: " << student.getAttendance()
                      << "%\n"
                      << "-----------------------------------\n";
        }
    }


    // Searches for a student using their roll number.
    void StudentManagementSystem::searchStudent(int rollNo) const
    {
        const auto student = database.findStudentByRollNo(int rollNo);
        
            if (student.has_value())
            {
                std::cout << "\n========== Student Found ==========\n"
                          << "Roll number: " << student->getRollNo()
                          << "\nName: " << student->getFirstName()
                          << " " << student->getLastName()
                          << "\nGrade: " << student->getGrade()
                          << "\nAttendance: " << student->getAttendance()
                          << "%\n";
                return;
            }
        

        std::cout << "\nStudent with roll number "
                  << rollNo << " not found.\n";
    }


    // Updates a student's grade and attendance.
    void StudentManagementSystem::updateStudent(int rollNo)
    {
        validation::validationCheck validator;

        for (entity::Student& student : students)
        {
            if (student.getRollNo() == rollNo)
            {
                std::cout << "\n========== Update Student ==========\n";

                std::string grade = readText("Enter new grade: ");

                double attendance = readValidatedNumber<double>(
                    "Enter new attendance (0-100): ",
                    0.0,
                    100.0,
                    validator
                );

                student.setGrade(grade);
                student.setAttendance(attendance);

                std::cout << "\n\033[32mStudent updated successfully in memory.\033[0m\n";

                return;
            }
        }

        std::cout << "\nStudent with roll number "
                  << rollNo << " not found.\n";
    }


    // Deletes a student from the in-memory collection.
    void StudentManagementSystem::deleteStudent(int rollNo)
    {
        auto it = std::find_if(
            students.begin(),
            students.end(),
            [rollNo](const entity::Student& student)
            {
                return student.getRollNo() == rollNo;
            }
        );

        if (it != students.end())
        {
            students.erase(it);

            std::cout << "\n\033[32mStudent deleted successfully from memory.\033[0m\n";
            return;
        }

        std::cout << "\nStudent with roll number "
                  << rollNo << " not found.\n";
    }


    // Returns the total number of registered students.
    int StudentManagementSystem::getTotalStudentCount() const
    {
        return static_cast<int>(students.size());
    }


    // Returns the last registered student.
    entity::Student StudentManagementSystem::getLastStudentRegistered() const
    {
        if (students.empty())
        {
            return entity::Student();
        }

        return students.back();
    }


    // Returns the student with the highest attendance.
    entity::Student StudentManagementSystem::getStudentWithHighestAttendance() const
    {
        if (students.empty())
        {
            return entity::Student();
        }

        auto highest = std::max_element(
            students.begin(),
            students.end(),
            [](const entity::Student& left, const entity::Student& right)
            {
                return left.getAttendance() < right.getAttendance();
            }
        );

        return *highest;
    }


    // Returns the student with the lowest attendance.
    entity::Student StudentManagementSystem::getStudentWithLowestAttendance() const
    {
        if (students.empty())
        {
            return entity::Student();
        }

        auto lowest = std::min_element(
            students.begin(),
            students.end(),
            [](const entity::Student& left, const entity::Student& right)
            {
                return left.getAttendance() < right.getAttendance();
            }
        );

        return *lowest;
    }

}

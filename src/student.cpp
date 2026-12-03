//#include "../include/student/student.h"
#include "student.h"
#include <iostream>
#include <string>


//Student Data model
namespace StudentEntity
{
    // Default constructor
    Student::Student() : rollNo(0), fname(""), lname(""), grade(""), attendance(0.0) {}

    // Parameterized constructor
    Student::Student(int r, const std::string& fn, const std::string& ln, const std::string& g, double a):
        rollNo{ r }, fname{ fn }, lname{ ln }, grade{ g }, attendance{ a } {
    }

    // Getters or Accessors
    int Student::getRollNo() const
    {
        return rollNo;
    }

    std::string Student::getFirstName() const
    {
        return fname;
    }

    std::string Student::getLastName() const
    {
        return lname;
    }

    std::string Student::getGrade() const
    {
        return grade;
    }

    double Student::getAttendance() const
    {
        return attendance;
    }

    // Setters or Mutators
    void Student::setFirstName(const std::string& fn)
    {
        fname = fn;
    }

    void Student::setLastName(const std::string& ln)
    {
        lname = ln;
    }

    void Student::setGrade(const std::string& g)
    {
        grade = g;
    }

    void Student::setAttendance(double a)
    {
        attendance = a;
    }

} // namespace StudentEntity

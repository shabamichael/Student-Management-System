#ifndef DATABASE_INTERFACE_H
#define DATABASE_INTERFACE_H

#include <string>
#include <vector>
#include "student.h"
#include <optional>

class DatabaseInterface {
public:
    virtual ~DatabaseInterface() = default;

    virtual bool isConnected() const noexcept = 0;
    virtual bool executeFile(const std::string& filename) = 0;
    virtual bool saveStudent(const StudentEntity::Student& student) = 0;
    virtual std::vector<StudentEntity::Student> displayAllStudents() const = 0;
    virtual std::optional<StudentEntity::Student>findStudentByRollNo(int rollNo) const =0;
};

#endif
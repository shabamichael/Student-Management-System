#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <vector>
#include "database_interface.h"
#include "student.h"




class Database : public DatabaseInterface {
private:
    sqlite3* db = nullptr;

public:
    explicit Database(const std::string& dbFileName);

    ~Database() override;

    bool isConnected() const noexcept override;

    bool executeFile(const std::string& filename) override;

    sqlite3* getConnection() const noexcept;

    bool saveStudent(const StudentEntity::Student& student) override;

    std::vector<StudentEntity::Student> displayAllStudents() const override;

    std::optional<StudentEntity::Student>findStudentByRollNo(int rollNo) const override ;

};

#endif
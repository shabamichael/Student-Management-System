#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <string>
#include "student.h"

class Database {
private:
    sqlite3* db = nullptr;

public:
    explicit Database(const std::string& dbFileName);

    ~Database();

    bool isConnected() const noexcept;

    bool executeFile(const std::string& filename);

    sqlite3* getConnection() const noexcept;

    bool saveStudent(const StudentEntity::Student& student);
};

#endif
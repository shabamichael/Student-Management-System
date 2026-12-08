#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <string>
#include "student.h"

class DatabaseInterface {
public:
    virtual ~DatabaseInterface() = default;

    virtual bool isConnected() const noexcept = 0;
    virtual bool executeFile(const std::string& filename) = 0;
    virtual bool saveStudent(const StudentEntity::Student& student) = 0;
};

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
};

#endif
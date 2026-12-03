
#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <string>

class Database
{
private:
    sqlite3* db = nullptr;

public:
    explicit Database(const std::string& filename);

    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool connect();
    void disconnect();

    bool createTables();

    sqlite3* getConnection() const;
};

#endif


#include "student/database.h"

#include <iostream>

Database::Database(const std::string& filename)
{
    // Store or open the database filename
}

Database::~Database()
{
    disconnect();
}

bool Database::connect()
{
    // Open SQLite database
    int result = sqlite3_open(
        "database/students.db",
        &db
    );

    if (result != SQLITE_OK)
    {
        std::cerr << "Database connection failed: "
                  << sqlite3_errmsg(db) << '\n';

        return false;
    }

    std::cout << "Database connected successfully.\n";

    return true;
}

void Database::disconnect()
{
    if (db != nullptr)
    {
        sqlite3_close(db);
        db = nullptr;
    }
}

bool Database::createTables()
{
    const char* sql = R"(
        CREATE TABLE IF NOT EXISTS students (
            rollNo INTEGER PRIMARY KEY,
            name TEXT NOT NULL,
            grade TEXT NOT NULL,
            attendance REAL NOT NULL
        );
    )";

    char* errorMessage = nullptr;

    int result = sqlite3_exec(
        db,
        sql,
        nullptr,
        nullptr,
        &errorMessage
    );

    if (result != SQLITE_OK)
    {
        std::cerr << "SQL Error: "
                  << errorMessage << '\n';

        sqlite3_free(errorMessage);
        return false;
    }

    return true;
}

sqlite3* Database::getConnection() const
{
    return db;
}

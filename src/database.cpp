#include "database.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include "student.h"

Database::Database(const std::string& filename) {
    int result = sqlite3_open(filename.c_str(), &db);

    if (result != SQLITE_OK) {
        std::cerr << "Database connection failed: "
                  << sqlite3_errmsg(db) << '\n';
    }
}

Database::~Database() {
    if (db != nullptr) {
        sqlite3_close(db);
    }
}

bool Database::isConnected() const noexcept {
    return db != nullptr;
}

sqlite3* Database::getConnection() const noexcept {
    return db;
}

bool Database::executeFile(const std::string& filename) 
{

    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Unable to open SQL file.\n";
        return false;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    std::string sql = buffer.str();

    char* errorMessage = nullptr;

    int result = sqlite3_exec(
        db,
        sql.c_str(),
        nullptr,
        nullptr,
        &errorMessage
    );

    if (result != SQLITE_OK) {
        std::cerr << "SQL Error: "
                  << errorMessage << '\n';

        sqlite3_free(errorMessage);
        return false;
    }

    return true;
}

bool Database::saveStudent(const StudentEntity::Student& student) 
{
    const char* sql =
        "INSERT INTO students "
        "(rollNo, fname,lname, grade, attendance) "
        "VALUES (?, ?, ?, ? , ?);";

    sqlite3_stmt* stmt = nullptr;

    // Prepare SQL statement
    int result = sqlite3_prepare_v2(
        db,
        sql,
        -1,
        &stmt,
        nullptr
    );

    if (result != SQLITE_OK) {
        std::cerr << "SQL preparation failed: "
                  << sqlite3_errmsg(db) << '\n';
        return false;
    }

    // Bind student information
    sqlite3_bind_int(
        stmt, 1, student.getRollNo()
    );

    sqlite3_bind_text(
        stmt, 2, student.getFirstName().c_str(),
        -1, SQLITE_TRANSIENT
    );

     sqlite3_bind_text(
        stmt, 3, student.getLastName().c_str(),
        -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_text(
        stmt, 4, student.getGrade().c_str(),
        -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_double(
        stmt, 5, student.getAttendance()
    );

    // Execute SQL statement
    result = sqlite3_step(stmt);

    if (result != SQLITE_DONE) {
        std::cerr << "Failed to save student: "
                  << sqlite3_errmsg(db) << '\n';

        sqlite3_finalize(stmt);
        return false;
    }

    // Release prepared statement
    sqlite3_finalize(stmt);

    return true;
}

    std::vector<StudentEntity::Student> Database::displayAllStudents() const
    {
        std::vector<StudentEntity::Student> students;
        if(!db)
        {
            std::cerr << "Databased is not connected.\n";
            return students;
        }
        const char* sql = 
         "SELECT rollNo, firstName, lastName, grade, attendance "
        "FROM students ORDER BY rollNo;";

         sqlite3_stmt* statement = nullptr;
         int result = sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &statement,
            nullptr
         );

         if(result != SQLITE_OK)
         {
            std::cerr << "Failed to prepare query: "
                      << sqlite3_errmsg(db) <<'\n'  ;
            return students;
         }
         while((result = sqlite3_step(statement)) == SQLITE_ROW)
     {
        int rollNo = sqlite3_column_int(statement, 0);

        const char* firstName =
            reinterpret_cast<const char*>(
                sqlite3_column_text(statement, 1));

        const char* lastName =
            reinterpret_cast<const char*>(
                sqlite3_column_text(statement, 2));

        const char* grade =
            reinterpret_cast<const char*>(
                sqlite3_column_text(statement, 3));

        double attendance =
            sqlite3_column_double(statement, 4);

        students.emplace_back(
            rollNo,
            firstName ? firstName : "",
            lastName ? lastName : "",
            grade ? grade : "",
            attendance
        );
    }

    if (result != SQLITE_DONE)
    {
        std::cerr << "Failed to retrieve students: "
                  << sqlite3_errmsg(db) << '\n';
        students.clear();
    }

    sqlite3_finalize(statement);

    return students;
}


    std::optional<StudentEntity::Student>findStudentByRollNo(int rollNo) const 
    {
        const char* sql = 
        "SELECT rollNo, fName, lName, grade, attendance"
        "FROM students WHERE rollNo = ?;";

        sqlite3_stmt* stmt = nullptr;
        int result = sqlite3_prepare_v2(
            db,
            sql,
            -1,
            &stmt,
            nullptr
        );

        if(result != SQLITE_OK)
        {
            std::cerr << "Failed to prepare query: "
                      << sqlite3_errmsg(db) << '\n';
            return std::nullopt;
        }

        sqlite3_bind_int(stmt, 1, rollNo);

        std::optional<StudentEntity::Student> student;

    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        student.emplace(
            sqlite3_column_int(stmt, 0),
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 1)),
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 2)),
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 3)),
            sqlite3_column_double(stmt, 4)
        );
    }

    sqlite3_finalize(stmt);

    return student;

    }

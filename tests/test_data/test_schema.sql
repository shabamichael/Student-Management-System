CREATE TABLE IF NOT EXISTS students(
    rollNo INTEGER PRIMARY KEY,
    fName TEXT NOT NULL,
    lName TEXT NOT NULL,
    grade TEXT NOT NULL,
    attendance REAL NOT NULL
);
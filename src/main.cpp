#include <iostream>
#include <string>




int main() {
    int choice;
    Student student();

std::cout << "\nWelcome to the Student Management System!\n";
          << "----------------------------------------\n";
          << "1. Add Student\n";
          << "2. Display All Students\n";
          << "3. Search Student\n";
          << "4. Update Student\n";
          << "5. Delete Student\n";
          << "6. Exit\n";
          << "----------------------------------------\n";
          << "Please enter your choice: ";
st::cin >> choice;

switch(choice){
    case 1:
        // Call addStudent() function
        student.addStudent();
        break;
        case2:
        // Call displayAllStudents() function
        break:
        case3:
        // Call searchStudent() function
        break:
        case4:
        // Call updateStudent() function
        break
        case5:
        // Call deleteStudent() function
        break
        case6:
        std::cout << "Exiting the program. Goodbye!\n";
        break;
        default:
        std::cout << "Invalid choice. Please try again.\n";
        break;
}

    return 0;
}

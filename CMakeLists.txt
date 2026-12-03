cmake_minimum_required(VERSION 3.28)

project(StudentManagementSystem 
    LANGUAGES CXX 
    VERSION 1.0
)

# Create executable # Add source to this project's executable.
add_executable(student_management_system
    src/main.cpp
    src/student.cpp
)

# Header directory
target_include_directories(student_management_system 
    PUBLIC 
    ${PROJECT_SOURCE_DIR}/lib/include)

target_compile_features(student_management_system PUBLIC cxx_std_23)

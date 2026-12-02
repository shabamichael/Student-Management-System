cmake_minimum_required(VERSION 3.28)

project(StudentManagementSystem LANGUAGES CXX)

add_executable(student_management_system
    src/main.cpp
)

target_compile_features(student_management_system PUBLIC cxx_std_23)

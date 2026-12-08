cmake_minimum_required(VERSION 3.28)

project(StudentManagementSystem 
    LANGUAGES CXX 
    VERSION 1.0
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#SQLite package dependency
find_package(SQLite3 REQUIRED)

# Create executable # Add source to this project's executable.
add_executable(student_management_system
     src/main.cpp
    src/student.cpp
    src/student_management.cpp
    src/database.cpp
     src/input_validator.cpp
    src/exceptions.cpp
)

# Header directory
target_include_directories(student_management_system 
    PUBLIC 
    ${PROJECT_SOURCE_DIR}/lib/include
    ${PROJECT_SOURCE_DIR}/lib/include/student
)



target_link_libraries(student_management_system
    PRIVATE SQLite::SQLite3
)

target_compile_features(student_management_system PUBLIC cxx_std_23)

include(CTest)
enable_testing()


if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

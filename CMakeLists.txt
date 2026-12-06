cmake_minimum_required(VERSION 3.28)

project(StudentManagementSystem 
    LANGUAGES CXX 
    VERSION 1.0
)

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
cmake_minimum_required(VERSION 3.28)
project(StudentManagementSystem
    LANGUAGES CXX
    VERSION 1.0
)

find_package(SQLite3 REQUIRED)

add_library(student_management
    src/student.cpp
    src/student_management.cpp
    src/database.cpp
)

target_include_directories(student_management
    PUBLIC
        ${PROJECT_SOURCE_DIR}/lib/include
        ${PROJECT_SOURCE_DIR}/lib/include/student
)

target_link_libraries(student_management
    PRIVATE SQLite::SQLite3
)

target_compile_features(student_management PUBLIC cxx_std_23)

add_executable(student_management_system src/main.cpp)
target_link_libraries(student_management_system PRIVATE student_management)

include(CTest)

if(BUILD_TESTING)
    find_package(GTest CONFIG QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    include(GoogleTest)

    add_executable(student_tests tests/student_tests.cpp)
    target_link_libraries(student_tests PRIVATE student_management GTest::gtest_main)
    gtest_discover_tests(student_tests)

    add_executable(student_management_tests tests/student_management_tests.cpp)
    target_link_libraries(student_management_tests
        PRIVATE student_management GTest::gtest_main
    )

    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/test-data")
    gtest_discover_tests(student_management_tests
        PROPERTIES
            WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/test-data"
    )
endif()

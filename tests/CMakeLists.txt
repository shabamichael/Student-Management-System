#Find the GTest package, falling back to FetchContent
find_package(GTest QUIET)

if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(googletest)
endif()

#Define the test executables
add_executable(student_tests
    student_tests.cpp
    student_management_tests.cpp
    database_mock_tests.cpp
    
    ${PROJECT_SOURCE_DIR}/src/student.cpp
    ${PROJECT_SOURCE_DIR}/src/student_management.cpp
    ${PROJECT_SOURCE_DIR}/src/database.cpp
    ${PROJECT_SOURCE_DIR}/src/input_validator.cpp
    ${PROJECT_SOURCE_DIR}/src/exceptions.cpp
)

target_include_directories(student_tests
    PRIVATE
    ${PROJECT_SOURCE_DIR}/lib/include
    ${PROJECT_SOURCE_DIR}/lib/include/student
    ${PROJECT_SOURCE_DIR}/lib/include/database
    ${PROJECT_SOURCE_DIR}/tests/mocks
)

#Link it with GoogleTest and SQLite
target_link_libraries(student_tests PRIVATE 
    GTest::gtest_main 
    GTest::gmock 
    SQLite::SQLite3
)

#Register GTest for CTest
include(GoogleTest)
gtest_discover_tests(student_tests
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
)

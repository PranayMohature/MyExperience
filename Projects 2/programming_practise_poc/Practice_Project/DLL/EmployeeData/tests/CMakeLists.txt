cmake_minimum_required(VERSION 3.1)
project(EmployeeDataTest)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Set Qt path
set(CMAKE_PREFIX_PATH "C:/Qt/Qt5.6.3/5.6.3/mingw49_32")

#Find QtCore
find_package(Qt5Core REQUIRED)

#project root
set(PROJECT_ROOT "C:/Qt_Work/programming_practise_poc/Practice_Project/DLL")

#Include path for EmployeeData
include_directories("${PROJECT_ROOT}/EmployeeData")

#Define paths for the binary and library files
set(EMPLOYEE_DATA_BIN "${PROJECT_ROOT}/bin")
set(EMPLOYEE_DATA_LIB "${EMPLOYEE_DATA_BIN}/libEmployeeData.a")
set(EMPLOYEE_DATA_DLL "${EMPLOYEE_DATA_BIN}/EmployeeData.dll")

#Build the test executable
add_executable(EmployeeDataTest main.cpp)
target_include_directories(EmployeeDataTest PRIVATE "${PROJECT_ROOT}/EmployeeData")
target_link_libraries(EmployeeDataTest PRIVATE Qt5::Core "${EMPLOYEE_DATA_LIB}")

#Copy DLL to the test directory after build
add_custom_command(TARGET EmployeeDataTest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${EMPLOYEE_DATA_DLL}"
    $<TARGET_FILE_DIR:EmployeeDataTest>)

#Enable testing
enable_testing()

add_test(NAME Test_AddEmployee COMMAND EmployeeDataTest --gtest_filter=Test_AddEmployee)
add_test(NAME Test_RemoveEmployee COMMAND EmployeeDataTest --gtest_filter=Test_RemoveEmployee)
add_test(NAME Test_SetID COMMAND EmployeeDataTest --gtest_filter=Test_SetID)
add_test(NAME Test_SetEmail COMMAND EmployeeDataTest --gtest_filter=Test_SetEmail)
add_test(NAME Test_ExportImportJson COMMAND EmployeeDataTest --gtest_filter=Test_ExportImportJson)
add_test(NAME AllTests COMMAND EmployeeDataTest)

cmake_minimum_required(VERSION 3.10)
project(MyProject VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(task_manager
    main.cpp
    src/TaskManager.cpp
    src/Task.cpp
    src/DueDate.cpp
    src/Time.cpp
    src/Categories.cpp
    src/Folder.cpp
    src/Dashboard.cpp
    src/Account.cpp
    src/OpeningPage.cpp
)

target_include_directories(task_manager PRIVATE header)

enable_testing()
add_subdirectory(external/googletest)

add_executable(run_tests
    tests/test.cpp
    src/TaskManager.cpp
    src/Task.cpp
    src/DueDate.cpp
    src/Time.cpp
    src/Categories.cpp
    src/Folder.cpp
    src/Dashboard.cpp
    src/Account.cpp
    src/OpeningPage.cpp
)
target_include_directories(run_tests PRIVATE header)
target_link_libraries(run_tests GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(run_tests)

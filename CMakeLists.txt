cmake_minimum_required(VERSION 3.14)
project(Task_Manager VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(HTTPLIB_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    cpp_httplib
    GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
    GIT_TAG v0.18.3
    GIT_SHALLOW TRUE
)
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(cpp_httplib nlohmann_json)

add_library(task_core STATIC
    src/Task.cpp
    src/DueDate.cpp
    src/Time.cpp
    src/Categories.cpp
    src/Folder.cpp
    src/Dashboard.cpp
    src/Account.cpp
    src/OpeningPage.cpp
)
target_include_directories(task_core PUBLIC header)

add_executable(task_manager
    main.cpp
    src/TaskManager.cpp
)
target_link_libraries(task_manager PRIVATE task_core)

add_executable(task_web
    web_main.cpp
    src/JsonSerialization.cpp
    src/UserStorage.cpp
)
target_link_libraries(task_web PRIVATE
    task_core
    httplib::httplib
    nlohmann_json::nlohmann_json
)

enable_testing()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/googletest/CMakeLists.txt")
    add_subdirectory(external/googletest)
else()
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(run_tests tests/test.cpp)
target_link_libraries(run_tests PRIVATE task_core GTest::gtest_main)

add_executable(run_web_tests
    tests/web_serialization_test.cpp
    tests/web_storage_test.cpp
    src/JsonSerialization.cpp
    src/UserStorage.cpp
)
target_link_libraries(run_web_tests PRIVATE
    task_core
    GTest::gtest_main
    nlohmann_json::nlohmann_json
)

include(GoogleTest)
gtest_discover_tests(run_tests)
gtest_discover_tests(run_web_tests)

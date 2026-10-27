cmake_minimum_required(VERSION 3.10)

project(ConnectFourHomework LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(connect_four_core
    src/Cell.cpp
    src/ConnectFourAbstract.cpp
    src/ConnectFourPlus.cpp
    src/ConnectFourDiag.cpp
    src/ConnectFourPlusUndo.cpp
)
target_include_directories(connect_four_core PUBLIC src)

add_executable(connect_four src/main.cpp)
target_link_libraries(connect_four PRIVATE connect_four_core)

enable_testing()
add_executable(connect_four_tests tests/GameTests.cpp)
target_link_libraries(connect_four_tests PRIVATE connect_four_core)
add_test(NAME connect_four_tests COMMAND connect_four_tests)

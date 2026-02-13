cmake_minimum_required(VERSION 3.20)
project(ProgettoLabProgrammazione)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(bank_app
        src/main.cpp
        src/Date.cpp
        src/Ledger.cpp
        src/Transaction.cpp
        src/csvstorage.cpp
)

target_include_directories(bank_app PRIVATE include)

# ------------------ Tests (Catch2) ------------------
include(FetchContent)

FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.4
)
FetchContent_MakeAvailable(Catch2)

add_executable(bank_tests
        Tests/test_ledger.cpp
        Tests/test_storage.cpp
        src/Date.cpp
        src/Ledger.cpp
        src/Transaction.cpp
        src/csvstorage.cpp
)

target_include_directories(bank_tests PRIVATE include)
target_link_libraries(bank_tests PRIVATE Catch2::Catch2WithMain)

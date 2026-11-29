cmake_minimum_required(VERSION 3.16)

project(QBigotec LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(QBIGOTEC_BUILD_TESTS "Build the GoogleTest suite" ON)

file(GLOB_RECURSE QBIGOTEC_CORE_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/application/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/domain/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/infrastructure/*.cpp)

add_library(qbigotec_core STATIC ${QBIGOTEC_CORE_SOURCES})
target_include_directories(qbigotec_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(qbigotec_core PUBLIC -Wall -Wextra -Wpedantic)

add_executable(qbigotec_app src/main.cpp)
target_link_libraries(qbigotec_app PRIVATE qbigotec_core)

if(QBIGOTEC_BUILD_TESTS)
    enable_testing()

    find_package(GTest QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.14.0
            GIT_SHALLOW TRUE
        )
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(qbigotec_tests tests/test_core.cpp)
    target_link_libraries(qbigotec_tests PRIVATE qbigotec_core GTest::gtest_main)
    target_compile_options(qbigotec_tests PRIVATE -Wall -Wextra -Wpedantic)

    include(GoogleTest)
    gtest_discover_tests(qbigotec_tests)
endif()

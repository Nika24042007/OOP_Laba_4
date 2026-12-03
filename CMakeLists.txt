cmake_minimum_required(VERSION 3.20)
project(lab04_figures LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

option(ENABLE_SANITIZERS "Enable AddressSanitizer" ON)
if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

set(SOURCES
    Circle.cpp
    Ellipse.cpp
    Sector.cpp
    Collection.cpp
)


add_library(figures_lib ${SOURCES})

target_include_directories(figures_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})


add_executable(lab04_app main.cpp)
target_link_libraries(lab04_app PRIVATE figures_lib)

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab04_tests test_figures.cpp)
target_link_libraries(lab04_tests PRIVATE figures_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab04_tests)
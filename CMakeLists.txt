cmake_minimum_required(VERSION 3.14)
project(laba3stack)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Решаем конфликт CRT библиотек для MSVC
if(MSVC)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
endif()

# Основное приложение
add_executable(laba3stack 
    src/main.cpp
    include/calculator.h
    include/stack.h
)

target_include_directories(laba3stack PUBLIC include)

# Тесты
enable_testing()

# Автоматическая загрузка GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Тесты
add_executable(tests
    tests/test_calculator.cpp
    tests/test_stack.cpp
)

target_include_directories(tests PUBLIC include)

# Подключаем gtest к тестам
target_link_libraries(tests PRIVATE GTest::gtest_main)

# Добавляем тест в CTest
add_test(NAME AllTests COMMAND tests)

# Для Windows
if(WIN32)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

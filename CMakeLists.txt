cmake_minimum_required(VERSION 3.16)
project(console-text-editor LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(editor main.c
        input.c
        snapshot.c
        text_operations.c
        file_operations.c
)

if (MSVC)
    target_compile_options(editor PRIVATE /W4)
    target_compile_definitions(editor PRIVATE _CRT_SECURE_NO_WARNINGS)
else ()
    target_compile_options(editor PRIVATE -Wall -Wextra)
endif ()

enable_testing()
find_package(Python3 COMPONENTS Interpreter REQUIRED)
add_test(NAME editor
        COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/test/test.py $<TARGET_FILE:editor>)

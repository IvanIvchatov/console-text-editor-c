# Console Text Editor in C

[![CI](https://github.com/IvanIvchatov/console-text-editor-c/actions/workflows/ci.yml/badge.svg)](https://github.com/IvanIvchatov/console-text-editor-c/actions/workflows/ci.yml)

A menu-driven text editor for the terminal, written in plain C with manual memory management.
The text is stored as a dynamically resized array of lines (`char**`) that grows with `malloc`/`realloc`.

## Features

- Append text and start new lines
- Insert text at a given line and position (with replacement)
- Search for a substring
- Delete, copy, cut and paste with an internal clipboard
- Save to and load from a file
- **Undo / redo** of the last three changes, based on two stacks of text snapshots

Lines and file names can have any length. If there is not enough memory or a file cannot be read,
the editor reports an error and keeps the current text.

## Structure

| File | Responsibility |
|---|---|
| `main.c` | Menu and command loop |
| `input.c` | Reading lines of any length and numbers |
| `text_operations.c` | Editing: insert, delete, search, copy/cut/paste |
| `snapshot.c` | Copying the text, undo/redo stacks |
| `file_operations.c` | Saving and loading text files |
| `test/test.py` | Tests that run the editor and compare the saved text |

## Build & run

Requires CMake 3.16+ and a C11 compiler, plus Python 3 for the tests.

```bash
cmake -S . -B build
cmake --build build
./build/editor
```

In Visual Studio or CLion open the folder itself, both support CMake. Visual Studio puts the program
in a subfolder such as `build/Debug`.

## Tests

```bash
ctest --test-dir build -C Debug --output-on-failure
```

CI runs them on Windows and on Ubuntu, where AddressSanitizer and UBSan also look for memory errors
and leaks.

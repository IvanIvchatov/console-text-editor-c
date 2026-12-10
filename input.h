#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>

typedef enum {
    READ_OK,
    READ_END,   // nothing left to read
    READ_ERROR  // the file cannot be read or there is not enough memory
} ReadResult;

// Reads a whole line of any length without '\n'. After READ_OK the caller frees *line.
ReadResult readLine(FILE* file, char** line);

// Ask the user for a line or a number. Return 1 on success, 0 otherwise.
int askLine(const char* prompt, char** line);
int askNumber(const char* prompt, int* number);

#endif

#include "input.h"
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

ReadResult readLine(FILE* file, char** line) {
    size_t length = 0;
    size_t capacity = 64;
    char* buffer = malloc(capacity);

    // Without memory the line is still read to the end, so that its rest
    // is not taken for the next command.
    int c;
    while ((c = fgetc(file)) != '\n' && c != EOF) {
        if (buffer == NULL) continue;
        if (length + 1 == capacity) {
            capacity *= 2;
            char* bigger = realloc(buffer, capacity);
            if (bigger == NULL) free(buffer);
            buffer = bigger;
            if (buffer == NULL) continue;
        }
        buffer[length++] = (char)c;
    }
    if (buffer == NULL) return READ_ERROR;

    if (ferror(file) || (c == EOF && length == 0)) {
        free(buffer);
        return ferror(file) ? READ_ERROR : READ_END;
    }
    buffer[length] = '\0';
    *line = buffer;
    return READ_OK;
}

int askLine(const char* prompt, char** line) {
    printf("%s", prompt);
    ReadResult result = readLine(stdin, line);
    if (result == READ_ERROR) printf("Error: Could not read the line!\n");
    return result == READ_OK;
}

int askNumber(const char* prompt, int* number) {
    char* line;
    if (!askLine(prompt, &line)) return 0;

    char* end;
    errno = 0;
    long value = strtol(line, &end, 10);
    int is_number = end != line && errno == 0 && value >= INT_MIN && value <= INT_MAX;
    while (*end == ' ' || *end == '\t' || *end == '\r') end++;
    is_number = is_number && *end == '\0';
    free(line);

    if (!is_number) {
        printf("Invalid input! Please enter a number.\n");
        return 0;
    }
    *number = (int)value;
    return 1;
}

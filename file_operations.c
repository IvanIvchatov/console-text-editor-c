#include "file_operations.h"
#include "input.h"
#include <stdio.h>
#include <stdlib.h>

void saveToFile(const Snapshot* text) {
    char* filename;
    if (!askLine("Enter file name to save: ", &filename)) return;

    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Could not create file %s\n", filename);
        free(filename);
        return;
    }
    for (int i = 0; i < text->total_rows; i++) {
        fprintf(file, "%s\n", text->matrix[i]);
    }

    // A full disk may be noticed only when the file is closed.
    int failed = ferror(file);
    failed = fclose(file) != 0 || failed;
    if (failed) {
        printf("Error: Could not write to %s\n", filename);
    } else {
        printf("Text successfully saved to %s\n", filename);
    }
    free(filename);
}

static int readRows(FILE* file, Snapshot* loaded) {
    char* line;
    ReadResult result;
    while ((result = readLine(file, &line)) == READ_OK) {
        char** matrix = realloc(loaded->matrix, (loaded->total_rows + 1) * sizeof(char*));
        if (matrix == NULL) {
            free(line);
            return 0;
        }
        loaded->matrix = matrix;
        loaded->matrix[loaded->total_rows++] = line;
    }
    if (result == READ_ERROR) return 0;
    return loaded->total_rows > 0 || createEmptyText(loaded);
}

int loadFromFile(Snapshot* text) {
    char* filename;
    if (!askLine("Enter file name to load: ", &filename)) return 0;

    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        free(filename);
        return 0;
    }

    Snapshot loaded = {NULL, 0};
    int success = readRows(file, &loaded);
    fclose(file);
    if (success) {
        freeSnapshot(text);
        *text = loaded;
        printf("Text successfully loaded from %s. Total rows: %d\n", filename, text->total_rows);
    } else {
        freeSnapshot(&loaded);
        printf("Error: Could not read file %s\n", filename);
    }
    free(filename);
    return success;
}

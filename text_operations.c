#include "text_operations.h"
#include "input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Makes the row big enough for the given length. The old row stays valid if there is no memory.
static int resizeRow(char** row, size_t length) {
    char* resized = realloc(*row, length + 1);
    if (resized == NULL) {
        printf("Error: Not enough memory!\n");
        return 0;
    }
    *row = resized;
    return 1;
}

// Asks for a line and a symbol inside it.
static int askPosition(const Snapshot* text, int* row_index, int* sym_index) {
    if (!askNumber("Enter line index (starting from 0): ", row_index)) return 0;
    if (*row_index < 0 || *row_index >= text->total_rows) {
        printf("Error: Invalid line index!\n");
        return 0;
    }

    int length = (int)strlen(text->matrix[*row_index]);
    char prompt[64];
    snprintf(prompt, sizeof(prompt), "Enter symbol index (0 to %d): ", length);
    if (!askNumber(prompt, sym_index)) return 0;
    if (*sym_index < 0 || *sym_index > length) {
        printf("Error: Invalid symbol index!\n");
        return 0;
    }
    return 1;
}

// Asks for a part of a line: its position and the number of symbols.
static int askRange(const Snapshot* text, const char* action, int* row_index, int* sym_index, int* count) {
    if (!askPosition(text, row_index, sym_index)) return 0;

    int available = (int)strlen(text->matrix[*row_index]) - *sym_index;
    char prompt[64];
    snprintf(prompt, sizeof(prompt), "Enter number of characters to %s (0 to %d): ", action, available);
    if (!askNumber(prompt, count)) return 0;
    if (*count < 0 || *count > available) {
        printf("Error: Invalid number of characters!\n");
        return 0;
    }
    return 1;
}

static int copyRange(const char* from, int count, char** clipboard) {
    char* copy = malloc((size_t)count + 1);
    if (copy == NULL) {
        printf("Error: Not enough memory!\n");
        return 0;
    }
    memcpy(copy, from, count);
    copy[count] = '\0';
    free(*clipboard);
    *clipboard = copy;
    return 1;
}

static void removeRange(char* from, int count) {
    memmove(from, from + count, strlen(from + count) + 1);
}

int appendText(Snapshot* text) {
    char* added;
    if (!askLine("Enter text to append: ", &added)) return 0;

    char** row = &text->matrix[text->total_rows - 1];
    size_t old_len = strlen(*row);
    size_t new_len = strlen(added);
    int changed = new_len > 0 && resizeRow(row, old_len + new_len);
    if (changed) memcpy(*row + old_len, added, new_len + 1);
    free(added);
    return changed;
}

void printText(const Snapshot* text) {
    for (int i = 0; i < text->total_rows; i++) {
        printf("%s\n", text->matrix[i]);
    }
}

int startNewLine(Snapshot* text) {
    char* row = calloc(1, 1);
    char** matrix = realloc(text->matrix, (text->total_rows + 1) * sizeof(char*));
    if (matrix != NULL) text->matrix = matrix;
    if (row == NULL || matrix == NULL) {
        free(row);
        printf("Error: Not enough memory!\n");
        return 0;
    }
    text->matrix[text->total_rows++] = row;
    printf("New line is started.\n");
    return 1;
}

int insertWithReplacement(Snapshot* text) {
    int row_index, sym_index;
    char* replacement;
    if (!askPosition(text, &row_index, &sym_index)) return 0;
    if (!askLine("Enter text for replacement: ", &replacement)) return 0;

    char** row = &text->matrix[row_index];
    size_t old_len = strlen(*row);
    size_t new_len = strlen(replacement);
    size_t end = sym_index + new_len;
    int changed = new_len > 0 && (end <= old_len || resizeRow(row, end));
    if (changed) {
        memcpy(*row + sym_index, replacement, new_len);
        if (end > old_len) (*row)[end] = '\0';
        printf("Text successfully replaced in line %d.\n", row_index);
    }
    free(replacement);
    return changed;
}

int deleteText(Snapshot* text) {
    int row_index, sym_index, count;
    if (!askRange(text, "delete", &row_index, &sym_index, &count)) return 0;

    removeRange(text->matrix[row_index] + sym_index, count);
    printf("Text successfully deleted from line %d.\n", row_index);
    return count > 0;
}

void copyText(const Snapshot* text, char** clipboard) {
    int row_index, sym_index, count;
    if (!askRange(text, "copy", &row_index, &sym_index, &count)) return;
    if (!copyRange(text->matrix[row_index] + sym_index, count, clipboard)) return;
    printf("Text copied from line %d: %s\n", row_index, *clipboard);
}

int cutText(Snapshot* text, char** clipboard) {
    int row_index, sym_index, count;
    if (!askRange(text, "cut", &row_index, &sym_index, &count)) return 0;

    char* from = text->matrix[row_index] + sym_index;
    if (!copyRange(from, count, clipboard)) return 0;
    removeRange(from, count);
    printf("Text successfully cut from line %d.\n", row_index);
    return count > 0;
}

int pasteText(Snapshot* text, const char* clipboard) {
    if (clipboard == NULL || clipboard[0] == '\0') {
        printf("Clipboard is empty! Nothing to paste.\n");
        return 0;
    }
    int row_index, sym_index;
    if (!askPosition(text, &row_index, &sym_index)) return 0;

    char** row = &text->matrix[row_index];
    size_t old_len = strlen(*row);
    size_t new_len = strlen(clipboard);
    if (!resizeRow(row, old_len + new_len)) return 0;

    char* to = *row + sym_index;
    memmove(to + new_len, to, old_len - sym_index + 1);
    memcpy(to, clipboard, new_len);
    printf("Text successfully pasted into line %d.\n", row_index);
    return 1;
}

void searchText(const Snapshot* text) {
    char* query;
    if (!askLine("Enter text to search: ", &query)) return;

    printf("\n--- Search Results ---\n");
    int found_any = 0;
    for (int i = 0; i < text->total_rows; i++) {
        if (strstr(text->matrix[i], query) != NULL) {
            printf("[Line %d]: %s\n", i, text->matrix[i]);
            found_any = 1;
        }
    }
    if (!found_any) {
        printf("No matches found for '%s'.\n", query);
    }
    printf("----------------------\n");
    free(query);
}

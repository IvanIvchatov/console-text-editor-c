#include "snapshot.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Snapshot previous_stack[HISTORY_SIZE];
static int previous_top = 0;

static Snapshot future_stack[HISTORY_SIZE];
static int future_top = 0;

int createEmptyText(Snapshot* s) {
    s->total_rows = 0;
    s->matrix = malloc(sizeof(char*));
    if (s->matrix == NULL) return 0;
    s->matrix[0] = calloc(1, 1);
    if (s->matrix[0] == NULL) {
        freeSnapshot(s);
        return 0;
    }
    s->total_rows = 1;
    return 1;
}

int copySnapshot(const Snapshot* source, Snapshot* copy) {
    copy->total_rows = 0;
    copy->matrix = malloc(source->total_rows * sizeof(char*));
    if (copy->matrix == NULL) return 0;

    for (int i = 0; i < source->total_rows; i++) {
        size_t size = strlen(source->matrix[i]) + 1;
        copy->matrix[i] = malloc(size);
        if (copy->matrix[i] == NULL) {
            freeSnapshot(copy);  // total_rows counts only the rows copied so far
            return 0;
        }
        memcpy(copy->matrix[i], source->matrix[i], size);
        copy->total_rows++;
    }
    return 1;
}

void freeSnapshot(Snapshot* s) {
    for (int i = 0; i < s->total_rows; i++) {
        free(s->matrix[i]);
    }
    free(s->matrix);
    s->total_rows = 0;
    s->matrix = NULL;
}

// Puts the snapshot on the stack, a full stack loses its oldest one.
static void push(Snapshot* stack, int* top, Snapshot s) {
    if (*top == HISTORY_SIZE) {
        freeSnapshot(&stack[0]);
        for (int i = 0; i < HISTORY_SIZE - 1; i++) {
            stack[i] = stack[i + 1];
        }
        (*top)--;
    }
    stack[(*top)++] = s;
}

static void clearStack(Snapshot* stack, int* top) {
    for (int i = 0; i < *top; i++) {
        freeSnapshot(&stack[i]);
    }
    *top = 0;
}

void rememberPrevious(Snapshot before) {
    push(previous_stack, &previous_top, before);
    clearStack(future_stack, &future_top);
}

// Undo and redo only move the text between the stacks, so they need no new memory.
void previousCommand(Snapshot* text) {
    if (previous_top == 0) {
        printf("Error: No previous command found.\n");
        return;
    }
    push(future_stack, &future_top, *text);
    *text = previous_stack[--previous_top];
    printf("Undo done.\n");
}

void futureCommand(Snapshot* text) {
    if (future_top == 0) {
        printf("Error: No future command found.\n");
        return;
    }
    push(previous_stack, &previous_top, *text);
    *text = future_stack[--future_top];
    printf("Redo done.\n");
}

void clearHistory(void) {
    clearStack(previous_stack, &previous_top);
    clearStack(future_stack, &future_top);
}

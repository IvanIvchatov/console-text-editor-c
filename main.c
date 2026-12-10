#include <stdio.h>
#include <stdlib.h>

#include "file_operations.h"
#include "input.h"
#include "snapshot.h"
#include "text_operations.h"

enum {
    APPEND = 1,
    NEW_LINE,
    SAVE,
    LOAD,
    PRINT,
    INSERT,
    SEARCH,
    DELETE_TEXT,
    COPY,
    CUT,
    PASTE,
    UNDO,
    REDO,
    EXIT
};

static void printMenu(void) {
    printf("\n--- TEXT EDITOR MENU ---\n");
    printf("1. Append text to the end\n");
    printf("2. Start a new line\n");
    printf("3. Save text to file\n");
    printf("4. Load text from file\n");
    printf("5. Print current text\n");
    printf("6. Insert text by index\n");
    printf("7. Search text\n");
    printf("8. Delete text\n");
    printf("9. Copy text\n");
    printf("10. Cut text\n");
    printf("11. Paste text\n");
    printf("12. Undo\n");
    printf("13. Redo\n");
    printf("14. Exit\n");
}

static int edit(int command, Snapshot* text, char** clipboard) {
    switch (command) {
    case APPEND:      return appendText(text);
    case NEW_LINE:    return startNewLine(text);
    case LOAD:        return loadFromFile(text);
    case INSERT:      return insertWithReplacement(text);
    case DELETE_TEXT: return deleteText(text);
    case CUT:         return cutText(text, clipboard);
    case PASTE:       return pasteText(text, *clipboard);
    }
    return 0;
}

// Only a command that has changed the text goes to the undo history.
static void editWithHistory(int command, Snapshot* text, char** clipboard) {
    Snapshot before;
    if (!copySnapshot(text, &before)) {
        printf("Error: Not enough memory!\n");
        return;
    }
    if (edit(command, text, clipboard)) {
        rememberPrevious(before);
    } else {
        freeSnapshot(&before);
    }
}

static void runEditor(Snapshot* text) {
    char* clipboard = NULL;
    int command = 0;

    while (command != EXIT) {
        printMenu();
        if (!askNumber("Choose the command: ", &command)) {
            if (feof(stdin) || ferror(stdin)) break;
            continue;
        }

        switch (command) {
        case APPEND:
        case NEW_LINE:
        case LOAD:
        case INSERT:
        case DELETE_TEXT:
        case CUT:
        case PASTE:
            editWithHistory(command, text, &clipboard);
            break;
        case SAVE:
            saveToFile(text);
            break;
        case PRINT:
            printText(text);
            break;
        case SEARCH:
            searchText(text);
            break;
        case COPY:
            copyText(text, &clipboard);
            break;
        case UNDO:
            previousCommand(text);
            break;
        case REDO:
            futureCommand(text);
            break;
        case EXIT:
            break;
        default:
            printf("Unknown command! Please choose between 1 and 14.\n");
            break;
        }
    }
    free(clipboard);
}

int main(void) {
    Snapshot text;
    if (!createEmptyText(&text)) {
        printf("Error: Not enough memory!\n");
        return 1;
    }
    runEditor(&text);
    freeSnapshot(&text);
    clearHistory();
    return 0;
}

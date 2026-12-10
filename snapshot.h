#ifndef SNAPSHOT_H
#define SNAPSHOT_H

#define HISTORY_SIZE 3

typedef struct {
    char** matrix;
    int total_rows;
} Snapshot;

// Both return 1 on success and 0 if there is not enough memory.
int createEmptyText(Snapshot* s);
int copySnapshot(const Snapshot* source, Snapshot* copy);
void freeSnapshot(Snapshot* s);

// Remembers the text as it was before an edit. Takes ownership of the snapshot.
void rememberPrevious(Snapshot before);
void previousCommand(Snapshot* text);
void futureCommand(Snapshot* text);
void clearHistory(void);

#endif

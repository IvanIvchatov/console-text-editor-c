#ifndef TEXT_OPERATIONS_H
#define TEXT_OPERATIONS_H

#include "snapshot.h"

void printText(const Snapshot* text);
void searchText(const Snapshot* text);
void copyText(const Snapshot* text, char** clipboard);

// These return 1 if the text has changed. After an error the text stays as it was.
int appendText(Snapshot* text);
int startNewLine(Snapshot* text);
int insertWithReplacement(Snapshot* text);
int deleteText(Snapshot* text);
int cutText(Snapshot* text, char** clipboard);
int pasteText(Snapshot* text, const char* clipboard);

#endif

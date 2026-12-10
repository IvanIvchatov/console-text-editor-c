#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H

#include "snapshot.h"

void saveToFile(const Snapshot* text);

// Returns 1 if the text was replaced. After an error the text stays as it was.
int loadFromFile(Snapshot* text);

#endif

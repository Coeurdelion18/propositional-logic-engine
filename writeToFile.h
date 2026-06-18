#ifndef WRITE_TO_FILE_H
#define WRITE_TO_FILE_H

#include "infix.h"
#include <stdio.h>

#define MAX_ATOMS 1000

typedef struct {
    char name[16];
    int id;
} Atom;

extern Atom atomList[MAX_ATOMS];
extern int atomCount;

int getAtomID(const char* name);
void writeToFile(struct BinaryTreeNode* root, const char* filename);

#endif

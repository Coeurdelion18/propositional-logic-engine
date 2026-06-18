#ifndef READ_CNF_FILE_H
#define READ_CNF_FILE_H

#include "infix.h"  // or binaryTreeString.h, wherever BinaryTreeNode is defined

#define MAX_ATOMS 1000

extern char idToName[MAX_ATOMS + 1][16];

struct BinaryTreeNode* readFromFile(const char* filename);

#endif

#ifndef PREFIX_TO_TREE_H
#define PREFIX_TO_TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "infix.h"

struct BinaryTreeNode* buildTree(char **tokens, int *index, int count);
struct BinaryTreeNode* parsePrefixTreeFromString(char *input);
void printTree(struct BinaryTreeNode *root, int depth);
void freeTree(struct BinaryTreeNode *root);

#endif

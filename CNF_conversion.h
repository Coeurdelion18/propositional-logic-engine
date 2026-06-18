#ifndef CNF_CONVERSION_H
#define CNF_CONVERSION_H

#include "infix.h"

struct BinaryTreeNode* DISTR(struct BinaryTreeNode* n1, struct BinaryTreeNode* n2);
struct BinaryTreeNode* IMPL_FREE(struct BinaryTreeNode* root);
struct BinaryTreeNode* NNF(struct BinaryTreeNode* root);
struct BinaryTreeNode* CNF(struct BinaryTreeNode* root);

#endif

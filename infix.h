#ifndef INFIX_H
#define INFIX_H

/**
 * @brief The most important structure, defining the nodes of the parse tree.
 */
struct BinaryTreeNode {
    char value[16];
    struct BinaryTreeNode *left;
    struct BinaryTreeNode *right;
};

struct BinaryTreeNode* createNode(const char* value);
int isOperator(const char* s);
void printInfix(struct BinaryTreeNode* root);
int height(struct BinaryTreeNode* root);

#endif

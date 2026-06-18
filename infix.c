/**
 * @file infix.c
 * @brief This file contains basic code which allows us to create and use nodes of the parse tree. 
 * Given a parse tree, we can also convert it into a parenthesized string representation.
 * 
 *
 * This program contains functions to take the root of a binary parse tree as input,
 * and convert it to CNF. 
 * 
 * Corresponds to questions 3 & 4 of the assignment.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "infix.h"


/**
 * @brief Function to create a new node in the parse tree.
 *
 * @param value A string containing the object (atom name/operator) which is present in the node.
 * @return Pointer to the newly created node of the parse tree.
 */
struct BinaryTreeNode* createNode(const char* value) {
    struct BinaryTreeNode* newNode = (struct BinaryTreeNode*)malloc(sizeof(struct BinaryTreeNode));
    if (!newNode) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    strcpy(newNode->value, value);
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

/**
 * @brief Checks if a given string is an operator. This is a subroutine used while printing the expression.
 *
 * @param s A string corresponding to the object inside the node.
 * @return An integer—1 is the input is an operator, 0 otherwise.
 */int isOperator(const char* s) {
    // Must check the FIRST CHARACTER, AND ensure it's a single-character operator
    return (
        (strlen(s) == 1) &&
        (s[0] == '~' || s[0] == '+' || s[0] == '*' || s[0] == '>')
    );
}

/**
 * @brief Function to traverse the parse tree and print the infix expression
 * Corresponds to Task 3 of the assignment.
 * @param root Pointer to the root node of the parse tree.
 * @return Void, but it prints the formula in infix notation.
 */
void printInfix(struct BinaryTreeNode* root) {
    if (root == NULL) {
        return;
    }

    if (isOperator(root->value)) {
        printf("(");
    }

    printInfix(root->left);
    printf("%s", root->value);
    printInfix(root->right);

    if (isOperator(root->value)) {
        printf(")");
    }
}

/**
 * @brief Computes the height of the parse tree.
 * Corresponds to Task 4 of the assignment.
 * 
 *
 * @param root Pointer to the root node of the parse tree.
 * @return An integer corresponding to the height of the parse tree.
 */
int height(struct BinaryTreeNode* root) {
    if (root == NULL) {
        return 0;
    }
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

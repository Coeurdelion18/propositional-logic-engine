/**
 * @file prefixToTree.c
 * @brief Builds a rooted binary parse tree from a prefix propositional logic expression.
 *
 * This file provides functions to:
 *   - Build a binary parse tree from an array of prefix tokens.
 *   - Print the tree in an indented format.
 *   - Free the tree from memory.
 *   - Parse a prefix expression string directly into a tree.
 *
 * Supported operators:
 *   - ~ : NOT (unary)
 *   - * : AND (binary)
 *   - + : OR (binary)
 *   - > : IMPLIES (binary)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "infix.h"
#include "infixToPrefix.h"

/**
 * @brief Recursively builds a binary parse tree from prefix tokens.
 *
 * @param tokens Array of string tokens representing the prefix expression.
 * @param index Pointer to current index in the token array.
 * @param count Total number of tokens.
 * @return Pointer to the root node of the parse tree.
 */
struct BinaryTreeNode* buildTree(char **tokens, int *index, int count) {
    if (*index >= count)
        return NULL;

    char *token = tokens[(*index)++];
    struct BinaryTreeNode *root = createNode(token);

    if (strcmp(token, "~") == 0) {
        root->right = buildTree(tokens, index, count);
    } else if (strcmp(token, "+") == 0 || strcmp(token, "*") == 0 || strcmp(token, ">") == 0) {
        root->left = buildTree(tokens, index, count);
        root->right = buildTree(tokens, index, count);
    }

    return root;
}

/**
 * @brief Prints the binary parse tree in a simple indented format.
 *
 * Each level of depth in the tree is indented by two spaces.
 *
 * @param root Pointer to the root node of the tree.
 * @param depth Current depth level (used for indentation).
 */
void printTree(struct BinaryTreeNode *root, int depth) {
    if (!root) return;
    for (int i = 0; i < depth; i++)
        printf("  ");
    printf("%s\n", root->value);
    printTree(root->left, depth + 1);
    printTree(root->right, depth + 1);
}

/**
 * @brief Frees the memory used by the binary parse tree.
 *
 * This function recursively frees all nodes in the tree.
 *
 * @param root Pointer to the root node of the tree.
 */
void freeTree(struct BinaryTreeNode *root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

/**
 * @brief Parses a space-separated prefix expression string into a binary parse tree.
 *
 * This function tokenizes the input string internally and calls buildTree()
 * to construct the tree.
 *
 * @param input Null-terminated string containing the prefix expression.
 * @return Pointer to the root node of the constructed parse tree.
 */
struct BinaryTreeNode* parsePrefixTreeFromString(char *input) {
    /* Tokenize internally */
    int capacity = 16;
    char **tokens = malloc(capacity * sizeof(char*));
    if (!tokens) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    int count = 0;
    char *token = strtok(input, " ");
    while (token != NULL) {
        if (count >= capacity) {
            capacity *= 2;
            tokens = realloc(tokens, capacity * sizeof(char*));
            if (!tokens) {
                fprintf(stderr, "Memory allocation failed\n");
                exit(1);
            }
        }
        tokens[count++] = token;
        token = strtok(NULL, " ");
    }

    int index = 0;
    struct BinaryTreeNode *root = buildTree(tokens, &index, count);
    free(tokens);
    return root;
}

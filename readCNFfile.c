/**
 * @file readCNFfile.c
 * @brief Reads a CNF formula from a file and constructs a binary tree representation.
 *
 * This file provides the function readFromFile(), which reads a CNF file in DIMACS
 * format and constructs a BinaryTreeNode tree representing the formula.
 * It supports clauses connected by conjunctions (*) and disjunctions (+), and negations (~).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "infix.h"
#include "writeToFile.h"

#define MAX_ATOMS 1000  /**< Maximum number of distinct atoms in the formula */

/** @brief Mapping from integer literal IDs to atom names */
char idToName[MAX_ATOMS + 1][16];

/**
 * @brief Reads a CNF formula from a file and constructs a binary tree.
 *
 * This function parses a CNF file in DIMACS format. Each clause is converted into a
 * disjunction (+) of literals, and multiple clauses are combined with conjunction (*).
 * Negated literals are prefixed with the negation operator (~). Atom IDs are converted
 * into string names ("x1", "x2", ...).
 *
 * @param filename Path to the CNF file to read.
 * @return Pointer to the root of the binary tree representing the formula.
 */
struct BinaryTreeNode* readFromFile(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "Cannot open file %s\n", filename);
        exit(1);
    }

    /* Initialize the id-to-name mapping */
    for (int i = 0; i <= MAX_ATOMS; i++) idToName[i][0] = '\0';

    char line[1024];
    struct BinaryTreeNode* root = NULL;

    /* Read each line of the CNF file */
    while (fgets(line, sizeof(line), fp)) {
        /* Skip comment lines and problem definition lines */
        if (line[0] == 'c') continue;
        if (line[0] == 'p') continue;

        char* tok = strtok(line, " \t\r\n");

        struct BinaryTreeNode* clauseRoot = NULL;

        /* Process each literal in the clause */
        while (tok) {
            int lit = atoi(tok);
            if (lit == 0) break;  /* 0 terminates a clause */

            int id = abs(lit);
            if (idToName[id][0] == '\0') sprintf(idToName[id], "x%d", id);

            struct BinaryTreeNode* litNode = createNode(idToName[id]);

            /* If literal is negative, wrap it in a negation node (~) */
            if (lit < 0) {
                struct BinaryTreeNode* negNode = createNode("~");
                negNode->right = litNode;
                litNode = negNode;
            }

            /* Combine literals into disjunctions (+) */
            if (!clauseRoot) clauseRoot = litNode;
            else {
                struct BinaryTreeNode* plusNode = createNode("+");
                plusNode->left = clauseRoot;
                plusNode->right = litNode;
                clauseRoot = plusNode;
            }

            tok = strtok(NULL, " \t\r\n");
        }

        if (!clauseRoot) continue;

        /* Combine clauses into conjunctions (*) */
        if (!root) root = clauseRoot;
        else {
            struct BinaryTreeNode* andNode = createNode("*");
            andNode->left = root;
            andNode->right = clauseRoot;
            root = andNode;
        }
    }

    fclose(fp);
    return root;
}

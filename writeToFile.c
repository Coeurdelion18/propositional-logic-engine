/**
 * @file writeToFile.c
 * @brief Writes a binary tree representation of a CNF formula to a DIMACS CNF file.
 *
 * This file provides functions to convert a BinaryTreeNode representation of a CNF
 * formula into a standard DIMACS CNF file. It handles literals, negations (~),
 * disjunctions (+), and conjunctions (*).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "infix.h"

#define MAX_ATOMS 1000  /**< Maximum number of distinct atoms in the formula */

/** @brief Structure representing an atom with a name and unique ID */
typedef struct {
    char name[16];  /**< Atom name */
    int id;         /**< Unique integer ID for the atom */
} Atom;

/** @brief List of atoms seen so far (used internally) */
static Atom atomList[MAX_ATOMS];

/** @brief Number of atoms currently in the list */
static int atomCount = 0;

/**
 * @brief Gets the unique ID for an atom, adding it if necessary.
 *
 * This function searches the internal atomList for a given atom name. If the atom
 * is already present, its ID is returned. Otherwise, a new ID is assigned and
 * added to the list.
 *
 * @param name Name of the atom
 * @return int Unique integer ID of the atom
 */
static int getAtomID(const char* name) {
    for (int i = 0; i < atomCount; i++)
        if (strcmp(atomList[i].name, name) == 0)
            return atomList[i].id;

    atomList[atomCount].id = atomCount + 1;
    strcpy(atomList[atomCount].name, name);
    atomCount++;
    return atomCount;
}

/**
 * @brief Writes a single clause (disjunction) to the file.
 *
 * Recursively traverses a clause tree (connected with + nodes) and writes each
 * literal to the output file. Negated literals (~) are written with a preceding
 * minus sign.
 *
 * @param fp File pointer to write to
 * @param root Root node of the clause tree
 */
static void writeClause(FILE* fp, struct BinaryTreeNode* root) {
    if (!root) return;

    if (strcmp(root->value, "+") == 0) {
        writeClause(fp, root->left);
        writeClause(fp, root->right);
        return;
    }

    if (strcmp(root->value, "~") == 0 && root->right) {
        int id = getAtomID(root->right->value);
        fprintf(fp, "-%d ", id);
        return;
    }

    if (!root->left && !root->right) {
        int id = getAtomID(root->value);
        fprintf(fp, "%d ", id);
    }
}

/**
 * @brief Counts the number of top-level clauses in the formula.
 *
 * Recursively counts the clauses separated by conjunction (*) nodes.
 *
 * @param root Root node of the formula tree
 * @return int Number of top-level clauses
 */
static int countClauses(struct BinaryTreeNode* root) {
    if (!root) return 0;
    if (strcmp(root->value, "*") == 0)
        return countClauses(root->left) + countClauses(root->right);
    return 1;
}

/**
 * @brief Writes the CNF formula to a DIMACS CNF file.
 *
 * This is the main public function. It writes the CNF formula represented by a
 * BinaryTreeNode tree to a file in DIMACS CNF format. Clauses are separated by 0,
 * and the header line specifies the maximum number of atoms and number of clauses.
 *
 * @param root Root node of the CNF formula tree
 * @param filename Name of the output file
 */
void writeToFile(struct BinaryTreeNode* root, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        fprintf(stderr, "Cannot open file %s\n", filename);
        exit(1);
    }

    atomCount = 0;
    int numClauses = countClauses(root);
    fprintf(fp, "p cnf %d %d\n", MAX_ATOMS, numClauses);

    if (strcmp(root->value, "*") == 0) {
        struct BinaryTreeNode* stack[1000];
        int top = 0;
        stack[top++] = root;

        while (top > 0) {
            struct BinaryTreeNode* node = stack[--top];
            if (strcmp(node->value, "*") == 0) {
                stack[top++] = node->right;
                stack[top++] = node->left;
            } else {
                writeClause(fp, node);
                fprintf(fp, "0\n");
            }
        }
    } else {
        writeClause(fp, root);
        fprintf(fp, "0\n");
    }

    fclose(fp);
}

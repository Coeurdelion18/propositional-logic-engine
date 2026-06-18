/**
 * @file validCNF.c
 * @brief This file contains the code to check the validity of any formula given as a CNF.
 *
 * This program contains functions to take the root of a binary parse tree as input, and checks the validity of the formula.
 * Corresponds to task 7 of the assignment.
 */

#include <stdbool.h>
#include <string.h>
#include "infix.h"

//We define the maximum number of atoms to be 1000. This number is arbitrary, and can be increased.
#define MAX_ATOMS 1000

//The Atom struct allows us to store the names of the atoms, and also makes it easy to enumerate all the atoms in the formula
typedef struct {
    char name[16];
} Atom;

//cnfAtomList keeps track of all the atoms present in the formula.
static Atom cnfAtomList[MAX_ATOMS];
static int cnfAtomCount = 0;
static int validClauseCount = 0;
static int invalidClauseCount = 0;

/**
 * @brief Finds the index of an atom within cnfAtomList[], given the name.
 *
 * @param name The string containing the name of the atom.
 * @return The index of the atom in the cnfAtomList[] array.
 */
static int getAtomIndex(const char* name) {
    for (int i = 0; i < cnfAtomCount; i++)
        if (strcmp(cnfAtomList[i].name, name) == 0)
            return i;

    strcpy(cnfAtomList[cnfAtomCount].name, name);
    return cnfAtomCount++;
}

/**
 * @brief This function tracks all the literals in the formula and stores them as either pure atoms or negations.
 *
 * 
 *
 * @param root Pointer to the root node of the parse tree which contains the CNF formula.
 * @param positive An array which will store the pure atoms of the formula which have no negations.
 * @param negative An array which will store the literals which are negations.
 * @return Void, but it updates the arrays positive[] and negative[], which store the atoms and the negations respectively
 */
// Collect literals from a clause
static void collectLiterals(struct BinaryTreeNode* root, bool positive[], bool negative[]) {
    if (!root) return;

    if (strcmp(root->value, "+") == 0) {
        collectLiterals(root->left, positive, negative);
        collectLiterals(root->right, positive, negative);
    } 
    
    else if (strcmp(root->value, "~") == 0) {
        if (root->right && !root->right->left && !root->right->right) {
            int idx = getAtomIndex(root->right->value);
            negative[idx] = true;
        }
    } 
    
    else {
        if (!root->left && !root->right) {
            int idx = getAtomIndex(root->value);
            positive[idx] = true;
        }
    }
}

/**
 * @brief Checks if a parse tree containing a CNF is a tautology. It makes use of the collectLiterals routine and
 * checks the clause for atom-negation pairs.
 * @param root Pointer to the root node of the subtree, corresponding to one clause in the CNF formula.
 * 
 * @return A boolean value -> True if the clause is a tautology, false otherwise.
 */
static bool isTautology(struct BinaryTreeNode* root) {
    bool positive[MAX_ATOMS] = {false};
    bool negative[MAX_ATOMS] = {false};
    collectLiterals(root, positive, negative);

    for (int i = 0; i < cnfAtomCount; i++)
        if (positive[i] && negative[i])
            return true;

    return false;
}

/**
 * @brief Checks whether or not the CNF is valid or not. It checks each clause of the CNF using the isTautology() routine.
 *
 * 
 *
 * @param root Pointer to the root node of the parse tree which contains the CNF formula.
 */
bool isValidCNF(struct BinaryTreeNode* root) {
    if (!root) return true;

    //If there is more than one clause in the CNF, it returns the boolean AND of the validity of each individual clause
    if (strcmp(root->value, "*") == 0) {
        bool leftValid = isValidCNF(root->left);
        bool rightValid = isValidCNF(root->right);
        return leftValid && rightValid;
    }

    // Leaf clause
    bool tautology = isTautology(root);
    if (tautology)
        validClauseCount++;
    else
        invalidClauseCount++;
    
    return tautology;
}

/**
 * @brief Returns the number of valid clauses counted so far.
 */
int getValidClauseCount() {
    return validClauseCount;
}

/**
 * @brief Returns the number of invalid clauses counted so far.
 */
int getInvalidClauseCount() {
    return invalidClauseCount;
}

/**
 * @brief Resets all the global variables so that a new CNF formula can be evaluated.
 */
void resetCNFState(void) {
    validClauseCount = 0;
    invalidClauseCount = 0;
    cnfAtomCount = 0;
}

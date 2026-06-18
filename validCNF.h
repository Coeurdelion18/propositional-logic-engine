#ifndef VALIDCNF_H
#define VALIDCNF_H

#include <stdbool.h>
#include "infix.h"

#define MAX_ATOMS 1000

/** 
 * @brief Atom structure for CNF validation
 * */
typedef struct {
    char name[16];
} AtomCNF;

extern AtomCNF cnfAtomList[MAX_ATOMS];
extern int cnfAtomCount;

// Map atom name to index
int getAtomIndex(const char* name);

// Collect literals from a clause (disjunction)
void collectLiterals(struct BinaryTreeNode* root, bool positive[], bool negative[]);

// Returns true if the clause contains p and ~p
bool isTautology(struct BinaryTreeNode* root);

// Check if a formula is a valid CNF (AND of clauses)
bool isValidCNF(struct BinaryTreeNode* root);

int getValidClauseCount();
int getInvalidClauseCount();
void resetCNFState(void);
#endif

#ifndef EVALUATE_FORMULA_H
#define EVALUATE_FORMULA_H

#include "infix.h"
#include <string.h>
#include <stdbool.h>

// Hash Node Structure
typedef struct HashNode {
    char name[16];  
    int value;      
    struct HashNode* next;
} HashNode;

// HashMap Structure
typedef struct {
    int size;
    HashNode** truthvalues;
} HashMap;

// Function to evaluate truth value of a formula
int evaluateFormula(struct BinaryTreeNode* root, HashMap* truthMap);
void generateTruthTable(struct BinaryTreeNode* root, const char* formulaStr);
#endif

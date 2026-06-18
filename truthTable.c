/**
 * @file truthTable.c
 * @brief Evaluates a propositional logic formula and generates its truth table.
 *
 * This file provides functions to recursively evaluate the truth value of a formula
 * represented as a BinaryTreeNode. The formula may contain atoms, negation (~),
 * conjunction (*), disjunction (+), and implication (>). A hash map stores the
 * truth values of atomic propositions. It also includes a function to generate
 * and print the complete truth table for a given formula.
 */

#include "validCNF.h"
#include "infix.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h> // For malloc, realloc, free

#define MAX_ROWS 50  // Maximum no of rows of Truth Table to be printed 
#define FILENAME "truthtable.txt"

// Data Structures 

/**
 * @struct HashNode
 * @brief Node of a hash map storing atom truth values.
 */
typedef struct HashNode {
    char name[16];          // Atom 
    int value;              // Truth value assignment - 0 or 1
    struct HashNode* next;  // Next node pointer
} HashNode;

/**
 * @struct HashMap
 * @brief Hash map storing truth values of atoms.
 */
typedef struct {
    int size;               // No of entries
    HashNode** truthvalues; // Array of Hashnodes
} HashMap;


unsigned int hash(const char* name, int mapSize);



/**
 * @brief Evaluates the truth value of a propositional logic formula.
 *
 * Recursively traverses the binary tree representation of a formula and evaluates
 * its truth value according to the provided atom truth map. Supports negation (~),
 * conjunction (*), disjunction (+), and implication (>). Atomic propositions are
 * looked up in the hash map.
 *
 * @param root Pointer to the root of the formula's binary tree.
 * @param truthMap Pointer to a HashMap containing atom truth values.
 * @return int The evaluated truth value of the formula (0 = false, 1 = true).
 */
int evaluateFormula(struct BinaryTreeNode* root, HashMap* truthMap) {
    if (root == NULL) return 0;

    if (!isOperator(root->value)) { 

        unsigned int idx = hash(root->value , truthMap->size);

        HashNode* current = truthMap->truthvalues[idx];
        while(current!=NULL){
            if(strcmp(root->value , current->name) == 0){
                return current->value;  // Found
            }

            current = current->next;
        }

        return 0; // If not found

    }

    if (strcmp(root->value, "~") == 0)
        return !evaluateFormula(root->right, truthMap);

    int left_tree = evaluateFormula(root->left, truthMap);
    int right_tree = evaluateFormula(root->right, truthMap);

    if (strcmp(root->value, "*") == 0) return (left_tree && right_tree);
    if (strcmp(root->value, "+") == 0) return (left_tree || right_tree);
    if (strcmp(root->value, ">") == 0) return (!left_tree || right_tree);

    return 0; // Should not be reached for a valid formula
}


// New Functionality: HashMap Utilities and Truth Table Generation

/**
 * @brief Simple hash function for atom names.
 */
unsigned int hash(const char* name, int mapSize) {
    unsigned long hash = 5381;
    int c;
    while ((c = *name++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    return hash % mapSize;
}

/**
 * @brief Creates and initializes a new HashMap.
 */
HashMap* createHashMap(int size) {
    HashMap* map = (HashMap*)malloc(sizeof(HashMap));
    map->size = size;
    map->truthvalues = (HashNode**)calloc(size, sizeof(HashNode*));
    return map;
}

/**
 * @brief Inserts a key-value pair into the HashMap.
 */
void insertValue(HashMap* map, const char* name, int value) {
    unsigned int index = hash(name, map->size);
    HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));
    strcpy(newNode->name, name);
    newNode->value = value;
    newNode->next = map->truthvalues[index];
    map->truthvalues[index] = newNode;
}

/**
 * @brief Frees all memory associated with a HashMap.
 */
void freeHashMap(HashMap* map) {
    if (!map) return;
    for (int i = 0; i < map->size; i++) {
        HashNode* current = map->truthvalues[i];
        while (current != NULL) {
            HashNode* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(map->truthvalues);
    free(map);
}

/**
 * @brief Recursively finds all unique atoms in the formula tree using dynamic arrays.
 */
void findUniqueAtoms(struct BinaryTreeNode* root, char*** atoms, int* count, int* capacity) {
    if (root == NULL) return;

    if (!isOperator(root->value)) {
        int found = 0;
        for (int i = 0; i < *count; i++) {
            if (strcmp((*atoms)[i], root->value) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            if (*count >= *capacity) {
                *capacity *= 2;
                *atoms = (char**)realloc(*atoms, *capacity * sizeof(char*));
                if (*atoms == NULL) {
                    perror("Error: Failed to reallocate memory for atoms array");
                    exit(EXIT_FAILURE);
                }
            }
            (*atoms)[*count] = (char*)malloc(16 * sizeof(char));
            if ((*atoms)[*count] == NULL) {
                 perror("Error: Failed to allocate memory for atom name");
                 exit(EXIT_FAILURE);
            }
            strcpy((*atoms)[*count], root->value);
            (*count)++;
        }
    }

    findUniqueAtoms(root->left, atoms, count, capacity);
    findUniqueAtoms(root->right, atoms, count, capacity);
}

/**
 * @brief Generates and prints the truth table for a formula with any number of variables.
 * @param root A pointer to the root of the formula's parse tree.
 * @param formulaStr A string, either containing the name of the formula or the formula itself. This does not affect the logic.
 */
void generateTruthTable(struct BinaryTreeNode* root, const char* formulaStr) {
    int atomCount = 0;
    int atomCapacity = 8;
    char** uniqueAtoms = (char**)malloc(atomCapacity * sizeof(char*));
    if (uniqueAtoms == NULL) {
        perror("Error: Failed to initialize memory for unique atoms");
        return;
    }

    findUniqueAtoms(root, &uniqueAtoms, &atomCount, &atomCapacity);

    if (atomCount == 0) {
        printf("The formula contains no variables.\n");
        free(uniqueAtoms);
        return;
    }

    // Total rows
    long long numRows = 1LL << atomCount;

    // Decide if file writing is needed
    FILE* file = NULL;
    int writeToFile = (numRows > MAX_ROWS);
    if (writeToFile) {
        file = fopen(FILENAME, "w");
        if (file == NULL) {
            printf("File couldn't be created\n");
            for (int i = 0; i < atomCount; i++) free(uniqueAtoms[i]);
            free(uniqueAtoms);
            return;
        }
    }

    // Header
    printf("\n--- Truth Table for: %s ---\n", formulaStr);
    if (writeToFile) fprintf(file, "\n--- Truth Table for: %s ---\n", formulaStr);

    for (int i = 0; i < atomCount; i++) {
        printf("%s\t", uniqueAtoms[i]);
        if (writeToFile) fprintf(file, "%s\t", uniqueAtoms[i]);
    }
    printf("| Result\n");
    if (writeToFile) fprintf(file, "| Result\n");

    for (int i = 0; i < atomCount; i++) {
        printf("-----\t");
        if (writeToFile) fprintf(file, "-----\t");
    }
    printf("-------\n");
    if (writeToFile) fprintf(file, "-------\n");

    // Iterate through rows
    for (long long i = 0; i < numRows; i++) {
        HashMap* truthMap = createHashMap(atomCount);

        // Assign values
        for (int j = 0; j < atomCount; j++) {
            int value = (i >> (atomCount - 1 - j)) & 1;
            insertValue(truthMap, uniqueAtoms[j], value);

            if (!writeToFile || i < MAX_ROWS) printf("%d\t", value);
            if (writeToFile) fprintf(file, "%d\t", value);
        }

        int result = evaluateFormula(root, truthMap);

        if (!writeToFile || i < MAX_ROWS) printf("| %d\n", result);
        if (writeToFile) fprintf(file, "| %d\n", result);

        freeHashMap(truthMap);
    }
    printf("\n");

    // If written to file, notify user
    if (writeToFile) {
        fclose(file);
        printf("Truth table too large; full table written to '%s'\n", FILENAME);
    }

    // Cleanup
    for (int i = 0; i < atomCount; i++) free(uniqueAtoms[i]);
    free(uniqueAtoms);
}

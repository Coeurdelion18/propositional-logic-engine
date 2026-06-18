/**
 * @file tests.c
 * @brief Contains the main function to implement all of the functions from other files.
 *
 */

//Test formulae - (((A + B + C) * (D > ~E)) > ((F * G) + (H * I) + (J * K))) > (((L > M) + ~(N + O + P)) * ((Q * R) + (S * ~T)))
// ((~A * (B + C) * (D > ~E)) > ((F * G) + (~(H + I)) + J))

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CNF_conversion.h"   
#include "readCNFfile.h"
#include "writeToFile.h"
#include "validCNF.h"
#include "infixToPrefix.h"
#include "prefixToTree.h"
#include "truthTable.h"
#include <time.h>

// Helper to create a simple HashMap for testing
HashMap* createTestHashMap(int n, char names[][16], int values[]) {
    HashMap* map = malloc(sizeof(HashMap));
    map->size = n;
    map->truthvalues = malloc(n * sizeof(HashNode*));

    for (int i = 0; i < n; i++) {
        HashNode* node = malloc(sizeof(HashNode));
        strcpy(node->name, names[i]);
        node->value = values[i];
        node->next = NULL;
        map->truthvalues[i] = node;
    }
    return map;
}

int main() {

    //Read a formula, convert it to prefix - Task 1
    printf("Input a formula in infix form: ");
    char input[500];
    readInput(input, sizeof(input));
    char output[500];
    infixToPrefix(input, output);
    printf("Output: %s \n", output);

    //Build a parse tree from there - Task 2
    struct BinaryTreeNode* root = parsePrefixTreeFromString(output);

    //Task 3 - Print the parse tree in infix form
    printInfix(root);

    //Task 4 - Height of the parse tree
    printf("\nThe height of the parse tree is: %d\n", height(root));
    printf("Converting to CNF\n");

    //Task 6 - Conversion to CNF
    
    struct BinaryTreeNode* CNFroot = CNF(root);
    
    printf("The CNF form is: ");
    printInfix(CNFroot);
    

    //Task 7 - CNF validity check
    printf("Is the CNF valid? %s \n", isValidCNF(CNFroot) ? "Yes" : "No");
    resetCNFState();
    printf("Now, we write the CNF form to a .CNF file");
    // writeToFile(CNFroot, "cnf_formula");

    //Task 5 - Truth Table
    clock_t start_cpu = clock();
    generateTruthTable(CNFroot, "A");
    clock_t end_cpu = clock();
    double cpu_time_used = ((double) (end_cpu - start_cpu)) / CLOCKS_PER_SEC;
    printf("\nTruth table took %f seconds of CPU time.\n", cpu_time_used);

    //Reading from a CNF file
    char* filename = "sat-2002-beta\\generated\\gen-3\\gen-3.1\\glassy-v300-s828186547.cnf";
    //char* filename = "cnf_formula";
    struct BinaryTreeNode* newRoot = readFromFile(filename);
    // printf("Full tree after reading file:\n");
    // printInfix(newRoot);
    // printf("\n");

    // //struct BinaryTreeNode* fileRoot = CNF(newRoot);
    resetCNFState();
    bool valid = isValidCNF(newRoot);
    printf("Valid: %s \n", valid ? "Yes" : "No");
    int validClauses, invalidClauses;
    validClauses = getValidClauseCount();
    invalidClauses = getInvalidClauseCount();

    printf("Valid clauses: %d\n", validClauses);
    printf("Invalid clauses: %d\n", invalidClauses);
    //generateTruthTable(newRoot, "B");
    return 0;
}

// int main() {
//     // ---------- TEST 1: x1 * ~x2 -----------
//     struct BinaryTreeNode* root1 = createNode("*");
//     root1->left = createNode("x1");
//     root1->right = createNode("~");
//     root1->right->right = createNode("x2");

//     char names1[][16] = {"x1", "x2"};
//     int values1[] = {1, 0}; // x1 = true, x2 = false
//     HashMap* map1 = createTestHashMap(2, names1, values1);

//     printf("Test 1 (x1 * ~x2) --> %d\n", evaluateFormula(root1, map1));
//     // Expected output: 1 (true)

//     // ---------- TEST 2: (x1 + x2) > x3 -----------
//     struct BinaryTreeNode* root2 = createNode(">");
//     root2->left = createNode("+");
//     root2->left->left = createNode("x1");
//     root2->left->right = createNode("x2");
//     root2->right = createNode("x3");

//     char names2[][16] = {"x1", "x2", "x3"};
//     int values2[] = {0, 1, 0}; // x1 = false, x2 = true, x3 = false
//     HashMap* map2 = createTestHashMap(3, names2, values2);

//     printf("Test 2 ((x1 + x2) > x3) --> %d\n", evaluateFormula(root2, map2));
//     // (x1 + x2) is true, implication T > F = false
//     // Expected output: 0

//     // ---------- TEST 3: ~(x1 + ~x2) -----------
//     struct BinaryTreeNode* root3 = createNode("~");
//     root3->right = createNode("+");
//     root3->right->left = createNode("x1");
//     root3->right->right = createNode("~");
//     root3->right->right->right = createNode("x2");

//     char names3[][16] = {"x1", "x2"};
//     int values3[] = {1, 1}; // x1 = true, x2 = true
//     HashMap* map3 = createTestHashMap(2, names3, values3);

//     printf("Test 3 (~(x1 + ~x2)) --> %d\n", evaluateFormula(root3, map3));
//     // x1 = 1, ~x2 = 0, x1 + ~x2 = 1, ~1 = 0
//     // Expected output: 0

//     return 0;
// }


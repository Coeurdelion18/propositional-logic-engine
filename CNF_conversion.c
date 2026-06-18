/**
 * @file CNF_conversion.c
 * @brief This file contains the code to convert any given propositional logic formula to CNF.
 *
 * This program contains functions to take the root of a binary parse tree as input,
 * and convert it to CNF. 
 * Corresponds to task 6 of the assignment.
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "infix.h"
#include "CNF_conversion.h"

/**
 * @brief Implements the DISTR() subroutine for handling disjunctions within the CNF() routine.
 *
 * 
 *
 * @param n1 Pointer to the left of the two subtrees, between which there is a disjunction.
 * @param n2 Pointer to the right of the two subtrees, between which there is a disjunction.
 * @return Pointer to the newly created BinaryTreeNode which results from the DISTR() subroutine.
 */

struct BinaryTreeNode* DISTR(struct BinaryTreeNode* n1, struct BinaryTreeNode* n2) {
    if(strcmp(n1->value, "*") == 0) {
        struct BinaryTreeNode* newNode = createNode("*");
        newNode->left = DISTR(n1->left, n2);
        newNode->right = DISTR(n1->right, n2);
        return newNode;
    }

    if(strcmp(n2->value, "*") == 0) {
        struct BinaryTreeNode* newNode = createNode("*");
        newNode->left = DISTR(n1, n2->left);
        newNode->right = DISTR(n1, n2->right);
        return newNode;
    }

    struct BinaryTreeNode* newNode = createNode("+");
    newNode->left = n1;
    newNode->right = n2;
    return newNode;
}

/**
 * @brief Converts any propositional logic formula into a form which is free from implications (p > q).
 *
 * @param root A pointer to the root of the formula which needs to be converted into IMPL_FREE form.
 * @return Pointer to the newly created BinaryTreeNode
 */
struct BinaryTreeNode* IMPL_FREE(struct BinaryTreeNode* root) {
    if(root->left == NULL && root->right == NULL) return root;

    if(strcmp(root->value, "*") == 0 || strcmp(root->value, "+") == 0) {
        root->left = IMPL_FREE(root->left);
        root->right = IMPL_FREE(root->right);
        return root;
    }

    if(strcmp(root->value, "~") == 0) {
        root->right = IMPL_FREE(root->right);
        return root;
    }

    if(strcmp(root->value, ">") == 0) {
        struct BinaryTreeNode* leftComp = createNode("~");
        leftComp->right = root->left;
        struct BinaryTreeNode* newRoot = createNode("+");
        newRoot->left = leftComp;
        newRoot->right = root->right;
        return IMPL_FREE(newRoot);
    }

    return root;
}

/**
 * @brief Converts a propositional logic formula into Negation Normal Form (NNF).
 *
 * @param root The pointer to the root of the parse tree of the formula.
 * @return Pointer to the newly created BinaryTreeNode, which is the root of the simplified formula.
 */
struct BinaryTreeNode* NNF(struct BinaryTreeNode* root) {
    //The base case for the recursion is when the node in question is an atom.
    if(root->left == NULL && root->right == NULL) return root;

    if(strcmp(root->value, "~") == 0) {
        if(strcmp(root->right->value, "~") == 0) return root->right->right;

        if(strcmp(root->right->value, "+") == 0) {
            struct BinaryTreeNode* leftRoot = createNode("~");
            leftRoot->right = root->right->left;
            struct BinaryTreeNode* rightRoot = createNode("~");
            rightRoot->right = root->right->right;
            struct BinaryTreeNode* newRoot = createNode("*");
            newRoot->left = NNF(leftRoot);
            newRoot->right = NNF(rightRoot);
            return newRoot; 
        }

        if(strcmp(root->right->value, "*") == 0) {
            struct BinaryTreeNode* leftRoot = createNode("~");
            leftRoot->right = root->right->left;
            struct BinaryTreeNode* rightRoot = createNode("~");
            rightRoot->right = root->right->right;
            struct BinaryTreeNode* newRoot = createNode("+");
            newRoot->left = NNF(leftRoot);
            newRoot->right = NNF(rightRoot);
            return newRoot; 
        }

        return root;
    }

    if(strcmp(root->value, "*") == 0 || strcmp(root->value, "+") == 0) {
        root->left = NNF(root->left);
        root->right = NNF(root->right);
        return root;
    }

    return root;
}

/**
 * @brief This is the final CNF() routine, which implements IMPL_FREE, NNF and DISTR.
 *
 * Allocates memory for a new BinaryTreeNode and sets left and right children to NULL.
 *
 * @param root The pointer to the root of the parse tree.
 * @return Pointer to the newly created BinaryTreeNode, which is the root of the CNF formula.
 */
struct BinaryTreeNode* CNF(struct BinaryTreeNode* root) {
    root = IMPL_FREE(root);
    root = NNF(root);

    if(root->left == NULL && root->right == NULL) return root;

    if(strcmp(root->value, "~") == 0 && root->right->left == NULL && root->right->right == NULL)
        return root;

    if(strcmp(root->value, "*") == 0) {
        root->left = CNF(root->left);
        root->right = CNF(root->right);
        return root;
    }

    if(strcmp(root->value, "+") == 0) {
        return DISTR(CNF(root->left), CNF(root->right));
    }

    return root;
}

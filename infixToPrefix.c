/**
 * @file infixToPrefix.c
 * @brief Converts infix propositional logic expressions to prefix form (no spaces required in input).
 *
 * This program reads a propositional logic expression in infix form (e.g. (Rain*Cold)>Wet)
 * and converts it into prefix notation (e.g. > * Rain Cold Wet).
 *
 * Supported operators:
 *  - ~ : NOT
 *  - * : AND
 *  - + : OR
 *  - > : IMPLIES
 *
 * Parentheses '(' and ')' are supported.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "infix.h"
#include "infixToPrefix.h"

#define MAX 500  /**< Maximum size for expression */

/**
 * @brief Returns the precedence of a given operator.
 *
 * @param op Operator string.
 * @return Integer representing precedence level (higher means stronger binding).
 */
int precedence(const char *op) {
    if (strcmp(op, "~") == 0) return 4; // NOT (unary)
    if (strcmp(op, "*") == 0) return 3; // AND
    if (strcmp(op, "+") == 0) return 2; // OR
    if (strcmp(op, ">") == 0) return 1; // IMPLIES
    return 0; // operands or unrecognized symbols
}

/**
 * @brief Used to read input from the terminal. It reads the string into the buffer which is passed as a parameter.
 * 
 * @param buffer The buffer (string) to which the input is to be read.
 */
void readInput(char *buffer, int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
}

/**
 * @brief Reverses an array of strings in place.
 *
 * @param tokens Array of tokens.
 * @param count Number of tokens.
 */
void reverseTokens(char tokens[][MAX], int count) {
    for (int i = 0; i < count / 2; i++) {
        char temp[MAX];
        strcpy(temp, tokens[i]);
        strcpy(tokens[i], tokens[count - i - 1]);
        strcpy(tokens[count - i - 1], temp);
    }
}

/**
 * @brief Tokenizes a propositional logic string (without requiring spaces).
 *
 * Handles multi-character operands like "Rain" or "P1" and multi-char operators ">".
 *
 * @param str Input infix string.
 * @param tokens Output array of token strings.
 * @return Number of tokens.
 */
int tokenizeAuto(const char *str, char tokens[][MAX]) {
    int count = 0;
    int i = 0;
    while (str[i] != '\0') {
        if (isspace(str[i])) {
            i++;
            continue;
        }

        // Parentheses
        if (str[i] == '(' || str[i] == ')') {
            sprintf(tokens[count++], "%c", str[i]);
            i++;
        }
        // Multi-character operators (>)
        else if (str[i] == '>') {
            sprintf(tokens[count++], "%c", str[i]);
            i++;
        }
        // Single-character operators
        else if (str[i] == '~' || str[i] == '*' || str[i] == '+') {
            sprintf(tokens[count++], "%c", str[i]);
            i++;
        }
        // Multi-character operands (like Rain, P1)
        else {
            int j = 0;
            while (isalnum(str[i]) && str[i] != '\0') {
                tokens[count][j++] = str[i++];
            }
            tokens[count][j] = '\0';
            count++;
        }
    }
    return count;
}

/**
 * @brief Converts infix expression to prefix form.
 *
 * @param infix Input infix string.
 * @param prefix Output prefix string (tokens space-separated).
 */
void infixToPrefix(const char *infix, char *prefix) {
    char tokens[MAX][MAX];
    int tokenCount = tokenizeAuto(infix, tokens);

    // Step 1: Reverse token order and swap parentheses
    reverseTokens(tokens, tokenCount);
    for (int i = 0; i < tokenCount; i++) {
        if (strcmp(tokens[i], "(") == 0)
            strcpy(tokens[i], ")");
        else if (strcmp(tokens[i], ")") == 0)
            strcpy(tokens[i], "(");
    }

    // Step 2: Convert reversed infix to postfix using a stack
    char stack[MAX][MAX];
    int top = -1;
    char output[MAX][MAX];
    int outCount = 0;

    for (int i = 0; i < tokenCount; i++) {
        char *t = tokens[i];

        if (!isOperator(t) && strcmp(t, "(") != 0 && strcmp(t, ")") != 0) {
            strcpy(output[outCount++], t);
        } else if (strcmp(t, "(") == 0) {
            strcpy(stack[++top], t);
        } else if (strcmp(t, ")") == 0) {
            while (top != -1 && strcmp(stack[top], "(") != 0)
                strcpy(output[outCount++], stack[top--]);
            if (top != -1) top--; // pop '('
        } else { // operator
            while (top != -1 && precedence(stack[top]) > precedence(t))
                strcpy(output[outCount++], stack[top--]);
            strcpy(stack[++top], t);
        }
    }

    while (top != -1)
        strcpy(output[outCount++], stack[top--]);

    // Step 3: Reverse postfix to get prefix
    reverseTokens(output, outCount);

    // Step 4: Join tokens with spaces
    prefix[0] = '\0';
    for (int i = 0; i < outCount; i++) {
        strcat(prefix, output[i]);
        if (i < outCount - 1) strcat(prefix, " ");
    }
}

// /**
//  * @brief Main function demonstrating infix to prefix conversion.
//  *
//  * @return 0 on successful execution.
//  */
// int main() {
//     char infix[MAX], prefix[MAX];

//     printf("Enter infix propositional logic expression:\n");
//     readInput(infix, MAX);  // <-- replaced direct fgets + strip

//     infixToPrefix(infix, prefix);

//     printf("Prefix expression: %s\n", prefix);
//     return 0;
// }

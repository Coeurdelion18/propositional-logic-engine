#ifndef INFIX_TO_PREFIX_H
#define INFIX_TO_PREFIX_H

#define MAX 500


int precedence(const char *op);

void reverseTokens(char tokens[][MAX], int count);

int tokenizeAuto(const char *str, char tokens[][MAX]);

void infixToPrefix(const char *infix, char *prefix);

void readInput(char *buffer, int size);

#endif // INFIX_TO_PREFIX_H

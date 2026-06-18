There are numerous files in this project, each containing numerous helper functions. However, the most important functions corresponding to important tasks are as follows -

Task 1 - `void infixToPrefix(const char *infix, char *prefix)` from `infixToPrefix.c`

Task 2 - `struct BinaryTreeNode* parsePrefixTreeFromString(char *input)` from `prefixToTree.c`

Task 3 - `void printInfix(struct BinaryTreeNode* root)` from `infix.c`

Task 4 - `int height(struct BinaryTreeNode* root)` from `infix.c`

Task 5 - `int evaluateFormula(struct BinaryTreeNode* root, HashMap* truthMap)` from `truthTable.c`; 
         `void generateTruthTable(struct BinaryTreeNode* root, const char* formulaStr)` from `truthTable.c`

Task 6 - `struct BinaryTreeNode* CNF(struct BinaryTreeNode* root)` from `CNF_conversion.c`

Task 7 - `bool isValidCNF(struct BinaryTreeNode* root)` from `validCNF.c`;
         `int getValidClauseCount()` from `validCNF.c`;
         `int getInvalidClauseCount()` from `validCNF.c`

All important applications are demonstrated in the `main` function in `tests.c`.

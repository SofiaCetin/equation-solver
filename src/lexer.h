#ifndef LEXER_H_
#define LEXER_H_

#include "list.h"

#define ERROR(msg) do { \
    fprintf(stderr, "[ERROR] %s:%d (%s) : %s\n", \
        __FILE__, __LINE__, __func__, msg); \
    exit(EXIT_FAILURE); \
} while (0)

Token pre_token_type(char c);
List pre_tokenization(char* expr);
void tokenization(List l);
int detect_same_type(struct TokenCell* element);
void group_same_type(struct TokenCell* element, int steps);

#endif
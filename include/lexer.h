#ifndef LEXER_H_
#define LEXER_H_

#include "list.h"

Token pre_token_type(char c);
List pre_tokenization(char* expr);
void tokenization(List l);
int detect_same_type(List l, struct TokenCell* element);
void group_same_type(struct TokenCell* element, int steps);

#endif

#ifndef PARSER_H_
#define PARSER_H_

#include "lexer.h"
#include "tree.h"

Node* parse(List tokens, int mode);
void classify_tokens(List l);

#endif

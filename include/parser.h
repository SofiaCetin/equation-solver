#ifndef PARSER_H_
#define PARSER_H_

#include "lexer.h"
#include "math_lib.h"
#include "tree.h"

int valid_brackets(List l);
void classify_tokens(List l);
const MathFunction* ends_with_any(const char* str, const MathFunction* l);
struct TokenCell* parse_alpha(struct TokenCell* element);
struct TokenCell* implicit_mult_alpha(struct TokenCell* element);
Node* parse(struct TokenCell* tokens);
Node* parse_expression(struct TokenCell** current);
Node* parse_term(struct TokenCell** current);
Node* parse_factor(struct TokenCell** current);
Node* parse(List tokens);

#endif
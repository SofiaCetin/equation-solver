#ifndef PARSER_H_
#define PARSER_H_

#include "lexer.h"
#include "math_lib.h"

int valid_brackets(List l);
void classify_tokens(List l);
const MathFunction* ends_with_any(const char* str, const MathFunction* l);
struct TokenCell* implicit_mult_alpha(struct TokenCell* element);

#endif
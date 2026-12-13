#ifndef SOLVER_H
#define SOLVER_H
#include "tree.h"

Node* simplify_tree(Node* ast);
Node* simplify_node(Node* node, double value);
Node* remove_node(Node* node, Node* keep);
Node* negate_node(Node* node);
int get_constant_value(Node* node, double* value);
void replace_operator(Node* expr, Token type, const char* symbol);
Node* normalize_signs(Node* expr);

#endif
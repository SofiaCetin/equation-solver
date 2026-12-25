#ifndef LINEAR_H
#define LINEAR_H

#include "tree.h"

typedef struct Linear{
    double a, b;
}Linear;

int is_linear(Node* expr);
Linear node_to_linear(Node* expr);
void solve_linear_equation(Node* tree);

#endif

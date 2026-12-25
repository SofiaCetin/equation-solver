#ifndef QUADRATIC_H
#define QUADRATIC_H

#include "tree.h"

typedef struct Quadratic{
    double a, b, c;
}Quadratic;

int is_quadratic(Node* expr);
Quadratic node_to_quadratic(Node* expr);
void solve_quadratic_equation(Node* expr);


#endif
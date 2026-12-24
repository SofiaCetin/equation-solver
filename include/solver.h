#ifndef SOLVER_H
#define SOLVER_H
#include "tree.h"

Node* start_simplify_constants(Node* tree, List l, int mode);
double evaluate(Node* tree, double x, int* skip);

#endif

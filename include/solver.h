#ifndef SOLVER_H
#define SOLVER_H
#include "tree.h"

int simplify_constants(Node* tree);
Node* start_simplify_constants(Node* tree, List l);

#endif
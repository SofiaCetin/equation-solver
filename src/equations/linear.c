#include "linear.h"
#include "mystr.h"
#include "error.h"
#include <stdlib.h>

int is_linear(Node* expr){
    if (expr == NULL){
        return 0;
    }

    Token type = expr->value->type;
    Linear l, r;

    switch (type){

        case T_NUMBER:
            return 1;

        case T_ALPHA:
            return 1;

        case T_EQUAL:
            return is_linear(expr->left) && is_linear(expr->right);

        case T_SUM:
        case T_SUB:
            if (expr->right == NULL) {
                return is_linear(expr->left);
            }
            return is_linear(expr->left) && is_linear(expr->right);

        case T_MULT:
            if (!is_linear(expr->left) || !is_linear(expr->right)){
                return 0;
            }
            l = node_to_linear(expr->left);
            r = node_to_linear(expr->right);
            if (l.a != 0 && r.a != 0){
                return 0;
            }
            return 1;

        case T_DIV:
            if (!is_linear(expr->left) || !is_linear(expr->right)){
                return 0;
            }
            r = node_to_linear(expr->right);
            if (r.a != 0){
                return 0;
            }
        default:
            return 1;
    }
}

Linear node_to_linear(Node* expr){
    Linear res = {0, 0};

    if (expr == NULL){
        return res;
    }

    Token type = expr->value->type;
    Linear left, right;

    switch (type){

        case T_NUMBER:
            res.b = string_to_double(expr->value->value);
            return res;

        case T_ALPHA:
            res.a = 1;
            return res;

        case T_SUB:
            if (expr->right == NULL){
                left = node_to_linear(expr->left);
                res.a = -left.a;
                res.b = -left.b;
                return res;
            }
            left  = node_to_linear(expr->left);
            right = node_to_linear(expr->right);
            res.a = left.a - right.a;
            res.b = left.b - right.b;
            return res;

        case T_SUM:
            left  = node_to_linear(expr->left);
            right = node_to_linear(expr->right);
            res.a = left.a + right.a;
            res.b = left.b + right.b;
            return res;

        case T_MULT:
            left  = node_to_linear(expr->left);
            right = node_to_linear(expr->right);
            if (left.a != 0 && right.a != 0){
                ERROR("Not linear: x * x");
            }
            res.a = left.a * right.b + left.b * right.a;
            res.b = left.b * right.b;
            return res;

        case T_DIV:
            left  = node_to_linear(expr->left);
            right = node_to_linear(expr->right);
            if (right.a != 0){
                ERROR("Not linear: division by x");
            }
            if (right.b == 0){
                ERROR("Division by zero.");
            }
            res.a = left.a / right.b;
            res.b = left.b / right.b;
            return res;

        default:
            return res;
    }
}

void solve_linear_equation(Node* tree){
    if (tree == NULL || tree->value->type != T_EQUAL){
        ERROR("Not an equation.");
    }

    Linear left  = node_to_linear(tree->left);
    Linear right = node_to_linear(tree->right);

    double a = left.a - right.a;
    double b = left.b - right.b;

    if (a == 0 && b == 0){
        printf("Infinite solutions.\n");
        return;
    }

    if (a == 0){
        printf("No solution.\n");
        return;
    }

    double result = -b / a;
    // In IEEE 754, minus can still appear in floating numbers. So we normalize -0 to 0.
    if (result == 0.0){
        result = 0.0;
    }
    printf("x = %g\n", result);
}

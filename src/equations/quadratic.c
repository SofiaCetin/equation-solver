#include "quadratic.h"
#include "mystr.h"
#include "error.h"
#include <stdlib.h>
#include <math.h>

int is_quadratic(Node* expr){
    if (expr == NULL){
        return 0;
    }

    Token type = expr->value->type;
    Quadratic l, r;

    switch (type){

        case T_NUMBER:
        case T_ALPHA:
            return 1;

        case T_EQUAL:
            return is_quadratic(expr->left) && is_quadratic(expr->right);

        case T_SUM:
        case T_SUB:
            if (expr->right == NULL){
                return is_quadratic(expr->left);
            }
            return is_quadratic(expr->left) && is_quadratic(expr->right);

        case T_MULT:
            if (!is_quadratic(expr->left) || !is_quadratic(expr->right)){
                return 0;
            }
            l = node_to_quadratic(expr->left);
            r = node_to_quadratic(expr->right);
            if (l.a != 0 && r.a != 0) return 0;
            if (l.a != 0 && r.b != 0) return 0;
            if (l.b != 0 && r.a != 0) return 0;
            return 1;

        case T_DIV:
            if (!is_quadratic(expr->left) || !is_quadratic(expr->right)){
                return 0;
            }
            r = node_to_quadratic(expr->right);
            if (r.a != 0 || r.b != 0) return 0;
            return 1;

        default:
            return 0;
    }
}

Quadratic node_to_quadratic(Node *expr){
    Quadratic res = {0, 0, 0};

    if (expr == NULL){
        return res;
    }

    Token type = expr->value->type;
    Quadratic left, right;

    switch(type){

        case T_NUMBER:
            res.c = string_to_double(expr->value->value);
            return res;

        case T_ALPHA:
            res.b = 1;
            return res;

        case T_SUB:
            if (expr->right == NULL){
                left = node_to_quadratic(expr->left);
                res.a = -left.a;
                res.b = -left.b;
                res.c = -left.c;
                return res;
            }
            left  = node_to_quadratic(expr->left);
            right = node_to_quadratic(expr->right);
            res.a = left.a - right.a;
            res.b = left.b - right.b;
            res.c = left.c - right.c;
            return res;

        case T_SUM:
            left  = node_to_quadratic(expr->left);
            right = node_to_quadratic(expr->right);
            res.a = left.a + right.a;
            res.b = left.b + right.b;
            res.c = left.c + right.c;
            return res;

        case T_MULT:
            left  = node_to_quadratic(expr->left);
            right = node_to_quadratic(expr->right);
            if (left.a != 0 && right.a != 0){
                ERROR("Degree > 2: x^2 * x^2");
            }
            if (left.a != 0 && right.b != 0){
                ERROR("Degree > 2: x^2 * x");
            }
            if (left.b != 0 && right.a != 0){
                ERROR("Degree > 2: x * x^2");
            }
            res.a = left.a * right.c + left.b * right.b + left.c * right.a;
            res.b = left.b * right.c + left.c * right.b;
            res.c = left.c * right.c;
            return res;

        case T_DIV:
            left  = node_to_quadratic(expr->left);
            right = node_to_quadratic(expr->right);
            if (right.a != 0 || right.b != 0){
                ERROR("Not quadratic: division by x");
            }
            if (right.c == 0){
                ERROR("Division by zero.");
            }
            res.a = left.a / right.c;
            res.b = left.b / right.c;
            res.c = left.c / right.c;
            return res;

        default:
            return res;
    }
}

void solve_quadratic_equation(Node* tree){
    if (tree == NULL || tree->value->type != T_EQUAL){
        ERROR("Not an equation.");
    }

    Quadratic left  = node_to_quadratic(tree->left);
    Quadratic right = node_to_quadratic(tree->right);

    double a = left.a - right.a;
    double b = left.b - right.b;
    double c = left.c - right.c;

    if (a == 0){
        ERROR("Not quadratic: a = 0");
    }

    double delta = b * b - 4 * a * c;

    if (delta > 0){
        double x1 = (-b - sqrt(delta)) / (2 * a);
        double x2 = (-b + sqrt(delta)) / (2 * a);
        printf("delta = %g\n", delta);
        printf("x1 = %g\n", x1);
        printf("x2 = %g\n", x2);
    }
    else if (delta == 0){
        double x = -b / (2 * a);
        printf("delta = 0\n");
        printf("x = %g\n", x);
    }
    else{
        printf("delta = %g\n", delta);
        printf("No real solution.\n");
    }
}

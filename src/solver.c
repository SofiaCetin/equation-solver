#include "solver.h"
#include "error.h"
#include "mystr.h"
#include "parser.h"
#include "list.h"
#include "math_lib.h"
#include "linear.h"
#include "quadratic.h"
#include <stdlib.h>

static int simplify_constants(Node* tree);
static void replace_with_parens(struct TokenCell* start, struct TokenCell* end, char* str, Token type);

Node* start_simplify_constants(Node* tree, List l, int mode){
    while (simplify_constants(tree)){
        free_ast(tree);
        tree = parse(l, mode);
    }

    return tree;
}

static int simplify_constants(Node* tree){
    if (tree == NULL){
        return 0;
    }

    Token type = tree->value->type;

    Node* left = tree->left;
    Node* right = tree->right;

    Token l_type = UNDEF;
    Token r_type = UNDEF;
    double res, a, b;

    if (left != NULL){
        l_type = left->value->type;
    }

    if (right != NULL){
        r_type = right->value->type;
    }

    switch(type){

        case T_SUB:{
            if (l_type == T_NUMBER && right == NULL){
                char* new_char = str_dup(left->value->value);
                if (new_char == NULL){
                    ERROR("str_dup failed.");
                }
                new_char = cons_c(new_char, '-');
                struct TokenCell* start = tree->value;
                struct TokenCell* end = left->value;
                if (start->prev->type == T_LPAR && end->next->type == T_RPAR){
                    start = start->prev;
                    end = end->next;
                }
                replace(start, end, new_char, T_NUMBER);
                return 1;
            }

            if (l_type == T_SUB && left->right == NULL && right == NULL
                && left->left->left == NULL){
                struct TokenCell* start = tree->value;
                struct TokenCell* end = left->left->value;
                if (end->next->type == T_RPAR){
                    end = end->next;
                }
                if (start->prev->type == T_LPAR && end->next->type == T_RPAR){
                    start = start->prev;
                    end = end->next;
                }
                replace(start, end, str_dup(left->left->value->value),
                        left->left->value->type);
                return 1;
            }
        }

        case T_SUM:
        case T_MULT:
        case T_DIV: {
            if (l_type == T_NUMBER && r_type == T_NUMBER){
                a = string_to_double(left->value->value);
                b = string_to_double(right->value->value);
                if (type == T_SUM){
                    res = a + b;
                }

                if (type == T_SUB){
                    res = a - b;
                }

                if (type == T_MULT){
                    res = a * b;
                }

                if (type == T_DIV){
                    if (b == 0){
                        ERROR("Division by zero.");
                    }
                    res = a / b;
                }
                char* new_char = double_to_string(res);
                if (new_char == NULL){
                    ERROR("double_to_string failed.");
                }

                replace_with_parens(left->value, right->value, new_char, T_NUMBER);
                return 1;
            }

            if (right != NULL && left->left == NULL && right->left == NULL){
                int l_zero = (l_type == T_NUMBER && string_to_double(left->value->value) == 0.0);
                int r_zero = (r_type == T_NUMBER && string_to_double(right->value->value) == 0.0);
                int l_one  = (l_type == T_NUMBER && string_to_double(left->value->value) == 1.0);
                int r_one  = (r_type == T_NUMBER && string_to_double(right->value->value) == 1.0);

                // x + 0 → x, x - 0 → x
                if ((type == T_SUM || type == T_SUB) && r_zero){
                    replace_with_parens(left->value, right->value,str_dup(left->value->value), left->value->type);
                    return 1;
                }

                if (type == T_SUM && l_zero){
                    replace_with_parens(left->value, right->value, str_dup(right->value->value), right->value->type);
                    return 1;
                }

                // x * 0 → 0, 0 * x → 0
                if (type == T_MULT && (l_zero || r_zero)){
                    replace_with_parens(left->value, right->value, str_dup("0"), T_NUMBER);
                    return 1;
                }

                // x * 1 → x, x / 1 → x
                if ((type == T_MULT || type == T_DIV) && r_one){
                    replace_with_parens(left->value, right->value, str_dup(left->value->value), left->value->type);
                    return 1;
                }

                // 1 * x → x
                if (type == T_MULT && l_one){
                    replace_with_parens(left->value, right->value, str_dup(right->value->value), right->value->type);
                    return 1;
                }

                // 0 / x → 0
                if (type == T_DIV && l_zero){
                    replace_with_parens(left->value, right->value, str_dup("0"), T_NUMBER);
                    return 1;
                }
            }
        }

        case T_FUNCTION: {
            if (left != NULL && l_type == T_NUMBER && left->left == NULL) {
                const char* name = tree->value->value;
                for (int i = 0; i < FUNCTIONS_LIST_LENGTH; i++) {
                    if (FUNCTIONS[i].argc == 1 && str_cmp(name, FUNCTIONS[i].name)) {
                        Real args[1] = { string_to_double(left->value->value) };
                        double res = FUNCTIONS[i].function(args);
                        char* new_char = double_to_string(res);
                        struct TokenCell* start = tree->value;
                        struct TokenCell* end = left->value->next;
                        if (start->prev->type == T_LPAR && end->next->type == T_RPAR) {
                            start = start->prev;
                            end = end->next;
                        }
                        replace(start, end, new_char, T_NUMBER);
                        return 1;
                    }
                }
            }
            break;
        }

        default:
            break;
    }

    if (simplify_constants(left)){
        return 1;
    }

    if (simplify_constants(right)){
        return 1;
    }

    return 0;
}

static void replace_with_parens(struct TokenCell* start, struct TokenCell* end, char* str, Token type){
    if (start->prev->type == T_LPAR && start->next->type == T_RPAR){
        start = start->prev;
    }
    if (end->prev->type == T_LPAR && end->next->type == T_RPAR){
        end = end->next;
    }
    replace(start, end, str, type);
}

// Useful for function drawing(made for my other project, OpenGraphL)
double evaluate(Node* tree, double x, int* skip) {
    if (tree == NULL)
        ERROR("NULL node.");

    Token type = tree->value->type;

    switch (type) {
        
        case T_NUMBER:
            return string_to_double(tree->value->value);

        case T_ALPHA:
            return x;

        case T_SUM:
            return evaluate(tree->left, x, skip) + evaluate(tree->right, x, skip);

        case T_SUB:
            if (tree->right == NULL)
                return -evaluate(tree->left, x, skip);
            return evaluate(tree->left, x, skip) - evaluate(tree->right, x, skip);

        case T_MULT:
            return evaluate(tree->left, x, skip) * evaluate(tree->right, x, skip);

        case T_DIV:{
            double d = evaluate(tree->right, x, skip);
            if (d == 0.0){
                *skip = 1;
                return 0;
            }
            return evaluate(tree->left, x, skip) / d;
        }

        case T_FUNCTION:{
            const char* name = tree->value->value;
            for (int i = 0; i < FUNCTIONS_LIST_LENGTH; i++) {
                if (str_cmp(name, FUNCTIONS[i].name)) {
                    Real args[1] = { evaluate(tree->left, x, skip) };
                    return (double)FUNCTIONS[i].function(args);
                }
            }
            ERROR("Unexpected function.");
        }

        default:
            ERROR("Unexpected token.");
    }
}

void solve_equ(Node* expr){
    if (expr == NULL){
        ERROR("NULL tree.");
    }

    if (is_linear(expr)){
        solve_linear_equation(expr);
        return;
    }
    else if (is_quadratic(expr)){
        solve_quadratic_equation(expr);
        return;
    }
    else{
        printf("This type of equation is not yet solvable by the program. Quiting...");
        return;
    }
}

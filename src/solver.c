#include "solver.h"
#include "error.h"
#include "mystr.h"
#include "parser.h"
#include "list.h"
#include <stdlib.h>

int simplify_constants(Node* tree){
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
                if (start->prev->type == T_LPAR && end->next->type == T_RPAR) {
                    start = start->prev;
                    end = end->next;
                }
                replace(start, end, new_char, T_NUMBER);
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

                struct TokenCell* start = left->value;
                struct TokenCell* end = right->value;
                if (start->prev->type == T_LPAR && start->next->type == T_RPAR) {
                    start = start->prev;
                }
                if (end->prev->type == T_LPAR && end->next->type == T_RPAR) {
                    end = end->next;
                }
                replace(start, end, new_char, T_NUMBER);
                return 1;
            }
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

Node* start_simplify_constants(Node* tree, List l){
    while (simplify_constants(tree)){
        free_ast(tree);
        tree = parse(l);
    }

    return tree;
}
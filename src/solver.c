#include "solver.h"
#include "error.h"
#include "mystr.h"
#include "list.h"
#include <stdlib.h>

Node* simplify(Node* expr){
    if (expr == NULL){
        return NULL;
    }

    expr->left = simplify(expr->left);
    expr->right = simplify(expr->right);

    Token type = expr->value->type;

    Node* left = expr->left;
    Node* right = expr->right;

    double res;

    switch(type){

        case T_SUM:
        case T_SUB:
        case T_DIV:
        case T_MULT:{
            
            if (left == NULL || right == NULL){
                return expr;
            }

            Token left_t = left->value->type;
            Token right_t = right->value->type;

            if (left_t == T_NUMBER && right_t == T_NUMBER){
                struct TokenCell* new_root = malloc(sizeof(*new_root));
                if (new_root == NULL){
                    ERROR("malloc: Failed to create new element.");
                }
                
                double a = string_to_double(left->value->value);
                double b = string_to_double(right->value->value);
                if (type == T_SUM){
                    res = a + b;
                }
                if (type == T_SUB){
                    res = a - b;
                }               
                if (type == T_MULT){
                    res = a * b;
                }
                if(type == T_DIV){
                    if (b == 0){
                        ERROR("Division by zero");
                    }
                    res = a / b;
                }

                char* value = malloc(64 * sizeof(char));
                if (value == NULL){
                    ERROR("NULL string.");
                }
                new_root->value = value;
                new_root->type = T_NUMBER;
                snprintf(new_root->value, 64, "%.15g", res);
                free(left);
                free(right);
                free(expr);
                Node* new_node = create_node(new_root);
                return new_node;
            }
            if (left_t == T_SUM && right_t == T_NUMBER){
                
            }
        }

        default:
            return expr;
    }
}
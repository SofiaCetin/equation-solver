
#include "solver.h"
#include "error.h"
#include "mystr.h"
#include "list.h"
#include <stdlib.h>


Node* simplify_tree(Node* expr) {
    if (expr == NULL) {
        return NULL;
    }

    expr->left = simplify_tree(expr->left);
    expr->right = simplify_tree(expr->right);

    expr = normalize_signs(expr);

    Token type = expr->value->type;

    if (type == T_EQUAL) {
        return expr;
    }

    Node* left = expr->left;
    Node* right = expr->right;

    if (left == NULL) {
        return expr;
    }

    double res;
    double a, b;

    if (right != NULL &&
        get_constant_value(left, &a) &&
        get_constant_value(right, &b)) {

        switch (type) {
            case T_SUM:
                res = a + b;
                break;

            case T_SUB:
                res = a - b;
                break;

            case T_DIV:
                if (b == 0) ERROR("Division by zero.");
                res = a / b;
                break;

            case T_MULT:
                res = a * b;
                break;

            default:
                ERROR("Unknown operation.");
        }

        return simplify_node(expr, res);
    }

    if (get_constant_value(left, &a) && right == NULL) {
        switch (type) {
            case T_SUB:
                res = -a;
                return simplify_node(expr, res);

            case T_FUNCTION:
                return expr;

            default:
                ERROR("Unknown operation.");
        }
    }

    if (right != NULL &&
        ((left->value->type == T_ALPHA && get_constant_value(right, &a)) ||
         (right->value->type == T_ALPHA && get_constant_value(left, &a)))) {

        Node* alpha = left->value->type == T_ALPHA ? left : right;
        Node* number = alpha == left ? right : left;

        switch (type) {
            case T_SUB: {
                if (a == 0 && number == left) {
                    Node* negative = negate_node(alpha);

                    expr->right = NULL;
                    free_ast(expr);

                    return negative;
                }
            }
            /* Fallthrough */

            case T_SUM: {
                if (a == 0) {
                    return remove_node(expr, alpha);
                }
                break;
            }

            case T_MULT: {
                if (a == 0) {
                    return simplify_node(expr, 0.0);
                }

                if (a == 1) {
                    return remove_node(expr, alpha);
                }

                if (a == -1) {
                    Node* negative = negate_node(alpha);

                    if (expr->left == alpha)
                        expr->left = NULL;
                    else if (expr->right == alpha)
                        expr->right = NULL;

                    free_ast(expr);
                    return negative;
                }
                break;
            }

            case T_DIV: {
                if (a == 0 && number == right) {
                    ERROR("Division by zero.");
                }

                if (a == 1 && number == right) {
                    return remove_node(expr, alpha);
                }
                break;
            }

            default:
                ERROR("Unknown operation.");
        }
    }

    if (right != NULL &&
        left->value->type == T_ALPHA &&
        right->value->type == T_ALPHA &&
        str_cmp(left->value->value, right->value->value) == 1) {

        if (type == T_SUB) {
            return simplify_node(expr, 0.0);
        }
    }

    return expr;
}


Node* simplify_node(Node* node, double value) {
    char* value_str = double_to_string(value);

    if (value_str[0] == '-') {
        double positive_value = -value;
        free(value_str);

        Node* number = simplify_node(NULL, positive_value);
        Node* negative = negate_node(number);

        free_ast(node);
        return negative;
    }

    struct TokenCell* token = malloc(sizeof(*token));
    if (token == NULL) {
        ERROR("Failed to allocate token.");
    }

    token->value = value_str;
    token->type = T_NUMBER;
    token->next = NULL;
    token->prev = NULL;

    Node* result = create_node(token);

    free_ast(node);

    return result;
}


Node* remove_node(Node* node, Node* keep) {
    if (node == NULL) {
        return NULL;
    }

    if (keep == node->left) {
        node->left = NULL;
    }
    else if (keep == node->right) {
        node->right = NULL;
    }

    free_ast(node);

    return keep;
}


Node* negate_node(Node* node) {
    if (node == NULL) {
        return NULL;
    }

    struct TokenCell* token = malloc(sizeof(*token));
    if (token == NULL) {
        ERROR("Failed to allocate token.");
    }

    token->value = str_dup("-");
    token->type = T_SUB;
    token->next = NULL;
    token->prev = NULL;

    Node* negative = create_node(token);
    negative->left = node;

    return negative;
}


int get_constant_value(Node* node, double* value) {
    if (node == NULL) return 0;

    if (node->value->type == T_NUMBER) {
        *value = string_to_double(node->value->value);
        return 1;
    }

    if (node->value->type == T_SUB &&
        node->left != NULL &&
        node->left->value->type == T_NUMBER &&
        node->right == NULL) {

        *value = -string_to_double(node->left->value->value);
        return 1;
    }

    return 0;
}


void replace_operator(Node* expr, Token type, const char* symbol){
    struct TokenCell* token = malloc(sizeof(*token));
    if (token == NULL) ERROR("Failed to allocate operator token.");

    token->value = str_dup(symbol);
    token->type = type;
    token->next = NULL;
    token->prev = NULL;

    expr->value = token;
}

Node* normalize_signs(Node* expr){
    if (expr == NULL || expr->left == NULL || expr->right == NULL)
        return expr;

    Token type = expr->value->type;
    Node* left = expr->left;
    Node* right = expr->right;

    double value;

    Node* number = NULL;
    Node* other = NULL;
    int number_is_left = 0;

    if (get_constant_value(right, &value) && value < 0) {
        number = right;
        other = left;
    }
    else if (get_constant_value(left, &value) && value < 0) {
        number = left;
        other = right;
        number_is_left = 1;
    }
    else {
        return expr;
    }

    if (other->value->type != T_ALPHA)
        return expr;

    Node* positive = simplify_node(number, -value);

    if (number_is_left)
        expr->left = positive;
    else
        expr->right = positive;

    switch (type) {
        case T_SUM:
            replace_operator(expr, T_SUB, "-");
            break;

        case T_SUB:
            if (number_is_left) {
                return expr;
            }
            replace_operator(expr, T_SUM, "+");
            break;

        case T_MULT:
        case T_DIV:
            return negate_node(expr);

        default:
            return expr;
    }

    return expr;
}
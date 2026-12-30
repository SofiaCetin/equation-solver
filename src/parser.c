#include "parser.h"
#include "error.h"
#include "list.h"
#include "stack.h"
#include "mystr.h"
#include "math_lib.h"
#include <stdlib.h>

static int valid_brackets(List l);
static struct TokenCell* parse_alpha(struct TokenCell* element);
static struct TokenCell* implicit_mult_alpha(struct TokenCell* element);
static Node* parse_expression(struct TokenCell** current);
static Node* parse_term(struct TokenCell** current);
static Node* parse_factor(struct TokenCell** current);
static const MathFunction* ends_with_any(const char* str, const MathFunction* l);

void classify_tokens(List l){
    if (l == NULL || isListEmpty(l)){
        ERROR("Liste NULL.");
    }

    if (isListEmpty(l)){
        ERROR("Liste vide.");
    }

    if (!valid_brackets(l)){
        ERROR("Unbalanced brackets.");
    }

    struct TokenCell* current = l->next;
    while (current != l){

        switch(current->type){

            case UNDEF:

                ERROR("Undefined char.");

            case T_NUMBER:

                if (current->next->type == T_LPAR || current->next->type == T_ALPHA){
                    /* ex ["2" (T_NUMBER), "(" (T_LPAR), ...] 
                       -> ["2" (T_NUMBER), "*" (T_OPERATOR), "(" (T_LPAR)] */
                    new_element_at(current, char_to_str('*'), T_OPERAND);
                }
                break;

            case T_ALPHA: {
                current = parse_alpha(current);
                if (current->next->type == T_LPAR || current->next->type == T_NUMBER){
                    new_element_at(current, char_to_str('*'), T_OPERAND);
                }
                break;
            }

            case T_LPAR:

                if (current->next->type == T_RPAR){
                    // ex ["(" (T_LPAR), ")" (T_RPAR)]
                    ERROR("Empty brackets");
                }
                break;

            case T_RPAR:

                if (current->next->type == T_NUMBER || current->next->type == T_ALPHA || current->next->type == T_LPAR){
                    /* ex ["(" (T_LPAR), "2" (T_NUMBER), "+" (T_OPERATOR), "5" (T_NUMBER), ")" (T_RPAR), "3 (T_NUMBER)] 
                       -> ["(" (T_LPAR), "2" (T_NUMBER), "+" (T_OPERATOR), "5" (T_NUMBER), ")" (T_RPAR), "*" (T_OPERATOR) "3 (T_NUMBER)] */
                    new_element_at(current, char_to_str('*'), T_OPERAND);
                }
                break;

            case T_OPERAND:

                if (current->next->type == T_OPERAND || current->next->type == T_RPAR){
                    ERROR("Invalid operator arguments");
                }

                if (*current->value == '+'){
                    current->type = T_SUM;
                }

                if (*current->value == '-'){
                    current->type = T_SUB;
                }

                if (*current->value == '*'){
                    current->type = T_MULT;
                }

                if (*current->value == '/'){
                    current->type = T_DIV;
                }

                if (*current->value == '='){
                    current->type = T_EQUAL;
                }
                break;
            
            case T_FUNCTION:
                break;
                
            default:
                    printf("Unknown token: type=%d, value=%s\n",
                current->type, current->value);
                ERROR("Unknown token");
        }
        current = current->next;
    }
}

Node* parse(List tokens, int mode){
    if (tokens == NULL){
        ERROR("NULL list.");
    }

    if (isListEmpty(tokens)){
        ERROR("Empty list.");
    }
    struct TokenCell* current = tokens->next;

    if (mode == 1){
        // Expression mode
        Node* root = parse_expression(&current);
        if (current != tokens) {
            ERROR("Unexpected token after expression.");
        }
        return root;
    }

    // Equation mode
    Node* root = create_node(NULL);
    root->left = parse_expression(&current);

    if (current->type != T_EQUAL){
        ERROR("Expression is not an equation.");
    }

    struct TokenCell* equal = current;
    root->value = equal;

    if (current->next == tokens){
        ERROR("Right expression is empty.");
    }

    current = current->next;

    root->right = parse_expression(&current);

    if (current != tokens) {
        ERROR("Unexpected token after expression.");
    }

    return root;
}

static int valid_brackets(List l){
    if (l == NULL){
        ERROR("List null");
    }

    Stack* stack = NULL;

    struct TokenCell* current = l->next;
    while (current != l){
        if (current->type == T_LPAR){
            stack = push(stack, current);
        }

        if (current->type == T_RPAR){
            struct TokenCell* stack_pop = pop(&stack);
            if (stack_pop == NULL){
                ERROR("Unopened bracket.");
            }

        }
        current = current->next;
    }
    return isStackEmpty(stack);
}

static struct TokenCell* parse_alpha(struct TokenCell* element){
    const MathFunction* func = ends_with_any(element->value, FUNCTIONS);
    if (func != NULL && str_len(element->value) == str_len(func->name) && element->next->type == T_LPAR){
        // If the alpha is only made of the function name
        element->type = T_FUNCTION;
        return element->next;
    }

    else if(func != NULL && str_len(element->value) > str_len(func->name) && element->next->type == T_LPAR){
        // If there are other alpha in front of the function
        element->value = remove_end_of_str(element->value, func->name);
        new_element_at(element, str_dup(func->name), T_FUNCTION);
        new_element_at(element, char_to_str('*'), T_OPERAND);
        struct TokenCell* end = implicit_mult_alpha(element);
        return end->next->next->next;
    }
    else if(func != NULL && element->next->type != T_LPAR){
        ERROR("Missing function arguments.");
    }

    else{
        struct TokenCell* end = implicit_mult_alpha(element);
        return end;
    }
}

static const MathFunction* ends_with_any(const char* str, const MathFunction* l){
    if (str == NULL || l == NULL){
        return NULL;
    }

    size_t len_str = str_len(str);

    for (int i = 0; i < FUNCTIONS_LIST_LENGTH; i++){
        if (len_str < str_len((l + i) -> name)){
            continue;
        }
        if (str_ends_with(str, ((l + i)->name)) == 1){
            return l + i;
        }
    }
    
    return NULL;
}

static struct TokenCell* implicit_mult_alpha(struct TokenCell* element){
    // abc -> a*b*c
    if (element == NULL || element->value == NULL){
        return NULL;
    }

    char* original = element->value;
    char* to_edit = original;
    element->value = char_to_str(*to_edit);
    to_edit++;

    struct TokenCell* current = element;
    while (*to_edit != '\0'){
        new_element_at(current, char_to_str('*'), T_MULT);
        current = current->next;

        new_element_at(current, char_to_str(*to_edit), T_ALPHA);
        current = current->next;

        to_edit++;
    }

    free(original);
    return current;
}

static Node* parse_expression(struct TokenCell** current){
    Node* left = parse_term(current);

    while ((*current)->type == T_SUM || (*current)->type == T_SUB){

        struct TokenCell* op = *current;
        *current = (*current)->next;

        Node* right = parse_term(current);

        Node* parent = create_node(op);
        parent->left = left;
        parent->right = right;

        left = parent;
    }
    return left;
}

static Node* parse_term(struct TokenCell** current){
    Node* left = parse_factor(current);

    while ((*current)->type == T_MULT || (*current)->type == T_DIV){

        struct TokenCell* op = *current;
        *current = (*current)->next;

        Node* right = parse_factor(current);

        Node* parent = create_node(op);
        parent->left = left;
        parent->right = right;

        left = parent;
    }

    return left;
}

static Node* parse_factor(struct TokenCell** current){
    if ((*current)->type == T_FUNCTION) {
        struct TokenCell* func = *current;
        *current = (*current)->next;

        if ((*current)->type != T_LPAR) {
            ERROR("Expected opening parenthesis after function.");
        }

        *current = (*current)->next;

        Node* argument = parse_expression(current);

        if ((*current)->type != T_RPAR) {
            ERROR("Expected closing parenthesis after function argument.");
        }

        *current = (*current)->next;

        Node* parent = create_node(func);
        parent->left = argument;

        return parent;
    }

    if ((*current)->type == T_SUB){
        
        struct TokenCell* op = *current;
        *current = (*current)->next;
        Node* operand = parse_factor(current);
        Node* parent = create_node(op);
        parent->left = operand;
        return parent;
    }
    if ((*current)->type == T_NUMBER ||(*current)->type == T_ALPHA) {
        Node* node = create_node(*current);
        *current = (*current)->next;
        return node;
    }

    if ((*current)->type == T_LPAR) {
        *current = (*current)->next;
        Node* node = parse_expression(current);
        if ((*current)->type != T_RPAR) {
            ERROR("Expected closing parenthesis.");
        }

        *current = (*current)->next;
        return node;
    }

    ERROR("Expected a number.");
}

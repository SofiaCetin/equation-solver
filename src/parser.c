#include "parser.h"
#include "error.h"
#include "list.h"
#include "stack.h"
#include "mystr.h"
#include "math_lib.h"
#include <stdlib.h>


int valid_brackets(List l){
    if (l == NULL){
        ERROR("List null");
    }

    Stack* stack = NULL;

    struct TokenCell* current = l->next;
    while (current != l){
        if (current->type == T_LPAR){
            stack = push(stack, *current->value);
        }

        if (current->type == T_RPAR){
            char stack_pop = pop(&stack);
            if (stack_pop == '\0'){
                ERROR("Unopened bracket.");
            }

        }
        current = current->next;
    }
    return peek(stack) == '\0';
}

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

                const MathFunction* func = ends_with_any(current->value, FUNCTIONS);
                if (func != NULL){
                    // If we recognise a function inside the T_ALPHA element
                    if (current->next->type == T_LPAR){
                        // ex ["log" (T_ALPHA), "(" (T_LPAR), ...]
                        char* func_str = get_end_of_str(current->value, func->name);
                        if (str_len(current->value) > str_len(func_str)){
                            /* ex ["alog" (T_ALPHA), "(" (T_LPAR), ...] 
                               -> ["a" (T_ALPHA),"*" (T_OPERATOR), "log" (T_FUNCTION), "(" (T_LPAR), ...] */
                            current->value = remove_end_of_str(current->value, func->name);
                            new_element_at(current, char_to_str('*'), T_OPERAND);
                            new_element_at(current, func_str, T_FUNCTION);
                        }
                        else{
                            /* ex ["log" (T_ALPHA), "(" (T_LPAR), ...] 
                               -> ["log" (T_FUNCTION), "(" (T_LPAR), ...] */
                            current->type = T_FUNCTION;
                        }
                        free(func_str);
                    }
                    else{
                        // ex ["log" (T_ALPHA), "anything but an opening bracket" (...) , ...]
                        ERROR("Missing function argument(s)");
                    }
                }
                else{
                    // If we don't recognise a function inside the T_ALPHA element, each letter inside is treated as a variable
                    if (str_len(current->value) > 1){
                        /* ex ["a" (T_ALPHA), "b" (T_ALPHA), "c"(T_ALPHA)]
                           -> ["a" (T_ALPHA),"*" (T_OPERATOR), "b" (T_ALPHA),"*" (T_OPERATOR), "c"(T_ALPHA)] */
                        struct TokenCell* new = implicit_mult_alpha(current);
                        current = new;

                    }
                    if (current->next->type == T_LPAR || current->next->type == T_NUMBER){
                        /* ex ["x" (T_ALPHA), "(" (T_LPAR), ...] 
                           -> ["x" (T_ALPHA), "*" (T_OPERATOR), "(" (T_LPAR)] */
                        new_element_at(current, char_to_str('*'), T_OPERAND);
                    }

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
                break;

            default:

                ERROR("Unknown token");
        }
        current = current->next;
    }
}

const MathFunction* ends_with_any(const char* str, const MathFunction* l){
    if (str == NULL || l == NULL){
        return NULL;
    }

    size_t len_str = str_len(str);

    for (int i = 0; i < LIST_LENGTH - 1; i++){
        if (len_str < str_len((l + i) -> name)){
            continue;
        }
        if (str_ends_with(str, ((l + i)->name)) == 1){
            return l + i;
        }
    }

    
    return NULL;
}

struct TokenCell* implicit_mult_alpha(struct TokenCell* element){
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
        new_element_at(current, char_to_str('*'), T_OPERAND);
        current = current->next;

        new_element_at(current, char_to_str(*to_edit), T_ALPHA);
        current = current->next;

        to_edit++;
    }

    free(original);
    return current;
}

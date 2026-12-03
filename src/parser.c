#include "parser.h"
#include <stdlib.h>

void classify_tokens(List l){
    if (l == NULL || isListEmpty(l)){
        ERROR("Liste NULL ou vide");
        return;
    }

    struct TokenCell* current = l->next;
    while (current != l){

        if (current->type == 2){
            // Alpha type
            if (current->next->type == 3){
                // If an alpha type is followed by a left parenthesis, it could be a function or a factor
                const MathFunction* func = ends_with_any(current->value, FUNCTIONS);

                if (func != NULL){

                    char* func_str = get_end_of_str(current->value, func->name);
                    struct TokenCell* opening = current->next;
                    current->value = remove_end_of_str(current->value, func->name);
                    opening->value = cons_str(opening->value, func_str);
                    free(func_str);
                    if (current->value[0] == '\0'){
                        delete_element(current);
                        current = opening;
                    }
                    group_func(opening);

                }
            }
            else if (current->next->type != 5 && current->next != l){
                new_element_at(current, "*", 5);
            }
        }
        if (current->type == 1){
            // Number type
            if (current->next->type != 5 && current->next->type != 4 && current->next != l){
                new_element_at(current, "*", 5);
            }
        }

        current = current->next;

    }

}


void group_func(struct TokenCell* element){
    // We expect the list to have a good syntax, especially on parenthesis
    if (element == NULL){
        ERROR("NULL value");
    }

    int l_par = 1;
    int r_par = 0;

    struct TokenCell* current = element->next;

    do {
        if (current == NULL){
            ERROR("Unexpected end of token list");
        }
        if (current->type == 3){
            l_par++;
        }

        if (current->type == 4){
            r_par++;
        }
        element->value = append_str(element->value, current->value);
        struct TokenCell* next = current->next;
        delete_element(current);
        current = next;

    } while(l_par != r_par);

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
#include "parser.h"
#include "error.h"
#include "list.h"
#include "mystr.h"
#include "math_lib.h"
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
                    // Function
                    char* func_str = get_end_of_str(current->value, func->name);
                    if (str_len(current->value) > str_len(func_str)){
                        current->value = remove_end_of_str(current->value, func->name);
                        new_element_at(current, func_str, 8);
                    }
                    else{
                        current->type = 8;
                    }
                }
                else{
                    // Separate each alpha by a multiplication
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
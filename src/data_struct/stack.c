#include "stack.h"
#include "error.h"
#include <stdlib.h>

Stack* push(Stack* top, void* value){
    Stack* new_top = malloc(sizeof(*new_top));
    if (new_top == NULL){
        ERROR("malloc: Failed to create stack.");
    }

    new_top->value = value;
    new_top->next = top;

    return new_top;
}

void* pop(Stack** top){
    if (top == NULL || *top == NULL){
        return NULL;
    }

    Stack* current_top = *top;
    void* res = current_top->value;
    *top = current_top->next;
    free(current_top);
    return res;
}

void* peek(Stack* top){
    if (top == NULL){
        return NULL;
    }
    return top->value;
}

int isStackEmpty(Stack* top){
    return top == NULL;
}

void freeStack(Stack** top){
    if (top == NULL || *top == NULL){
        return;
    }

    Stack* current_top = *top;
    while (current_top != NULL){
        Stack* next = current_top->next;
        free(current_top);
        current_top = next;
    }
    *top = NULL;
}

void show_str_stack(Stack* top){
    if (top == NULL){
        return;
    }
    
    Stack* current = top;
    printf("TOP - ");
    while (current->next != NULL){
        printf("%c->", *(char *)current->value);
        current = current->next;
    }
    printf("%c", *(char *)current->value);
    printf(" - BOTTOM\n");
}

#include "stack.h"
#include "error.h"
#include <stdlib.h>
#include <stdio.h>

Stack* init_stack(char value){
    Stack* res = malloc(sizeof(*res));
    if (res == NULL){
        ERROR("malloc: Failed to create a stack.");
    }
    res->value = value;
    res->next = NULL;
    return res;
}

Stack* push(Stack* top, char value){
    Stack* new_top = malloc(sizeof(*new_top));
    if (new_top == NULL){
        return top;
    }

    new_top->value = value;
    new_top->next = top;

    return new_top;
}

char pop(Stack** top){
    if (top == NULL || *top == NULL){
        return '\0';
    }

    Stack* current_top = *top;
    char res = current_top->value;
    *top = current_top->next;
    free(current_top);
    return res;
}

char peek(Stack* top){
    if (top == NULL){
        return '\0';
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

void show_stack(Stack* top){
    if (top == NULL){
        return;
    }
    
    Stack* current = top;
    printf("TOP - ");
    while (current->next != NULL){
        printf("%c->", current->value);
        current = current->next;
    }
    printf("%c", current->value);
    printf(" - BOTTOM\n");
}

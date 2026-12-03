#include "list.h"
#include "mystr.h"
#include <stdlib.h>
#include <stdio.h>

List new_list(void){
    List l;
    l = malloc(sizeof(*l));
    if (l == NULL){
        return NULL;
    }
    l->type = 0;
    l->value = NULL;
    l->next = l;
    l->prev = l;
    return l;
}

int isListEmpty(List l){
    return l->next == l;
}

void new_element_at(struct TokenCell* element, char* str, Token type){
    if (element == NULL){
        ERROR("NULL element");
    }
    struct TokenCell* to_add = malloc(sizeof(*to_add));
    if (to_add == NULL){
        ERROR("malloc: Failed to create a new element.");
    }

    to_add->type = type;
    char* value = new_empty_str();
    if (value == NULL){
        ERROR("NULL value");
    }
    to_add->value = append_c(value, '*');
    struct TokenCell* tmp = element->next;
    to_add->next = tmp;
    to_add->prev = element;
    element->next = to_add;
    tmp->prev = to_add;
}

void append(List l, char* value, Token type){
    if (l == NULL){
        return;
    }

    struct TokenCell* new = malloc(sizeof(*new));
    if (new == NULL){
        return;
    }
    new->value = value;
    new->type = type;

    new->prev = l->prev;
    new->next = l;

    l->prev->next = new;
    l->prev = new;
}

void show_list(List l){
    if (l == NULL){
        return;
    }
    if (isListEmpty(l)){
        printf("[]");    
        return;
    }

    struct TokenCell* current = l->next;
    printf("[");
    while (current->next != l){
        printf("%s(%u), ", current->value, current->type);
        current = current->next;
    }
    printf("%s(%u)]\n", current->value, current->type);
}

void delete_element(struct TokenCell* element){
    if (element == NULL){
        return;
    }

    struct TokenCell* next = element->next;
    struct TokenCell* prev = element->prev;
    
    prev->next = next;
    next->prev = prev;
    free(element->value);
    free(element);
    element = NULL;
}

void delete_list(List* l){
    if (l == NULL){
        return;
    }
    struct TokenCell* current = (*l)->next;
    while (current != *l){
        struct TokenCell* next = current->next;
        free(current->value);
        free(current);
        current = next;
    }
    free(*l);
    *l = NULL;
}

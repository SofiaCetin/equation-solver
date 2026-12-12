#include <stdlib.h>
#include "tree.h"
#include "error.h"
#include "stack.h"

Node* create_node(struct TokenCell* element){
    Node* node = malloc(sizeof(*node));
    if (node == NULL){
        ERROR("malloc: Failed to create node.");
    }

    node->value = element;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void free_ast(Node* root){
    if (root == NULL){
        return;
    }

    Stack* stack = NULL;
    stack = push(stack, root);

    while (!isStackEmpty(stack)){

        Node* current = pop(&stack);

        if (current->left != NULL){
            stack = push(stack, current->left);
        }

        if (current->right != NULL){
            stack = push(stack, current->right);
        }

        free(current);
    }
}

void print_ast(Node* root) {
    if (root == NULL){
        return;
    }

    printf("[%s", root->value->value);

    if (root->left != NULL) {
        printf(" ");
        print_ast(root->left);
    }

    if (root->right != NULL) {
        printf(" ");
        print_ast(root->right);
    }

    printf("]");
}

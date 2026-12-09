#include "list.h"

typedef struct Node{
    struct TokenCell* value;
    struct Node* left;
    struct Node* right;
}Node;

Node* create_node(struct TokenCell* element);
void free_ast(Node* root);
void print_ast(Node* root);
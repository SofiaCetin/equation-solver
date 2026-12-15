#include "lexer.h"
#include "parser.h"
#include "mystr.h"
#include "solver.h"
#include <stdlib.h>

int main(int argc, char* argv[]){

    if (argc <= 1 || argc > 2){
        printf("usage: ./equation-solver EQUATION");
        return 1;
    }

    char* input = strip(argv[1]);
    List l = pre_tokenization(input);
    free(input);
    if (l == NULL){
        printf("Error: exit with 1");
        exit(1);
    }
    show_list(l);
    tokenization(l);
    show_list(l);
    classify_tokens(l);
    show_list(l);
    Node* root = parse(l);
    print_ast(root);
    Node* new = start_simplify_constants(root, l);
    printf("\n");
    print_ast(new);
    free_ast(new);
    delete_list(&l);


    return 0;
}

#include "lexer.h"
#include "parser.h"
#include "mystr.h"
#include "solver.h"
#include "linear.h"
#include <stdlib.h>

int mode = 0;

int main(int argc, char* argv[]){

    if (argc != 3){
        printf("usage: ./equation-solver MODE(EQU/EXPR) EQUATION/EXPRESSION");
        return 1;
    }

    if (str_cmp(argv[1], "EQU")){
        mode = 0;
    }
    else if(str_cmp(argv[1], "EXPR")){
        mode = 1;
    }
    else{
        printf("usage: ./equation-solver MODE(EQU/EXPR) EQUATION/EXPRESSION");
        return 1;
    }
    char* input = strip(argv[2]);
    printf("FIRST STEP: Lexing\n");
    List l = pre_tokenization(input);
    free(input);
    if (l == NULL){
        printf("Error: exit with 1");
        exit(1);
    }
    printf("DONE: Pre-tokenization(lexing)\n");
    show_list(l);
    printf("SECOND STEP: Tokenization\n");
    tokenization(l);
    printf("DONE: Tokenized list\n");
    show_list(l);
    printf("THIRD STEP: Token precise classification\n");
    classify_tokens(l);
    printf("DONE: Classified tokens and early syntax check.\n");
    show_list(l);
    printf("FOURTH STEP: Parsing\n");
    Node* root = parse(l, mode);
    printf("DONE: Parsing\n");
    print_ast(root);
    printf("\n");
    printf("FIFTH STEP: Simplification\n");
    Node* new = start_simplify_constants(root, l, mode);
    printf("DONE: Simplification\n");
    print_ast(new);
    printf("\n");
    if (mode == 0) {
        printf("SIXTH STEP: Solving\n");
        solve_linear_equation(new);
        printf("DONE: Solving\n");
    }
    printf("LAST STEP: Free\n");
    free_ast(new);
    delete_list(&l);
    printf("DONE: Free\n");
    
    return 0;
}

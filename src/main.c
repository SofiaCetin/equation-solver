#include "lexer.h"
#include "parser.h"
#include "mystr.h"
#include "solver.h"
#include "linear.h"
#include "quadratic.h"
#include <stdlib.h>

int mode;
double range_start, range_end, step;

int main(int argc, char* argv[]){
    if (argc == 3 && str_cmp(argv[1], "EQU")){
        mode = 0;
    }
    else if(argc == 3 && str_cmp(argv[1], "EXPR")){
        mode = 1;
    }
    else if (argc == 6 && str_cmp(argv[1], "EVAL")){
        range_start = string_to_double(argv[3]);
        range_end = string_to_double(argv[4]);
        step = string_to_double(argv[5]);
        mode = 2;
    }
    else{
        printf("usages:\n\n"
                "- Expression calculator: ./equation-solver EXPR <\"your_expression\">\n"
                "- Equation solving: ./equation-solver EQU <\"your_equation\">\n"
                "- Expression evaluator: ./equation-solver EVAL <\"your_expression_with_a_variable\"> <range_start> <range_end> <step>");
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
    // EXPR and EVAL modes have the same way to parse
    Node* root = parse(l, mode == 0 ? 0 : 1);
    printf("DONE: Parsing\n");
    print_ast(root);
    printf("\n");

    printf("FIFTH STEP: Simplification\n");
    Node* new = start_simplify_constants(root, l, mode == 0 ? 0 : 1);
    printf("DONE: Simplification\n");
    print_ast(new);
    printf("\n");

    if (mode == 0){
        printf("FINAL STEP: Solving\n");
        solve_equ(new);
        printf("DONE: Solving\n");
    }

    if (mode == 1){
        if (str_cmp(new->value->value, "-")){
            printf("Result: %s %g\n", new->value->value, string_to_double(new->left->value->value));
        }
        else{
            printf("Result: %g\n", string_to_double(new->value->value));
        }
    }

    if (mode == 2){
        printf("FINAL STEP: Evaluation\n");
        for (double xi = range_start; xi <= range_end; xi += step){
            int skip = 0;
            double y = evaluate(new, xi, &skip);
            if (skip)
                continue;
            printf("x = %g\t f(x) = %g\n", xi, y);
        }
        printf("DONE: Evaluation\n");
    }
    printf("LAST STEP: Free\n");
    free_ast(new);
    delete_list(&l);
    printf("DONE: Free\n");
    
    return 0;
}

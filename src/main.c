#include "lexer.h"
#include "parser.h"
#include "mystr.h"
#include <stdlib.h>
#include <stdio.h>

int main(void){

    char* input = strip("sin(cos(2)+tan(3*4))-log(5)=0");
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
    delete_list(&l);


    return 0;
}
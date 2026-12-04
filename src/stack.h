#ifndef STACK_H_
#define STACK_H_


typedef struct Stack{
    char value;
    struct Stack* next;
}Stack;

Stack* push(Stack* top, char value);
void show_stack(Stack* stack);
char pop(Stack** top);
char peek(Stack* top);
int isStackEmpty(Stack* top);
void freeStack(Stack** top);

#endif
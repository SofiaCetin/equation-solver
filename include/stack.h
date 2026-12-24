#ifndef STACK_H_
#define STACK_H_

typedef struct Stack{
    void* value;
    struct Stack* next;
}Stack;

Stack* push(Stack* top, void* value);
void show_str_stack(Stack* stack);
void* pop(Stack** top);
void* peek(Stack* top);
int isStackEmpty(Stack* top);
void freeStack(Stack** top);

#endif

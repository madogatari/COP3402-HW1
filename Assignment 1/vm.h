#ifndef VM_H
#define VM_H

#define MAX_STACK_HEIGHT 2048
#define MAX_CODE_LENGTH 512

typedef struct inst
{
    // opcode
    int op;
    // m
    int m;
}inst;

typedef struct stack
{
    // base pointer
    int BP;
    // stack pointer
    int SP;
    // program counter
    int PC;

    int display;

    int loop; 

    int stackArray[MAX_STACK_HEIGHT];

}stack;

stack init(stack s);
void process(stack *s, inst * in);

#endif




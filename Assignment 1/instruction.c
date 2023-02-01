#include <stdio.h>
#include <stdlib.h>
#include "instruction.h"
#include "vm.h"

void printTrace(stack s, inst in){
    char opCode[28][4] ={"L", "LIT","RTN","CAL","POP","PSI","PRM","STO"
                        ,"INC","JMP","JPC","CHO","CHI","HTL","NDB"
                        ,"NEG","ADD","SUB","MUL","DIV","MOD","EQL"
                        ,"NEQ","LSS","LEQ","GTR", "GEQ","PSP"};

    printf("==> addr: %d   %s  %d\n", s.PC + 1, opCode[in.op], in.m);
}

// prints array of instructions
void printInstruction(inst *arr, int counter)
{
    char opCode[28][4] ={ "L","LIT","RTN","CAL","POP","PSI","PRM","STO"
                        ,"INC","JMP","JPC","CHO","CHI","HTL","NDB"
                        ,"NEG","ADD","SUB","MUL","DIV","MOD","EQL"
                        ,"NEQ","LSS","LEQ","GTR", "GEQ","PSP"};

    printf("Addr  OP    M\n");

    for (int i = 0; i < counter; i++)
    {
        printf("%-5d %-5s %-5d\n", i, opCode[arr[i].op], arr[i].m);
    }

    printf("Tracing ...\n");

    // EMPTY STACK PRINt
    printf("PC: %d BP: %d SP: %d\n", 0, 0, 0);
    printf("stack: \n");
}

void printStack(stack s)
{
    printf("PC: %d BP: %d SP: %d\n", s.PC + 1, s.BP, s.SP);
    printf("stack: ");
    for (int i = s.BP; i < s.SP; i++)
    {
        printf("S[%d]: %d ", i, s.stackArray[i]);
    }
    printf("\n");

}

// literall push
void lit(stack *s, int m)
{
    s->stackArray[s->SP] = m;
    s->SP += 1;
}

// return 
void rtn(stack *s)
{
    if (s->SP - 2 < 0)
    {
        printf("Trying to pop an empty stack!\n");
        exit(0);
    }

    s->PC = s->stackArray[s->SP - 1];
    s->BP = s->stackArray[s->SP - 2];
    s->SP = s->SP - 2;
}

// calls at code 
void cal(stack *s, int m)
{
    s->stackArray[s->SP] = s->BP;
    s->stackArray[s->SP + 1] = s->PC;
    s->BP = s->SP;
    s->SP = s->SP + 2;
    s->PC = m;
}
// POP
void pop(stack *s)
{
    s->SP = s->SP - 1;
}

void psi(stack *s)
{
    s->stackArray[s->SP - 1] = s->stackArray[s->stackArray[s->SP - 1]];
}

void prm(stack *s, int m)
{
    s->stackArray[s->SP] = s->stackArray[s->BP - m];
    s->SP = s->SP + 1;
}

void sto(stack *s, int m)
{
    s->stackArray[s->stackArray[s->SP - 1] + m] = s->stackArray[s->SP - 2];
    s->SP = s->SP - 2;
}

void inc (stack *s, int m)
{
    s->SP = s->SP + m;
}

void jmp (stack *s)
{
    s->PC = s->stackArray[s->SP - 1] - 1;
    s->SP = s->SP - 1;
}

void jpc (stack *s, int m)
{
    if (s->stackArray[s->SP -1] != 0)
    {
        s->PC = m;
    }
    s->SP = s->SP - 1;
}

void cho(stack *s)
{
    putc(s->stackArray[s->SP - 1], stdout);
    s->SP = s->SP - 1;
}

void chi(stack *s)
{
    s->stackArray[s->SP] = getc(stdin);
    s->SP = s->SP + 1;
}
// halt
void hlt(stack *s)
{
    s->loop = 0;
}
// stops printing
void ndb(stack *s)
{
    s->display = 0;
}

// 14
// flip sign
void neg(stack *s)

{
    s->stackArray[s->SP -1] = -s->stackArray[s->SP - 1];
}

void add(stack *s)
{
    s->stackArray[s->SP - 2] = s->stackArray[s->SP - 1] + s->stackArray[s->SP - 2];
    s->SP = s->SP - 1;
}
// subtraction 
void sub(stack *s)
{
    s->stackArray[s->SP - 2] = s->stackArray[s->SP - 1] - s->stackArray[s->SP - 2];
    s->SP = s->SP - 1;

}
// multiplication op
void mul(stack *s)
{
    s->stackArray[s->SP - 2] = s->stackArray[s->SP - 1] * s->stackArray[s->SP - 2];
    s->SP = s->SP - 1;
    
}
// division op
void DIV(stack *s)
{
    if (s->stackArray[s->SP - 2] == 0)
    {
        printf("Divisor is zero in DIV instruction!");
        s->loop = 0;
    }
    s->stackArray[s->SP - 2] = s->stackArray[s->SP - 1] / s->stackArray[s->SP - 2];
    s->SP = s->SP - 1;
}
// mod op
void mod(stack *s)
{
    if (s->stackArray[s->SP - 2] == 0)
    {
        printf("Divisor is zero in DIV instruction!");
        s->loop = 0;
    }
    s->stackArray[s->SP - 2] = s->stackArray[s->SP - 1] % s->stackArray[s->SP - 2];
    s->SP = s->SP - 1;
}
// equals
void eql(stack *s)
{
    s->stackArray[s->SP - 2] = s->stackArray[s->SP - 1] == s->stackArray[s->SP - 2];
    s->SP = s->SP - 1;
}
// notequasl
void neq(stack *s)
{
    s->stackArray[s->SP - 2] = s->stackArray[s->SP - 1] != s->stackArray[s->SP - 2];
    s->SP = s->SP - 1;
}
// less
void lss(stack *s)
{
    s->stackArray[s->SP - 2] = s->stackArray[s->SP - 1] < s->stackArray[s->SP - 2];
    s->SP = s->SP - 1;
}

void leq(stack *s)
{
    s->stackArray[s->SP - 2] = s->stackArray[s->SP - 1] <= s->stackArray[s->SP - 2];
    s->SP = s->SP - 1;
}


void gtr(stack *s)
{
    s->stackArray[s->SP - 2] = s->stackArray[s->SP - 1] > s->stackArray[s->SP - 2];
    s->SP = s->SP - 1;
}
// greater than or equals
void geq(stack *s)
{
    s->stackArray[s->SP - 2] = s->stackArray[s->SP - 1] >= s->stackArray[s->SP - 2];
    s->SP = s->SP - 1;
}

void psp(stack *s)
{
    s->stackArray[s->SP] = s->SP;
    s->SP = s->SP + 1;
}









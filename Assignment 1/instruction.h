#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include "vm.h"

void printInstruction(inst *arr, int counter);
void printStack(stack s);
void printTrace(stack s, inst in);


//op 1-14
void lit(stack *s, int op);
void rtn(stack *s);
void cal(stack *s, int m);
void pop(stack *s);
void psi(stack *s);
void prm(stack *s, int m);
void sto(stack *s, int m);
void inc (stack *s, int m);
void jmp (stack *s);
void jpc (stack *s, int m);
void cho(stack *s);
void chi(stack *s);
void hlt(stack *s);
void ndb(stack *s);

// op 15-27
void neg(stack *s);
void add(stack *s);
void sub(stack *s);
void mul(stack *s);
void DIV(stack *s);
void mod(stack *s);
void eql(stack *s);
void neq(stack *s);
void lss(stack *s);
void leq(stack *s);
void gtr(stack *s);
void geq(stack *s);
void psp(stack *s);

#endif
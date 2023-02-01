#include <stdio.h>
#include "vm.h"
#include "instruction.h"

#define MAX_STACK_HEIGHT 2048
#define MAX_CODE_LENGTH 512

// Run and Process Instruction

stack init(stack s)
{
    // base pointer
    s.BP = 0;
    // stack pointer
    s.SP = 0;
    // Program Counter
    s.PC = -1;

    s.loop = 1;
    s.display = 1;

    
    return s;
}

void process(stack *s, inst * in)
{

    switch (in[s->PC].op)
    {
    case 1:
        // PUSH
        lit(s, in[s->PC].m);
        break;
    case 2:
        // return
        rtn(s);
        break;
    case 3:
        // CALL
        cal(s, in[s->PC].m);
        break;
    case 4:
        // POP
        pop(s);
        break;
    
    case 5:
        // POP
        psi(s);
        break;

    case 6:
        // POP
        prm(s, in[s->PC].m);
        break;

    case 7:
        // POP
        prm(s, in[s->PC].m);
        break;

    case 8:

        inc(s, in[s->PC].m);
        break;
    
    case 9:

        jmp(s);
        break;
    
    case 10:
        jpc(s, in[s->PC].m);
        break;

    case 11:
        cho(s);
        break;

    case 12:
        chi(s);
        break;

    case 13:
        hlt(s);
        break;

    case 14:
        ndb(s);
        break;

    case 15: 
        neg(s);
        break;

    case 16:
        add(s);
        break;
    
    case 17:
        sub(s);
        break;

    case 18:
        mul(s);
        break;

    case 19:
        DIV(s);
        break;  
    
    case 20:
        mod(s);
        break;

    case 21:
        eql(s);
        break;
    case 22:
        neq(s);
        break;
    case 23:
        lss(s);
        break;
    
    case 24:
        leq(s);
        break;
    
    case 25:
        gtr(s);
        break;
    
    case 26:
        geq(s);
        break;
    
    case 27:
        psp(s);
        break;

    default:
        printf("Op Code not valid\n");
        break;
    }
}

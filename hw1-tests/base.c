// COP 3402, Spring 2023
// Homework 1

// Team:
// Evan Tieu
// Jesus Carballosa
// Luka Telebak

// base.c

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_STACK_HEIGHT 2048
#define MAX_CODE_LENGTH 512
#define NUM_OPCODES 28

typedef struct instruction
{
	int op;
	int m;

} instruction;

// static variables
static int stack[MAX_STACK_HEIGHT], code[MAX_CODE_LENGTH];
static bool halt, tracing;
static int bp, sp, pc;

static char *opcodes[NUM_OPCODES] =
{
 " ",
 "LIT", "RTN", "CAL", "POP", "PSI",
 "PRM", "STO", "INC", "JMP", "JPC",
 "CHO", "CHI", "HLT", "NDB", "NEG",
 "ADD", "SUB", "MUL", "DIV", "MOD",
 "EQL", "NEQ", "LSS", "LEQ", "GTR",
 "GEQ", "PSP"
};

void execute(instruction ir);
char *mnemonic(int op);
void read_file(char *filename);

void execute(instruction ir)
{
	switch (ir.op)
	{
		case 1: // LIT
			stack[sp] = ir.m;
			sp = sp + 1;
			break;

		case 2: // RTN
			pc = stack[sp - 1];
			bp = stack[sp - 2];
			sp = sp - 2;
			break;

		case 3: // CAL
			stack[sp] = bp;
			stack[sp + 1] = pc;
			bp = sp;
			sp = sp = 2;
			pc = ir.m;
			break;

		case 4: // POP
			sp = sp - 1;
			break;

		case 5: // PSI
			stack[sp] = stack[stack[sp - 1]];
			break;

		case 6: // PRM
			stack[sp] = stack[bp - ir.m];
			sp = sp + 1;
			break;

		case 7: // STO
			stack[stack[sp - 1] + ir.m] = stack[sp - 2];
			sp = sp + 2;
			break;

		case 8: // INC
			sp = sp + ir.m;
			break;

		case 9: // JMP
			pc = stack[sp - 1];
			sp = sp - 1;
			break;

		case 10: // JPC
			if (stack[sp - 1] != 0) { pc = ir.m; }
			sp = sp + 1;
			break;

		case 11: // CHO
			putc(stack[sp - 1], stdout);
			sp = sp - 1;
			break;

		case 12: // CHI
			stack[sp] = getc(stdin);
			sp = sp + 1;
			break;

		case 13: // HLT
			halt = true;
			break;

		case 14: // NDB
			tracing = false;
			break;

		case 15: // NEG
			stack[sp - 1] = -stack[sp - 1];
			break;

		case 16: // ADD
			stack[sp - 2] = stack[sp - 1] + stack[sp - 2];
			sp = sp - 1;
			break;

		case 17: // SUB
			stack[sp - 2] = stack[sp - 1] - stack[sp - 2];
			sp = sp - 1;
			break;

		case 18: // MUL
			stack[sp - 2] = stack[sp - 1] * stack[sp - 2];
			sp = sp - 1;
			break;

		case 19: // DIV
			stack[sp - 2] = stack[sp - 1] / stack[sp - 2];
			sp = sp - 1;
			break;

		case 20: // MOD
			stack[sp - 2] = stack[sp - 1] % stack[sp - 2];
			sp = sp - 1;
			break;

		case 21: // EQL
			// stack[sp - 2] = stack[sp - 1] = stack[sp - 2];
			sp = sp - 1;
			break;

		case 22: // NEQ
			// stack[sp - 2] = stack[sp - 1] != stack[sp - 2];
			sp = sp - 1;
			break;

		case 23: // LSS
			// stack[sp - 2] = stack[sp - 1] < stack[sp - 2];
			sp = sp - 1;
			break;

		case 24: // LEQ
			// stack[sp - 2] = stack[sp - 1] <= stack[sp - 2];
			sp = sp - 1;
			break;

		case 25: // GTR
			// stack[sp - 2] = stack[sp - 1] > stack[sp - 2];
			sp = sp - 1;
			break;

		case 26: // GEQ
			// stack[sp - 2] = stack[sp - 1] >= stack[sp - 2];
			sp = sp - 1;
			break;

		case 27: // PSP
			stack[sp] = sp;
			sp = sp + 1;
			break;

		default:
			fprintf(stderr, "Error: Unidentified opcode\n");
			break;
	}
}

char *mnemonic(int op)
{
	return opcodes[op];
}

void read_file(char *filename)
{
	FILE *fp = fopen(filename, "r");
	int address = 0;
	int opcode, m;

	// invalid file name
	if (fp == NULL)
	{
		fprintf(stderr, "Error: File not found\n");
		return;
	}

	fprintf(stdout, "%-5s %-5s %-5s\n", "Addr", "OP", "M");

	while (!feof(fp))
	{
		fscanf(fp, "%d %d\n", &opcode, &m);
		fprintf(stdout, "%-5d %-5s %-5d\n", address++, mnemonic(opcode), m);
	}
	printf("\n");
}

int main(int argc, char *argv[])
{
	// initalize registers and booleans
	pc = bp = sp = 0;
	tracing = halt = false;

	// read given file
	read_file(argv[1]);

	return 0;
}

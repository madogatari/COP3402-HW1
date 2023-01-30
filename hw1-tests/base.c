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
static int stack[MAX_STACK_HEIGHT];
static bool halt, tracing;
static int bp, sp, pc;

// list of mnemonics based on the opcode number
static char *opcodes[NUM_OPCODES] =
{
 "XXX",
 "LIT", "RTN", "CAL", "POP", "PSI",
 "PRM", "STO", "INC", "JMP", "JPC",
 "CHO", "CHI", "HLT", "NDB", "NEG",
 "ADD", "SUB", "MUL", "DIV", "MOD",
 "EQL", "NEQ", "LSS", "LEQ", "GTR",
 "GEQ", "PSP"
};

void execute(instruction ir);
char *mnemonic(int op);
int read_file(char *filename, instruction *ir);
void print_state();

// executes the instruction based on the opcode
void execute(instruction ir)
{
	++pc;

	if (tracing)
		fprintf(stdout, "%-5s %-5d\n", mnemonic(ir.op), ir.m);

	switch (ir.op)
	{
		case 1: // LIT
			stack[sp] = ir.m;
			sp = sp + 1;
			break;

		case 2: // RTN
			if (sp - 2 < 0)
			{
				halt = true; tracing = false;

				fflush(stdout);
				fprintf(stderr, "Trying to pop an empty stack!\n");
				break;
			}

			pc = stack[sp - 1];
			bp = stack[sp - 2];
			sp = sp - 2;
			break;

		case 3: // CAL
			stack[sp] = bp;
			stack[sp + 1] = pc;
			bp = sp;
			sp = sp + 2;
			pc = ir.m;
			break;

		case 4: // POP
			sp = sp - 1;
			break;

		case 5: // PSI
			stack[sp - 1] = stack[stack[sp - 1]];
			break;

		case 6: // PRM
			stack[sp] = stack[bp - ir.m];
			sp = sp + 1;
			break;

		case 7: // STO
			stack[stack[sp - 1] + ir.m] = stack[sp - 2];
			sp = sp - 2;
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
			sp = sp - 1;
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
			stack[sp - 1] = (-1 * stack[sp - 1]);
			break;

		case 16: // ADD
			stack[sp - 2] = (stack[sp - 1] + stack[sp - 2]);
			sp = sp - 1;
			break;

		case 17: // SUB
			stack[sp - 2] = (stack[sp - 1] - stack[sp - 2]);
			sp = sp - 1;
			break;

		case 18: // MUL
			stack[sp - 2] = (stack[sp - 1] * stack[sp - 2]);
			sp = sp - 1;
			break;

		case 19: // DIV
			if (stack[sp - 2] == 0)
			{
				halt = true; tracing = false;

				fflush(stdout);
				fprintf(stderr, "Divisor is zero in DIV instruction!\n");
				break;
			}

			stack[sp - 2] = (stack[sp - 1] / stack[sp - 2]);
			sp = sp - 1;
			break;

		case 20: // MOD
			if (stack[sp - 2] == 0)
			{
				halt = true; tracing = false;

				fflush(stdout);
				fprintf(stderr, "Modulus is zero in MOD instruction!\n");
				break;
			}

			stack[sp - 2] = (stack[sp - 1] % stack[sp - 2]);
			sp = sp - 1;
			break;

		case 21: // EQL
			stack[sp - 2] = (stack[sp - 1] == stack[sp - 2]);
			sp = sp - 1;
			break;

		case 22: // NEQ
			stack[sp - 2] = (stack[sp - 1] != stack[sp - 2]);
			sp = sp - 1;
			break;

		case 23: // LSS
			stack[sp - 2] = (stack[sp - 1] < stack[sp - 2]);
			sp = sp - 1;
			break;

		case 24: // LEQ
			stack[sp - 2] = (stack[sp - 1] <= stack[sp - 2]);
			sp = sp - 1;
			break;

		case 25: // GTR
			stack[sp - 2] = (stack[sp - 1] > stack[sp - 2]);
			sp = sp - 1;
			break;

		case 26: // GEQ
			stack[sp - 2] = (stack[sp - 1] >= stack[sp - 2]);
			sp = sp - 1;
			break;

		case 27: // PSP
			stack[sp] = sp;
			sp = sp + 1;
			break;

		default:
			fflush(stdout);
			fprintf(stderr, "Invalid opcode\n");
			break;
	}
}

// returns a mnemonic for a given opcode
char *mnemonic(int op)
{
	return opcodes[op];
}

// reads a given instruction file and prints out the contents
// and returns the number of instructions read
int read_file(char *filename, instruction *ir)
{
	FILE *fp = fopen(filename, "r");
	int address = 0;
	int opcode, m;

	// invalid file name
	if (fp == NULL)
	{
		fprintf(stderr, "Error: File not found\n");
		return -1;
	}

	// print header
	fprintf(stdout, "%-5s %-5s %-5s\n", "Addr", "OP", "M");

	// print contents of text file (instructions)
	// put the instructions into instruction array
	while (!feof(fp))
	{
		fscanf(fp, "%d %d\n", &opcode, &m);

		ir[address].op = opcode;
		ir[address].m = m;

		fprintf(stdout, "%-5d %-5s %-5d\n", address++, mnemonic(opcode), m);
	}

	return address;
}

void print_state()
{
	fprintf(stdout, "PC: %d BP: %d SP: %d\n", pc, bp, sp);
	fprintf(stdout, "stack: ");

	for (int i = bp; i < sp; ++i)
		fprintf(stdout, "S[%d]: %d ", i, stack[i]);

	printf("\n");
}

int main(int argc, char *argv[])
{
	// initalize variables
	pc = bp = sp = 0;
	tracing = true;
	halt = false;

	int count = 0;
	instruction instructions[MAX_CODE_LENGTH];

	// read given file and receive
	// the number of instructions read
	count = read_file(argv[1], instructions);

	// instructions array
	// printf("\nlist of instr\n");
	// for (int i = 0; i < count; ++i)
	// 	printf("%d %d %d\n", i, instructions[i].op, instructions[i].m);
	// printf("\n");

	// begin tracing the instructions
	fprintf(stdout, "Tracing ...\n");

	print_state();

	while (!halt)
	{
		if (tracing)
			fprintf(stdout, "==> addr: %-6d", pc);

		execute(instructions[pc]);

		if (tracing)
			print_state();
	}

	return 0;
}

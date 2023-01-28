// COP 3402, Spring 2023
// Homework 1

// Team:
// Evan Tieu
// Jesus Carballosa
// Luka Telebak

// base.c

#include <stdio.h>
#include <stdlib.h>

#define MAX_STACK_HEIGHT 2048
#define MAX_CODE_LENGTH 512

int main(int argc, char const *argv[])
{
	static int code[MAX_CODE_LENGTH], stack[MAX_STACK_HEIGHT];

	int bp = 0, sp = 0, pc = 0, addr = 0;
 	char buffer;


	FILE *fp = fopen(argv[1], "r");

	if (fp)
	{
		printf("addr  OP   M\n");
		while (!feof(fp))
		{
			buffer = fgetc(fp);
			printf("%c", buffer);
		}
		printf("\n");
	}

	else
	{
		fprintf(stderr, "Error: File not found\n");
		return 1;
	}

	fclose(fp);
	return 0;
}

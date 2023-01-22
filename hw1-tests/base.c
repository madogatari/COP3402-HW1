// COP 3402, Spring 2023
// Homework 1

// Team:
// Evan Tieu
// Jesus Carballosa
// Luka Telebak

// base.c

#include <stdio.h>
#include <stdlib.h>

// run machine on file
extern void machine(const char *filename);

// print usage message on stderr, exit
extern void usage();

int int main(int argc, char const *argv[])
{
	const char *cmdname = argv[0];
	--argc;

	if (argc == 1 && argv[1][0] != '-')
		usage();

	machine(argv[1]);

	return EXIT_SUCCESS;
}

// COP 3402, Spring 2023
// Homework 1

// Team:
// Evan Tieu
// Jesus Carballosa
// Luka Telebak

// instruction.c

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
	int 1; // literal push
	int n;
} lit;

typedef struct
{
	int 2; // return from subroutine
} rtn;

typedef struct
{
	int 3; // call procedure
	int p;
} cal;

typedef struct
{
	int 4; // pop the top of stack
	int m;
} pop;

typedef struct
{
	int 5; // push element at address onto stack
	int o;
} psi;

typedef struct
{
	int 6; // push parameter onto stack
	int o;
} prm;

typedef struct
{
	int 7; // store
	int o;
} sto;

typedef struct
{
	int 8; // allocate m locals
	int m;
} inc;

typedef struct
{
	int 9; // jump to address and pop
} jmp;

typedef struct
{
	int 10; // jump conditionally
} jpc;

typedef struct
{
	int 11; // pop character to stdout
} cho;

typedef struct
{
	int 12; // read character from stdin
} chi;

typedef struct
{
	int 13; // halt
} hlt;

typedef struct
{
	int 14; // stop debug print
} ndb;

typedef struct
{
	int 15; // top * -1
} neg;

typedef struct
{
	int 16; // top + 2nd
} add;

typedef struct
{
	int 17; // top - 2nd
} sub;

typedef struct
{
	int 18; // top * 2nd
} mul;

typedef struct
{
	int 19; // top / 2nd
} div;

typedef struct
{
	int 20; // top % 2nd
} mod;

typedef struct
{
	int 21; // top == 2nd
} eql;

typedef struct
{
	int 22; // top != 2nd
} neq;

typedef struct
{
	int 23; // top < 2nd
} lss;

typedef struct
{
	int 24; // top <= 2nd
} leq;

typedef struct
{
	int 25; // top > 2nd
} gtr;

typedef struct
{
	int 26; // top >= 2nd
} geq;

typedef struct
{
	int 27; // push address onto stack
} psp;

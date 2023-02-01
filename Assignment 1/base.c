#include <stdio.h>
#include <stdlib.h>
#include "vm.h"
#include "instruction.h"


int main(int argc, char **argv)
{
    char *fileName = argv[1];

    FILE *txtFile = fopen(fileName, "r");

    if (fileName == NULL)
    {
        printf("Input file not found");
        exit(0);
    }

    // saving instructions to array of instructions
    int counter = 0;
    inst in[MAX_CODE_LENGTH];
    do
    {
            if (feof(txtFile))
            {
                break;
            }
            fscanf(txtFile, "%d %d\n", &in[counter].op, &in[counter].m);
            counter += 1;            

    } while (1);

    fclose(txtFile);

    // printing instructions
    printInstruction(in, counter);
    stack s;
    s = init(s);

    // processing instructions
    while (s.loop == 1)
    {

        
        if (s.display == 1)
        {
            printTrace(s, in[s.PC+1]);

        }
        s.PC += 1;
        process(&s, in);

        if (s.display == 1)
        {
            printStack(s);
            
        }
    }

}

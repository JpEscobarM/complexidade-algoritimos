#include <stdio.h>
#include <stdlib.h>
#include <backtracking.h>

int main(void)
{
    printf("Hello, World!\n");

    State state;
    int line=4,column=4;
    initState(&state,line,column);

  backtracking(&state);

    return 0;
}
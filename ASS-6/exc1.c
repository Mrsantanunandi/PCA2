#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    char *tem[]={"/home/santanu-nandi/exec-function-OS-lab/LAB PROGRAM", "hello", "world", NULL};

    printf("I am parent pid %d\n", getpid());

    system("gcc code.c -o exc1");

    // execl(path, arg0, arg1, arg2, ..., NULL)
    execl(tem[0], tem[0], tem[1], tem[2], NULL);

    // only runs if execl fails
    perror("execl failed");
    return 1;
}


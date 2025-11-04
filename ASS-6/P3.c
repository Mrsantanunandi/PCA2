#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

int main()
{
    printf("Parent PID = %d\n", getpid());

    pid_t p = fork();
    if (p == -1)
    {
        perror("fork unsuccessful");
        return EXIT_FAILURE;
    }
    else if (p == 0) // Child process
    {
        pid_t ppid = getppid();
        sleep(2);
        printf("Child process PID = %d, PPID = %d\n", getpid(), getppid());
        fflush(stdout);

        sleep(2);
        printf("Child sending SIGSTOP to parent...\n");
        kill(ppid, SIGSTOP);

        sleep(5);
        printf("Child sending SIGCONT to parent...\n");
        kill(ppid, SIGCONT);

        sleep(2);
        printf("Child sending SIGKILL to parent...\n");
        kill(ppid, SIGKILL);

        printf("Child exiting...\n");
        exit(0);
    }
    else // Parent process
    {
        printf("Waiting for child actions...\n");
        int x = 1;

        // Optional: handle signals gracefully
        signal(SIGSTOP, SIG_DFL);
        signal(SIGCONT, SIG_DFL);

        while (1)
        {
            printf("%d s\n", x);
            fflush(stdout);
            x++;
            sleep(1);
        }
    }

    return 0;
}


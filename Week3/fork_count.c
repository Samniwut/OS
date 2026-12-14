/* fork_count.c — call fork() n times in a row
 * and count the resulting processes */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
    int n = (argc > 1) ? atoi(argv[1]) : 3;

    for (int i = 0; i < n; i++)
        fork();

    printf("hello from pid=%d (ppid=%d)\n", getpid(), getppid());
    while (wait(NULL) > 0)         /* reap all own children */
        ;
    return 0;
}

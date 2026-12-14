/* fork_basic.c — fork() returns different values in parent and
 * child, and each side has its own copy of variables */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{
    int x = 10;
    pid_t pid = fork();

    if (pid < 0) {                 /* fork failed */
        perror("fork");
        exit(1);
    } else if (pid == 0) {         /* child */
        x += 5;
        printf("[child ] pid=%d ppid=%d x=%d\n",
               getpid(), getppid(), x);
    } else {                       /* parent: pid = child PID */
        wait(NULL);
        x -= 5;
        printf("[parent] pid=%d child=%d x=%d\n", getpid(), pid, x);
    }
    return 0;
}

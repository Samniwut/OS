/* zombie.c — child exits at once but parent does not
 * call wait() yet, so the child stays a zombie (state Z) */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#ifndef ZSEC
#define ZSEC 30                    /* seconds the child stays a zombie */
#endif

int main(void)
{
    setvbuf(stdout, NULL, _IOLBF, 0);
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }
    if (pid == 0) {
        printf("child %d: exiting now\n", getpid());
        exit(3);
    }

    printf("parent %d: child %d is a zombie for %d s\n",
           getpid(), pid, ZSEC);
    printf("try: ps -o pid,ppid,stat,cmd -p %d\n", pid);
    sleep(ZSEC);

    int status;
    /* reap: removes the child from the process table */
    waitpid(pid, &status, 0);
    printf("parent: reaped child, exit code=%d\n",
           WEXITSTATUS(status));
    sleep(10);                     /* check again: zombie gone */
    return 0;
}

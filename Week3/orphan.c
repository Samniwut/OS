/* orphan.c — parent exits first, so the child becomes an
 * orphan and is adopted by init/systemd or a subreaper */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    /* line-buffered even when stdout is a pipe */
    setvbuf(stdout, NULL, _IOLBF, 0);
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }
    if (pid > 0) {
        printf("parent %d: child is %d, exiting in 1 s\n",
               getpid(), pid);
        sleep(1);                  /* let child print old PPID */
        exit(0);
    }

    printf("child %d: my parent is %d\n", getpid(), getppid());
    sleep(3);                      /* parent exits meanwhile */
    printf("child %d: now my parent is %d\n", getpid(), getppid());
    sleep(20);                     /* time to inspect with ps */
    return 0;
}

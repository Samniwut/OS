/* multi_wait.c — create several children with different exit
 * codes; parent reaps them in the order they finish */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define N 4

int main(void)
{
    for (int i = 0; i < N; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            exit(1);
        }
        if (pid == 0) {
            sleep(N - i);          /* later child ends first */
            printf("  child #%d pid=%d done\n", i, getpid());
            exit(10 + i);
        }
        printf("parent created child #%d pid=%d\n", i, pid);
        /* flush before next fork so children do not
           inherit (and reprint) buffered output */
        fflush(stdout);
    }

    int status;
    pid_t done;
    while ((done = waitpid(-1, &status, 0)) > 0)
        if (WIFEXITED(status))
            printf("reaped pid=%d exit code=%d\n",
                   done, WEXITSTATUS(status));
    return 0;
}

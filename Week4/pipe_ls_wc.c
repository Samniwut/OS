/* pipe_ls_wc.c : emulate ls -l /usr/bin | wc -l
   using pipe(), fork(), dup2() and execlp() */
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int fd[2];
    if (pipe(fd) == -1) { perror("pipe"); return 1; }

    if (fork() == 0) {            /* child 1: ls writes to pipe */
        dup2(fd[1], STDOUT_FILENO);   /* stdout -> write end */
        close(fd[0]); close(fd[1]);
        execlp("ls", "ls", "-l", "/usr/bin", (char *)NULL);
        perror("execlp ls"); _exit(127);
    }
    if (fork() == 0) {            /* child 2: wc reads from pipe */
        dup2(fd[0], STDIN_FILENO);    /* stdin <- read end */
        close(fd[0]); close(fd[1]);
        execlp("wc", "wc", "-l", (char *)NULL);
        perror("execlp wc"); _exit(127);
    }
    /* parent must close both ends, otherwise wc never sees EOF */
    close(fd[0]); close(fd[1]);
    wait(NULL); wait(NULL);
    return 0;
}

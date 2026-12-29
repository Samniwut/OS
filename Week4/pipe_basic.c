/* pipe_basic.c : parent sends messages to its child
   through an ordinary pipe */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define BUF 128

int main(void) {
    int fd[2];               /* fd[0] = read end, fd[1] = write end */
    if (pipe(fd) == -1) { perror("pipe"); return 1; }

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {          /* child: reader only */
        close(fd[1]);
        char buf[BUF];
        ssize_t n;
        while ((n = read(fd[0], buf, sizeof buf - 1)) > 0) {
            buf[n] = '\0';
            printf("[child %d] got %zd bytes: %s", getpid(), n, buf);
        }
        /* read() returns 0 (EOF) once ALL write ends are closed */
        close(fd[0]);
        return 0;
    }

    close(fd[0]);            /* parent: writer only */
    const char *msg[] = { "hello from parent\n",
                          "pipe is one-way\n", "bye\n" };
    for (int i = 0; i < 3; i++)
        if (write(fd[1], msg[i], strlen(msg[i])) == -1)
            perror("write");
    close(fd[1]);            /* closing write end = EOF for child */
    wait(NULL);
    printf("[parent %d] child finished\n", getpid());
    return 0;
}

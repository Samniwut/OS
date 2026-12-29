/* pipe_capacity.c : measure pipe capacity by writing
   1 byte at a time (non-blocking) until full (EAGAIN) */
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

int main(void) {
    int fd[2];
    if (pipe(fd) == -1) { perror("pipe"); return 1; }
    int fl = fcntl(fd[1], F_GETFL);
    fcntl(fd[1], F_SETFL, fl | O_NONBLOCK);

    char c = 'x';
    long total = 0;
    while (write(fd[1], &c, 1) == 1) total++;
    if (errno == EAGAIN)
        printf("pipe full after %ld bytes (%.1f KiB)\n",
               total, total / 1024.0);
    else
        perror("write");
    return 0;
}

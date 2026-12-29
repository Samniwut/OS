/* fifo_reader.c : read messages from a named pipe (FIFO)
   usage: ./fifo_reader /tmp/os_fifo */
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    const char *path = argc > 1 ? argv[1] : "/tmp/os_fifo";
    if (mkfifo(path, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo"); return 1;
    }
    int fd = open(path, O_RDONLY);  /* blocks until a writer opens */
    if (fd == -1) { perror("open"); return 1; }

    char buf[256];
    ssize_t n;
    long total = 0;
    while ((n = read(fd, buf, sizeof buf - 1)) > 0) {
        buf[n] = '\0';
        printf("[reader %d] %s", getpid(), buf);
        fflush(stdout);
        total += n;
    }
    printf("[reader] writer closed, %ld bytes received\n", total);
    close(fd);
    unlink(path);                   /* remove the FIFO file */
    return 0;
}

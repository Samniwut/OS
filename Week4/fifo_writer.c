/* fifo_writer.c : write messages to a named pipe (FIFO)
   usage: ./fifo_writer /tmp/os_fifo */
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    const char *path = argc > 1 ? argv[1] : "/tmp/os_fifo";
    if (mkfifo(path, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo"); return 1;
    }
    printf("opening %s (waits for a reader)...\n", path);
    int fd = open(path, O_WRONLY);  /* blocks until a reader opens */
    if (fd == -1) { perror("open"); return 1; }

    char line[256];
    /* copy stdin line by line; Ctrl+D to finish */
    while (fgets(line, sizeof line, stdin) != NULL) {
        if (write(fd, line, strlen(line)) == -1) {
            perror("write"); break;
        }
    }
    close(fd);
    return 0;
}

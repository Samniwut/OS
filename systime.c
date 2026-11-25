/* systime.c - call write() millions of times: mostly system time */
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    int fd = open("/dev/null", O_WRONLY);
    char c = 'x';

    if (fd == -1) {
        perror("open");
        return 1;
    }
    for (long i = 0; i < 1L; i++)
        if (write(fd, &c, 1) != 1) {
            perror("write");
            return 1;
        }
    close(fd);
    printf("done: 1  byte  write() calls\n");
    return 0;
}

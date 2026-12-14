/* bufcount.c - ทดลองผลของขนาดบัฟเฟอร์ต่อจำนวนครั้งที่เรียก read()
 *
 * คอมไพล์: gcc -Wall -o bufcount bufcount.c
 * ใช้งาน:  ./bufcount <file> <bufsize>
 */

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s <file> <bufsize>\n", argv[0]);
        return 1;
    }

    size_t size = (size_t)atol(argv[2]);
    if (size == 0) {
        fprintf(stderr, "bufsize must be > 0\n");
        return 1;
    }

    char *buf = malloc(size);
    if (buf == NULL) {
        perror("malloc");
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("open");
        free(buf);
        return 1;
    }

    long calls = 0;
    long bytes = 0;
    ssize_t n;

    while ((n = read(fd, buf, size)) > 0) {
        calls++;
        bytes += n;
    }

    calls++;   /* นับครั้งสุดท้ายที่คืนค่า 0 (EOF) หรือ -1 */

    if (n < 0) {
        perror("read");
    }

    printf("bufsize=%zu bytes=%ld read_calls=%ld\n",
           size, bytes, calls);

    close(fd);
    free(buf);

    return 0;
}

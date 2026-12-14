/* mycopy.c - คัดลอกไฟล์ด้วย System Call ระดับล่าง open/read/write/close
 * คอมไพล์: gcc -Wall -o mycopy mycopy.c
 * ใช้งาน:  ./mycopy <ไฟล์ต้นทาง> <ไฟล์ปลายทาง>
 */
#include <stdio.h>      /* fprintf, perror */
#include <stdlib.h>     /* exit */
#include <fcntl.h>      /* open, O_* */
#include <unistd.h>     /* read, write, close */

#define BUF_SIZE 4096

int main(int argc, char *argv[])
{
    char buf[BUF_SIZE];
    ssize_t n;
    long total = 0;

    if (argc != 3) {
        fprintf(stderr, "usage: %s <src> <dst>\n", argv[0]);
        exit(1);
    }

    int in = open(argv[1], O_RDONLY);
    if (in < 0) { perror("open src"); exit(1); }

    int out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out < 0) { perror("open dst"); close(in); exit(1); }

    while ((n = read(in, buf, BUF_SIZE)) > 0) {
        ssize_t done = 0;
        /* write() อาจเขียนได้ไม่ครบในครั้งเดียว จึงวนจนครบ n ไบต์ */
        while (done < n) {
            ssize_t w = write(out, buf + done, n - done);
            if (w < 0) { perror("write"); exit(1); }
            done += w;
        }
        total += n;
    }
    if (n < 0) { perror("read"); exit(1); }

    close(in);
    close(out);
    printf("copied %ld bytes\n", total);
    return 0;
}


/* hello3.c - เปรียบเทียบการพิมพ์ข้อความ 3 ระดับ
 *
 * printf() ของไลบรารี C, wrapper write() และ syscall() โดยตรง
 * คอมไพล์: gcc -Wall -o hello3 hello3.c
 * (syscall() ใช้ได้บน Linux)
 */

#include <stdio.h>
#include <string.h>
#include <unistd.h>

#ifdef __linux__
#include <sys/syscall.h>
#endif

int main(void)
{
    const char *m2 = "2) write() wrapper\n";

    printf("1) printf() from libc\n");
    fflush(stdout);      /* ให้ libc ส่งข้อมูลในบัฟเฟอร์ออกทันที */

    write(STDOUT_FILENO, m2, strlen(m2));

#ifdef __linux__
    const char *m3 = "3) syscall(SYS_write)\n";
    syscall(SYS_write, STDOUT_FILENO, m3, strlen(m3));

    printf("pid = %ld (via SYS_getpid)\n",
           (long)syscall(SYS_getpid));
#endif

    return 0;
}

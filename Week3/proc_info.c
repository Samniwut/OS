/* proc_info.c — print process IDs and the address of each
 * memory section, then pause so /proc can be inspected */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int global_counter = 100;          /* data section */

int main(void)
{
    int local = 7;                 /* stack */
    int *heap = malloc(sizeof *heap); /* heap */
    *heap = 42;

    printf("PID=%d PPID=%d UID=%d\n", getpid(), getppid(), getuid());
    printf("text  : main         @ %p\n", (void *)main);
    printf("data  : global       @ %p\n", (void *)&global_counter);
    printf("heap  : *heap        @ %p\n", (void *)heap);
    printf("stack : local        @ %p\n", (void *)&local);
    printf("press Enter to quit (now inspect /proc/%d)\n",
           getpid());
    getchar();
    free(heap);
    return 0;
}

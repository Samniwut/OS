/* shm_writer.c : create POSIX shared memory and write text
   build: gcc -Wall shm_writer.c -o shm_writer -lrt */
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

#define SHM_NAME "/engce125_shm"
#define SHM_SIZE 4096

int main(int argc, char *argv[]) {
    /* 1) create or open the shared-memory object */
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (fd == -1) { perror("shm_open"); return 1; }
    /* 2) set its size */
    if (ftruncate(fd, SHM_SIZE) == -1) {
        perror("ftruncate"); return 1;
    }
    /* 3) map it into this address space */
    char *ptr = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE,
                     MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) { perror("mmap"); return 1; }
    close(fd);                /* fd no longer needed */

    int n = 0;
    n += snprintf(ptr + n, SHM_SIZE - n, "writer pid=%d\n",
                  getpid());
    for (int i = 1; i < argc; i++)
        n += snprintf(ptr + n, SHM_SIZE - n, "arg[%d]=%s\n",
                      i, argv[i]);
    printf("wrote %d bytes to %s\n", n, SHM_NAME);

    munmap(ptr, SHM_SIZE);    /* no unlink: reader removes it */
    return 0;
}

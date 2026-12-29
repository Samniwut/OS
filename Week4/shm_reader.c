/* shm_reader.c : read the shared memory created by shm_writer
   then remove it.  build: gcc -Wall shm_reader.c -o shm_reader -lrt */
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

#define SHM_NAME "/engce125_shm"
#define SHM_SIZE 4096

int main(void) {
    int fd = shm_open(SHM_NAME, O_RDONLY, 0666);
    if (fd == -1) { perror("shm_open (run writer first?)"); return 1; }

    char *ptr = mmap(NULL, SHM_SIZE, PROT_READ, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) { perror("mmap"); return 1; }
    close(fd);

    printf("--- content of %s ---\n%s", SHM_NAME, ptr);
    munmap(ptr, SHM_SIZE);
    if (shm_unlink(SHM_NAME) == -1)    /* remove the name */
        perror("shm_unlink");
    return 0;
}

/* shm_bounded.c : producer-consumer on shared memory (bounded buffer)
   parent = producer, child = consumer, in/out indexes, busy waiting
   BUFFER_SIZE slots hold at most BUFFER_SIZE-1 items at a time
   build: gcc -Wall -O2 shm_bounded.c -o shm_bounded -lrt */
#include <stdio.h>
#include <stdlib.h>
#include <stdatomic.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>

#define SHM_NAME    "/engce125_bb"
#define BUFFER_SIZE 8

typedef struct {
    int buffer[BUFFER_SIZE];
    atomic_int in;            /* next free slot (producer) */
    atomic_int out;           /* first full slot (consumer) */
} shared_t;

int main(int argc, char *argv[]) {
    int items = argc > 1 ? atoi(argv[1]) : 20;

    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0600);
    if (fd == -1) { perror("shm_open"); return 1; }
    if (ftruncate(fd, sizeof(shared_t)) == -1) {
        perror("ftruncate"); return 1;
    }
    shared_t *s = mmap(NULL, sizeof(shared_t),
                       PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (s == MAP_FAILED) { perror("mmap"); return 1; }
    close(fd);
    /* unlink now; the existing mapping stays valid */
    shm_unlink(SHM_NAME);
    atomic_store(&s->in, 0);
    atomic_store(&s->out, 0);

    if (fork() == 0) {                       /* consumer */
        long sum = 0;
        for (int k = 0; k < items; k++) {
            while (atomic_load(&s->in) == atomic_load(&s->out))
                ;                            /* empty: spin */
            int out = atomic_load(&s->out);
            int item = s->buffer[out];
            atomic_store(&s->out, (out + 1) % BUFFER_SIZE);
            sum += item;
            printf("  consume %3d from slot %d\n", item, out);
        }
        printf("consumer: sum = %ld\n", sum);
        return 0;
    }

    for (int k = 1; k <= items; k++) {       /* producer */
        int in = atomic_load(&s->in);
        while ((in + 1) % BUFFER_SIZE == atomic_load(&s->out))
            ;                                /* full: spin */
        s->buffer[in] = k;
        atomic_store(&s->in, (in + 1) % BUFFER_SIZE);
        printf("produce %3d into slot %d\n", k, in);
    }
    wait(NULL);
    printf("producer: expected sum = %ld\n",
           (long)items * (items + 1) / 2);
    munmap(s, sizeof(shared_t));
    return 0;
}

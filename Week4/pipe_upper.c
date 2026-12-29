/* pipe_upper.c : two-way talk with two pipes: parent sends text,
   child converts it to upper case and replies */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    const char *text = argc > 1 ? argv[1] : "operating systems";
    int down[2], up[2];   /* down: parent->child, up: child->parent */
    if (pipe(down) == -1 || pipe(up) == -1) {
        perror("pipe"); return 1;
    }
    if (fork() == 0) {
        close(down[1]); close(up[0]);
        char buf[256];
        ssize_t n = read(down[0], buf, sizeof buf);
        for (ssize_t i = 0; i < n; i++)
            buf[i] = toupper((unsigned char)buf[i]);
        if (n > 0 && write(up[1], buf, n) == -1) perror("write");
        close(down[0]); close(up[1]);
        return 0;
    }
    close(down[0]); close(up[1]);
    if (write(down[1], text, strlen(text)) == -1) perror("write");
    close(down[1]);
    char reply[256];
    ssize_t n = read(up[0], reply, sizeof reply - 1);
    reply[n > 0 ? n : 0] = '\0';
    printf("sent : %s\nreply: %s\n", text, reply);
    close(up[0]);
    wait(NULL);
    return 0;
}

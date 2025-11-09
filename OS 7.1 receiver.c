// ASSIGNMENT NO.: 7(A)
// ROLL NO.: 33127
// Receiver Process using FIFO

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>

#define FIFO1 "fifo1"
#define FIFO2 "fifo2"
#define BUFFER_SIZE 1024

void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++)
        str[i] = toupper((unsigned char)str[i]);
}

int main() {
    int fd_recv, fd_send;
    char buffer[BUFFER_SIZE];

    // Create FIFOs if not already existing
    mkfifo(FIFO1, 0666);
    mkfifo(FIFO2, 0666);

    // Open FIFO1 for reading
    fd_recv = open(FIFO1, O_RDONLY);
    if (fd_recv < 0) {
        perror("open fifo1");
        exit(EXIT_FAILURE);
    }

    // Open FIFO2 for writing
    fd_send = open(FIFO2, O_WRONLY);
    if (fd_send < 0) {
        perror("open fifo2");
        close(fd_recv);
        exit(EXIT_FAILURE);
    }

    printf("Receiver started. Waiting for messages...\n");

    while (1) {
        int n = read(fd_recv, buffer, BUFFER_SIZE - 1);
        if (n <= 0)
            break;

        buffer[n] = '\0';
        if (strcmp(buffer, "exit") == 0)
            break;

        to_uppercase(buffer);
        write(fd_send, buffer, strlen(buffer) + 1);
    }

    close(fd_recv);
    close(fd_send);

    // Cleanup FIFOs
    unlink(FIFO1);
    unlink(FIFO2);

    printf("Receiver terminated and FIFOs removed.\n");
    return 0;
}

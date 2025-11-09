// ASSIGNMENT NO.: 7(A)
// ROLL NO.: 33127
// Sender Process using FIFO

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

#define FIFO1 "fifo1"
#define FIFO2 "fifo2"
#define BUFFER_SIZE 1024

int main() {
    int fd_send, fd_recv;
    char buffer[BUFFER_SIZE];

    // Create FIFOs if not already existing
    mkfifo(FIFO1, 0666);
    mkfifo(FIFO2, 0666);

    // Open FIFO1 for writing (sending)
    fd_send = open(FIFO1, O_WRONLY);
    if (fd_send < 0) {
        perror("open fifo1");
        exit(EXIT_FAILURE);
    }

    // Open FIFO2 for reading (receiving)
    fd_recv = open(FIFO2, O_RDONLY);
    if (fd_recv < 0) {
        perror("open fifo2");
        close(fd_send);
        exit(EXIT_FAILURE);
    }

    printf("Enter messages (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fflush(stdout);

        if (fgets(buffer, BUFFER_SIZE, stdin) == NULL)
            break;

        buffer[strcspn(buffer, "\n")] = '\0'; // remove newline

        write(fd_send, buffer, strlen(buffer) + 1);

        if (strcmp(buffer, "exit") == 0)
            break;

        int n = read(fd_recv, buffer, BUFFER_SIZE - 1);
        if (n > 0) {
            buffer[n] = '\0';
            printf("Processed by Receiver: %s\n", buffer);
        }
    }

    close(fd_send);
    close(fd_recv);
    printf("Sender terminated.\n");
    return 0;
}

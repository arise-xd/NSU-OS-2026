#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Usage: %s file\n", argv[0]);
        return EXIT_FAILURE;
    }

    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        execlp("cat", "cat", argv[1], (char *)NULL);
        perror("execlp");
        return EXIT_FAILURE;
    }

    printf("This is a parent process\n");
    if (wait(NULL) == -1) {
        perror("wait");
        return EXIT_FAILURE;
    }
    printf("Parent: child process has finished\n");

    return EXIT_SUCCESS;
}

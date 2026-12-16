#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    // Initialize array of char pointers
    char *arguments[3] = {"ls", "-la", NULL};

    pid_t fork_return = fork();

    if (fork_return < 0) {
        perror("fork failed");
    } else if (fork_return == 0) {
        // Child stuff
        if (execvp(arguments[0], arguments) < 0) {
            perror("execvp failed");
            exit(1);
        }
    } else {
        // Parent stuff
        wait(NULL);
    }

    return 0;
}




// this version adds a pipe implementation to our shell.  

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>



#define BUFFER_SIZE 32
#define MAX_ARGS 6

int main()
{
    while (1)
    {
        char *arguments[MAX_ARGS] = {NULL};
        char *arguments2[MAX_ARGS] = {NULL};
        char buffer[BUFFER_SIZE] = {'\0'};
        int fd[2] = {-1,-1};
      
        printf("$ ");
        if (fgets(buffer, BUFFER_SIZE, stdin) == NULL)
        {
            exit(0); // Clean exit on Ctrl+D
        }

        // Zero-copy in-place tokenizer
        int index = 0;
        int inside = 0; // 0 = outside token, 1 = inside token
        int left = 0; // to the right of pipe is left = 1 
        char *saved_address = NULL;

        for (int i = 0; i < BUFFER_SIZE - 1 && index < MAX_ARGS - 1; i++)
        {
            if (buffer[i] == '\n')
            {
                break;
            }
            else if (buffer[i] == ' ' || buffer[i] == '\0')
            {
                continue;
            }
            else if (buffer[i] == '|') 
            {
                left = 1;
                index = 0;
                continue;
            }
            else
            {
                if (inside == 0)
                {
                    inside = 1;
                    saved_address = &buffer[i];
                }
                if (buffer[i + 1] == ' ' || buffer[i + 1] == '\n' || buffer[i + 1] == '\0')
                {
                    buffer[i + 1] = '\0';
                    if (left == 0)
                    {
                        arguments[index] = saved_address;
                        index++;
                        inside = 0;
                    }
                    else
                    {
                        arguments2[index] = saved_address;
                        index++;
                        inside = 0;
                    }
                }
            }
        }

        if (arguments[0] == NULL)
        {
            continue;
        }
        if (left == 1 && arguments2[0] == NULL)
        {
            continue;
        }
        if (left == 1)
        {
            if (pipe(fd) < 0) 
            {
                perror("pipe failed");
                continue;
            }
        }
        
        pid_t fork_return = fork();
        pid_t fork_return2 = -1000;

        if (left == 1 && fork_return > 0) 
        {
            fork_return2 = fork();
        }

        if (fork_return < 0)
        {
            perror("fork failed");
        }
        else if (fork_return == 0 || fork_return2 == 0)
        {
            if (left == 0) 
            {
                if (execvp(arguments[0], arguments) < 0)
                {
                    perror("execvp failed");
                    exit(1);
                }
            }
            else 
            {
                //child1 ls -la 
                if (fork_return == 0)
                {
                    dup2(fd[1],1);
                    close(fd[1]);
                    close(fd[0]);
                    if (execvp(arguments[0], arguments) < 0)
                    {
                        perror("execvp failed");
                        exit(1);
                    }

                }
                else{
                    //child2
                    dup2(fd[0],0);
                    close(fd[1]);
                    close(fd[0]);
                    if (execvp(arguments2[0], arguments2) < 0)
                    {
                        perror("execvp failed");
                        exit(1);
                    }
                }


            }
        }
        else
        {
            close(fd[1]);
            close(fd[0]);
            while(wait(NULL) > 0);
        }
    }

    return 0;
}

       
    }
}

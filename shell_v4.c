#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>  

#define BUFFER_SIZE 64
#define MAX_ARGS 18

// ls -la > out.txt 
// ws -ls < out.txt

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
        int redirect = 0;  //redirect = 1 > , redirect = 2 < 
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
            else if (buffer[i] == '>') 
            {
                left = 1;
                index = 0;
                redirect = 1;
                continue;
            }
            else if (buffer[i] == '<') 
            {
                left = 1;
                index = 0;
                redirect = 2;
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
        if (left == 1 && redirect == 0)
        {
            if (pipe(fd) < 0) 
            {
                perror("pipe failed");
                continue;
            }
        }
        
        pid_t fork_return = fork();
        pid_t fork_return2 = -1000;

        if (left == 1 && fork_return > 0 && redirect == 0 ) 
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
            // here we have pipe or either redirect situation 
            {
                //child1 ls -la > out.txt 
                if (fork_return == 0)  
                {        
                    if (redirect == 1)
                    {
                        int fd2 = open(arguments2[0],O_WRONLY | O_CREAT | O_TRUNC, 0644);
                        if (fd2 == -1) 
                        {
                            perror("error opening output file");
                            exit(1);
                        }
                        dup2(fd2,1);
                        close(fd2);
                    }
                    else if (redirect == 2)
                    {// wc -l < out.txt 
                        int fd2 = open(arguments2[0],O_RDONLY);
                        if (fd2 == -1) {
                            perror("error opening output file");
                            exit(1);
                        }
                        dup2(fd2,0);
                        close(fd2);
                    }
                    else
                    {
                        dup2(fd[1],1);
                        close(fd[1]);
                        close(fd[0]);
                    }
                    //both redirect, and when child1 during a pipe
                    if (execvp(arguments[0], arguments) < 0)
                    {
                        perror("execvp failed");
                        exit(1);
                    }
                }
                else
                {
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

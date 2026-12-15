
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

#define MAX_ARGS 64


int command_to_execute(char *args[]){
    pid_t pid = fork();
    int status;

    if (pid == -1){ // error the clone wasn't created
        perror("fork");
        exit(EXIT_FAILURE);
    }

    else if (pid == 0){ // the child
        execvp(args[0], args);
        perror("execlp");
        exit(EXIT_FAILURE);
    }

    else { // the parent
        if (wait(&status) == -1){
            perror("wait");
            exit(EXIT_FAILURE);
        }
    }
    return status;  // We now return a status
}

int main(void) {
    char welcome_msg[] = "Bienvenue dans le Shell ENSEA. \n Pour quitter, tapez 'exit'. \n";
    int n_welcome = strlen(welcome_msg);
    char prompt[] = "enseash %";
    int n_prompt = strlen(prompt);

    char bye_msg[] = "Bye bye... \n";
    int n_bye = strlen(bye_msg);

    int n_buffer = 128;
    char buffer[n_buffer];

    int SIZE = 64;

    int status = 0;
    int has_status = 0;

    long time_passed_ms = 0; 

    write(STDOUT_FILENO, welcome_msg, n_welcome);

    while(1){

        if (!has_status){ // First message case
            write(STDOUT_FILENO, prompt, n_prompt);
        } else if (WIFEXITED(status)){ // If there was no error on the last command
            char exit_message[SIZE];
            int n = snprintf(exit_message, SIZE, "enseash  [exit:%d|%ldms] %%", WEXITSTATUS(status), time_passed_ms);
            if (n>0) {
                write(STDOUT_FILENO, exit_message, (size_t)n); // Write in the shell the message previously modified
            }
        } else if (WIFSIGNALED(status)){ // If there was an error on the last command
            char exit_message[SIZE];
            int n = snprintf(exit_message, SIZE, "enseash  [sign:%d|%ldms] %%", WTERMSIG(status), time_passed_ms);
            if (n>0) {
                write(STDOUT_FILENO, exit_message, (size_t)n);
            }
        }

        ssize_t n_read_message = read(STDIN_FILENO, buffer, n_buffer);

        if (n_read_message == 0){ // if =0, the shell closes
            write(STDOUT_FILENO, bye_msg, n_bye);
            break;
        }

        if (n_read_message <0){ // if =-1, then error
            perror("read");
            break;
        }
        
        if (buffer[n_read_message -1] == '\n'){
            buffer[n_read_message -1] = '\0'; // replace the 'enter' = '\n' with '\0'
        }

        if (strcmp(buffer, "exit")==0){
            write(STDOUT_FILENO, bye_msg, n_bye);
            break;
        }

        if (strlen(buffer)>0){ // ignore just Enter command

            char *args[MAX_ARGS];
            int i = 0;
            char *token = strtok(buffer, " \t");
            while (token != NULL && i < MAX_ARGS - 1) {
                args[i++] = token;
                token = strtok(NULL, " \t");
            }
            args[i] = NULL; // Allows us to create a list of arguments for the call on the function

            if (args[0] != NULL) { // Call on the function only if there isn't only spaces
                struct timespec start, end;
                clock_gettime(CLOCK_MONOTONIC, &start);

                status = command_to_execute(args);
                clock_gettime(CLOCK_MONOTONIC, &end);

                time_passed_ms = (end.tv_sec - start.tv_sec) * 1000L +
                                 (end.tv_nsec - start.tv_nsec) / 1000000L;
                has_status = 1;
            }
        }
    }
    return 0;
}


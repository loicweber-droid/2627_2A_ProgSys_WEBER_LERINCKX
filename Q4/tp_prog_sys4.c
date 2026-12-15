
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>


int command_to_execute(char *command){
    pid_t pid = fork();
    int status;

    if (pid == -1){ // error the clone wasn't created
        perror("fork");
        exit(EXIT_FAILURE);
    }

    else if (pid == 0){ // the child
        execlp(command, command, (char *)NULL);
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
    

    write(STDOUT_FILENO, welcome_msg, n_welcome);

    while(1){

        if (!has_status){   // First message case
            write(STDOUT_FILENO, prompt, n_prompt);
        } else if (WIFEXITED(status)){  // If there was no error on the last command
            char exit_message[SIZE];
            int n = snprintf(exit_message, SIZE, "enseash  [exit:%d] %%", WEXITSTATUS(status));  // Modify the variable previously created to put a message in it and return the length of this message
            if (n>0) {
                write(STDOUT_FILENO, exit_message, (size_t)n);  // Write in the shell the message previously modified
            }
        } else if (WIFSIGNALED(status)){    // If there was an error on the last command
            char exit_message[SIZE];
            int n = snprintf(exit_message, SIZE, "enseash  [sign:%d] %%", WTERMSIG(status));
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
            status = command_to_execute(buffer);
            has_status = 1;     // The message now has a status
        }
    }
    return 0;
}


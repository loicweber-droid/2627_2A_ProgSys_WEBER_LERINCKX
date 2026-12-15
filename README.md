# ***2627_2A_ProgSys_WEBER_LERINCKX***

## ***Rapport du TP 1 :***

### ***Q1.***
On écrit le code suivant afin d'afficher le message souhaité :
```c
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define FAIL -1

void my_print(char* message){
    // Directly using the return value of write() to check if failed
    if(write(STDOUT_FILENO, message, strlen(message)) == FAIL){
        perror("Error in my_print");
        exit(EXIT_FAILURE);
    }
}

int main(){
    my_print("Bienvenue dans le Shell ENSEA.\n");
    my_print("Pour quitter, tapez 'exit'.\n");
    my_print("enseash % \n");
    return EXIT_SUCCESS;
}
```

Et on obtient alors le résultat suivant dans la console :

![Résultat du programme dans la console](Q1/Images/Figure1.png)

On a donc bien le résultat attendu.

---
### ***Q2.***

On écrit la fonction suivante pour :
- Lire la commande
- Executer la commande
- Revenir au prompt

```c
void command_to_execute(char *command){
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
}
```
Dans la fonction on commence par faire un fork, on vérifie ensuite si le fils a bien été crée. 
Ensuite si le pid est celui du fils, le code arrête ce qu'il fait pour exécuter la commande donnée en éntrée. 
Sinon on attend.

Ensuite dans le main :
On attend en boucle que quelqu'un écrive et appuie sur entrée. 
Si ça se porduit, on enlève l'entrée de la chaîne de caractères et on execute la fonction précédente avec le reste de la chaine de caractère.

```c
int main(void) {
    char welcome_msg[] = "Bienvenue dans le Shell ENSEA. \n Pour quitter, tapez 'exit'. \n";
    int n_welcome = strlen(welcome_msg);
    char prompt[] = "enseash %";
    int n_prompt = strlen(prompt);

    int n_buffer = 128;
    char buffer[n_buffer];

    write(STDOUT_FILENO, welcome_msg, n_welcome);

    while(1){
        write(STDOUT_FILENO, prompt, n_prompt);
        ssize_t n_read_message = read(STDIN_FILENO, buffer, n_buffer);

        if (n_read_message <=0){ // if =0 the shell closes, if =-1 then error
            break;
        }

        buffer[n_read_message -1] = '\0'; //replace the 'enter' ='\n' with '\0'

        if (strlen(buffer)>0){ // ignore just Enter command
            command_to_execute(buffer);
        }
    }
    return 0;
}
```
On obtient alors le résultat suivant dans la console :

![Résultat du programme dans la console](Q2/Images/Figure2.png)

On a donc bien le résultat attendu.

---
### ***Q3.***

On ajoute la commande suivante dans le main :

```c
    if (strcmp(buffer, "exit")==0){
        write(STDOUT_FILENO, bye_msg, n_bye);
        break;
    }
```
Elle nous permettra de sortir de la boucle while, autrement dit de sortir du shell, lorsque le buffer vaut "exit"

De même, en séparant le cas "<0" et "==0", on peut faire en sorte de sortir du shell avec ctrl+D

```c
    if (n_read_message == 0){ // if =0, the shell closes
        write(STDOUT_FILENO, bye_msg, n_bye);
        break;
    }

    if (n_read_message <0){ // if =-1, then error
        perror("read");
    }
```
Et on a alors le résultat suivant dans la console :

![Résultat du programme dans la console](Q3/Images/Figure3.png)

---
### ***Q4.***

Pour cette quesiton on va utiliser différentes macros dont la documentation a été trouvé en ligne.

On commence par créer 3 nouvelles variables :
- SIZE
- status
- has_status

On change alors le code dans la boucle while :

```c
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
```

Ce code récupère des informations sur le message précédent pour les inclure dans celui qu'on est en train d'écrire.
Pour cela on modifie une variable pour y mettre un message avec snprintf, ce message pourra alors contenir différents type d'éléments (int, string, etc...), ce qui n'est pas directement possible avec write.
Une fois que la variable est modifiée on peut l'afficher dans la console avec write.
Il suffit juste de distinguer les cas en fonction de si on avait une erreur ou non à la commande précédente.
On modifie également la fonction "command_to_execute" pour qu'elle retourne un statut
On donne également un statut au message en fin de boucle while

```c
        if (strlen(buffer)>0){ // ignore just Enter command
            status = command_to_execute(buffer);
            has_status = 1;     // The message now has a status
        }
```

Et on obtient alors le résultat suivant dans la console :

![Résultat du programme dans la console](Q4/Images/Figure4.png)

---
### ***Q5.***

Pour cette question il suffit de rajouter le temps dans les variables que l'on récupère avec le snprintf et on mesure le temps avant et après l'appel de fonction pour en faire la différence et avoir le temps d'exécution de la commande.

Et on obtient alors le résultat suivant dans la console :

![Résultat du programme dans la console](Q5/Images/Figure5.png)

---
### ***Q6.***

On commence par changer notre fonction pour utiliser execlp au lieu de execvp et on fait en sorte qu'elle prenne des tableaux en arguments :

```c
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
    return status;
}
```

On modifie ensuite le message donné à la fonction pour être un tableau contenant chaque argument, qu'on séparera avec une boucle sur la chaîne de caractère qui détectera un changement d'argument à chaque \t.

```c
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
```

Et on obtient alors le résultat suivant dans la console :

![Résultat du programme dans la console](Q6/Images/Figure6.png)


---
### ***Part de l'utilisation de l'IA***

Dans ce TP, l'IA a été utilisée pour :
- Avoir des commandes de base d'écriture en fichier .md
- Aider à configurer le GitHub en début de TP
- Comprendre le fonctionnement des commandes présentées dans le cours
- Avoir plus rapidement les commandes de base présentes dans le cours
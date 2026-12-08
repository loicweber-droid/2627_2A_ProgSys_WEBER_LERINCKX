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
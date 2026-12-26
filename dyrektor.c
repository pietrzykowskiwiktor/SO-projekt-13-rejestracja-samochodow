#include <unistd.h> //dla pid i execl
#include <stdio.h> //printf i perror
#include <stdlib.h>
#include <sys/wait.h> //dla wait, WIFEXITED I WEXITSTATUS

int main (void)
{
    const char* urzednicy[] = {"M","M","M","L","N","O","TCR"};

    for (int i = 0; i < 7; i++) {
        pid_t pid = fork();

        if (pid == -1) {
            perror("fork");
            return 1;
        } else if (pid == 0) { //odpalanie urzednika w procesie dziecka
            execl("./urzednik","urzednik",urzednicy[i], (char *)NULL);
            perror("execl");
            return 1;
        }
    }

    for (int i = 0; i < 7; i++) {
        int status;

        if (wait(&status) == -1) {
            perror("wait");
            return 1;
        }
        if (WIFEXITED(status)) { //proces zakonczony z exit/return
            printf("Urzednik zakonczyl sie z kodem: %d\n", WEXITSTATUS(status));
        }
    }

    printf("Dyrektor sie wykonal\n");
    return 0;
}

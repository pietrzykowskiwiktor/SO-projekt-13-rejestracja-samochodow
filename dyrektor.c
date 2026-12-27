#include <unistd.h> //dla pid i execl
#include <stdio.h> //printf i perror
#include <stdlib.h>
#include <sys/wait.h> //dla wait, WIFEXITED I WEXITSTATUS
#include <sys/ipc.h>
#include <sys/sem.h>
int main (void)
{
    const char* urzednicy[] = {"M","M","M","L","N","O","TCR"};
	key_t klucz = ftok(".", 'A');
	if (klucz == -1){
		perror("ftok");
		return 1;
	}
	int semid = semget(klucz, 1, IPC_CREAT | 0600);
	if (semid == -1){
		perror("semget");
		return 1;

	}
	semctl(semid, 0, SETVAL, 3);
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
	for (int i = 0; i < 6; i++){
		pid_t pid = fork();
		if (pid == -1){
			perror("fork");
			return 1;
		}
		else if (pid == 0){
                	execl("./petent","petent", (char *)NULL);
			perror("execl");
			return 1;
                }
	}
	for (int i = 0; i < 13; i++) {
        	int status;

        	if (wait(&status) == -1) {
            		perror("wait");
            		return 1;
        }
        	if (WIFEXITED(status)) { //proces zakonczony z exit/return
            		printf("Urzednik/petent zakonczyl sie z kodem: %d\n", WEXITSTATUS(status));
        }
    }

	semctl(semid,0,IPC_RMID);
    printf("Dyrektor sie wykonal\n");
    return 0;
}


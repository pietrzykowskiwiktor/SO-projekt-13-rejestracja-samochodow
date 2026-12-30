#include <unistd.h> //dla pid i execl
#include <stdio.h> //printf i perror
#include <stdlib.h>
#include <sys/wait.h> //dla wait, WIFEXITED I WEXITSTATUS
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/msg.h> //dla rzeczy zwiazanych ze skrzynka komunikatow
int main (void)
{
	const char* urzednicy[] = {"M","M","M","L","N","O","TCR"}; //lista typow urzednikow

	//blok inicjujacy semafor ktory weryfikuje maksymalna ilosc petentow w budynku
	key_t kluczsem = ftok(".", 'A');
	if (kluczsem == -1){
		perror("ftok");
		return 1;
	}
	int semid = semget(kluczsem, 1, IPC_CREAT | 0600);
	if (semid == -1){
		perror("semget");
		return 1;

	}
	semctl(semid, 0, SETVAL, 3);

        //blok odpoiwiedzialny za skrzynke komunikatow
        key_t kluczmsg = ftok(".", 'B');
        if (kluczmsg == -1){
                perror("ftok");
                return 1;
        }
        int msgid = msgget(kluczmsg, IPC_CREAT | 0600);
        if (msgid == -1){
                perror("msgget");
                return 1;
        }
	//blok odpowiedzialny za uruchomienie rejestracji
	pid_t pid = fork();
	if (pid ==-1){
		perror("fork");
		return 1;
	} else if (pid==0) {
		execl("./rejestracja", "rejestracja", (char *)NULL);
		perror("execl");
		return 1;
	}
        //petla uruchamiajaca urzednikow o odpowiednim typie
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
        //petla uruchamiajaca petentow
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

        //petla czekajaca na zakonczenie procesow urzednikow i petentow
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
	//blok zwiazany z usuwaniem ipc
	int kodreturn = 0;
        if (semctl(semid,0,IPC_RMID) ==-1){
		perror("semctl");
		kodreturn=1;
	}
	if (msgctl(msgid,IPC_RMID,NULL) == -1){
		perror("msgctl");
		kodreturn=1;
	}

	if (wait(NULL) == -1){ //czekanie na zakonczenie rejestracji
		perror("wait");
		kodreturn=1;
	}
	if (kodreturn == 0){//wyprintowanie ze program wykonal sie bez przeszkod
        	printf("Dyrektor sie wykonal\n");
	}

        return kodreturn;
}


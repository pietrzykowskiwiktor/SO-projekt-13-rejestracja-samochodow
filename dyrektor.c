// Dyrektor: tworzy semafor i kolejke, uruchamia pozostale procesy, na koniec sprzata
#include <unistd.h> //dla pid i execl
#include <stdio.h> //printf i perror
#include <stdlib.h>
#include <sys/wait.h> //dla wait, WIFEXITED I WEXITSTATUS
#include <sys/ipc.h>
#include <sys/sem.h> //dla rzeczy zwiazanych z semaforami
#include <sys/msg.h> //dla rzeczy zwiazanych ze skrzynka komunikatow
#include <signal.h> //obsluga sygnalow
#include <errno.h> //obsluga bledow
volatile sig_atomic_t koniec =0; //1 = przyszedl sygnal, volatile bo zmienia ja handler
void obslugasygnalow(int sig){ //handler uruchamiany w przypadku dostania sygnalu
	koniec =1;
}
int main (void)
{
	//blok zwiazany z obsluga sygnalow
	struct sigaction sa;
	sa.sa_handler=obslugasygnalow;//jaka funkcja sie zajmie obsluga
	sigemptyset(&sa.sa_mask);//wyczyszczenie maski zeby nie blokowac innych sygnalow w trakcie
	sa.sa_flags=0;
	if(sigaction(SIGINT,&sa,NULL)==-1){ //instrukcja obslugi co w przypadku otrzymania sigint ctrl+z
		perror("sigaction");
		return 1;
	}
	//stala lista typow urzednikow
	const char* urzednicy[] = {"M","M","M","L","N","O","TCR"};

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
	if(semctl(semid, 0, SETVAL, 3)==-1){
		perror("semctl");
		if(semctl(semid,0,IPC_RMID) ==-1){
			perror("semctl");
		}
		return 1;
	}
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
			if (errno==EINTR){ //kod bledu od przerwania sygnalu
				break;
			}else{
            			perror("wait");
            			return 1;
			}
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

	while (wait(NULL)!=-1){} //czekanie na wszystkie procesy potomne
	if (errno != ECHILD){
		perror("wait");
		kodreturn=1;
	}
	if (kodreturn == 0){//wyprintowanie ze program sie wykonal
        	printf("Dyrektor sie wykonal\n");
	}

        return kodreturn;
}


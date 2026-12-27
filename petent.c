#include <stdio.h> //printf
#include <unistd.h> // getpid sleep
#include <sys/ipc.h>
#include <sys/sem.h>
int main(void){
	pid_t petent_id = getpid();
	key_t klucz = ftok(".",'A');
	if (klucz==-1){
		perror("ftok");
		return 1;
	}
	int semid = semget(klucz,1,0);
	if (semid == -1){
		perror("semget");
		return 1;
	}
	struct sembuf zajmij = {0, -1, 0};
	struct sembuf zwolnij = {0, 1, 0};
	semop(semid, &zajmij, 1);
	printf("Do budynku wszedl petent o PID: %d\n", (int)petent_id);
	sleep(2);
	printf("Z budynku wyszedl petent o PID: %d\n", (int)petent_id);
	semop(semid,&zwolnij, 1);
}

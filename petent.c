#include <stdio.h> //printf
#include <unistd.h> // getpid sleep
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/msg.h>
#include "wspolne.h" //struktura listu w kolejce
int main(void){
	pid_t petent_id = getpid();
	int kodreturn=0;
	//blok zwiazany z semaforem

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
	//blok zwiazany z kolejka
	key_t kluczmsg=ftok(".",'B');
	if (kluczmsg == -1){
		perror("ftok");
		return 1;
	}
	int msgid = msgget(kluczmsg, 0);
	if (msgid == -1){
		perror("msgget");
		return 1;
	}
	struct list wiadomosc={1,petent_id};

	if(semop(semid, &zajmij, 1)==-1){
		perror("semop");
		return 1;
	}
	printf("Do budynku wszedl petent o PID: %d\n", (int)petent_id);
	sleep(2);
	if(msgsnd(msgid, &wiadomosc, sizeof(struct list)-sizeof(long), 0)==-1){
		perror("msgsnd");
		kodreturn=1;
	}else if(msgrcv(msgid, &wiadomosc, sizeof(struct list)-sizeof(long), petent_id,0)==-1){
		perror("msgrcv");
		kodreturn=1;
	}
	printf("Petent PID %d otrzymal numer biletu %d\n", petent_id, wiadomosc.pid);
	if(semop(semid,&zwolnij, 1)==-1){
		perror("semop");
		kodreturn=1;
	}
        printf("Z budynku wyszedl petent o PID: %d\n", (int)petent_id);
	return kodreturn;
}

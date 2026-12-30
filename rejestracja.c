#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <errno.h> //obsluga bledu EIDRM zwiazany z usunieciem skrzynki komunikatow
#include "wspolne.h"
int main(void){
	key_t kluczmsg = ftok(".",'B');
	if (kluczmsg == -1){
		perror("ftok");
		return 1;
	}
	int msgid = msgget(kluczmsg, 0);
	if (msgid==-1){
		perror("msgget");
		return 1;
	}
	printf("Numer kolejki:%d\n",msgid);
	struct list odebrana;
	struct list odpowiedz;
	int liczbabiletow=0;
	while(1){//stale czekanie na listy
		if (msgrcv(msgid, &odebrana, sizeof(struct list)-sizeof(long),1,0)==-1){
			if (errno == EIDRM){
                		return 0;
        		} else {
                		perror("msgrcv");
                		return 1;
			}
		}
		printf("Rejestracja odebrala list od petenta o pid:%d\n", odebrana.pid);
		liczbabiletow++;
		odpowiedz.mtype=odebrana.pid;
		odpowiedz.pid=liczbabiletow;
		if(msgsnd(msgid, &odpowiedz, sizeof(struct list)-sizeof(long), 0)==-1){
                	perror("msgsnd");
                	return 1;
		}

	}
}

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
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
	if (msgrcv(msgid, &odebrana, sizeof(struct list)-sizeof(long),1,0)==-1){
		perror("msgrcv");
		return 1;
	}
	printf("Rejestracja odebrala list od petenta o pid:%d\n", odebrana.pid);
	return 0;

}

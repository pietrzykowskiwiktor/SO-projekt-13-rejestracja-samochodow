#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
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
	printf("Numer kolejki:%d",msgid);
	return 0;

}

#include <stdio.h> //printf
#include <unistd.h> // getpid sleep
int main(void){
	pid_t petent_id = getpid();
	printf("Do budynku wszedl petent o PID: %d\n", (int)petent_id);
	sleep(2);
	printf("Z budynku wyszedl petent o PID: %d\n", (int)petent_id);
}

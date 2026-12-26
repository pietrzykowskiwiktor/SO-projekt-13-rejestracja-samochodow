#include <unistd.h> //dla pid i execl
#include <stdio.h> //bo moge
#include <stdlib.h>
#include <sys/wait.h> //dla wait
int main (void){
pid_t pid = fork();
if (pid == -1)
{
        perror("fork");
        return 1;
}
else if (pid == 0)
{
	execl("./urzednik","urzednik","M", (char *)NULL);
	perror("execl");
	return 1;
} else {
	int status;
	if (wait(&status)==-1){
		perror("wait");
	return 1;
	}
if (WIFEXITED(status)) {
	printf("Urzednik zakonczyl sie z kodem: %d\n", WEXITSTATUS(status));
}
printf("Dyrektor sie wykonal\n");
return 0;
}
}


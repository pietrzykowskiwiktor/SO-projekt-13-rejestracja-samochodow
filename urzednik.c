#include <stdio.h> //pod printf
#include <unistd.h> //pod getpid
int main(int argc, char *argv[])
{
	pid_t pid = getpid();
	if (!argv[1]) {
		fprintf(stderr, "Brak oznaczenia urzednika\n");
		return 1;
	}
	printf("Urzednik %s, o PID:%d\n", argv[1], (int)pid);
	return 0;
}

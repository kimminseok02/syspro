#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

void intHandler(int signo)
{
    printf("Interrupt signal\n");
    printf("signal number : %d\n", signo);
    exit(0);
}

int main(void)
{
    signal(SIGINT, intHandler);

    while (1) {
        pause();
    }

    return 0;
}

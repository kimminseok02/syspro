#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

typedef void (*Handler)(int);

Handler signal(int signo, Handler handler)
{
    struct sigaction act, oldact;

    act.sa_handler = handler;
    act.sa_flags = SA_RESTART;

    sigemptyset(&act.sa_mask);

    if (sigaction(signo, &act, &oldact) == -1)
        return SIG_ERR;

    return oldact.sa_handler;
}

void alarmHandler(int signo)
{
    write(STDOUT_FILENO, "Wake up\n", 8);
    _exit(0);
}

int main(void)
{
    signal(SIGALRM, alarmHandler);
    alarm(5);

    short i = 0;

    while (1) {
        sleep(1);
        i++;
        printf("%d second\n", i);
        fflush(stdout);
    }

    return 0;
}

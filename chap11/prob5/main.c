#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>

pid_t pid;

void alarmHandler(int signo)
{
    if (pid > 0) {
        printf("[alarm] child process %d time out\n", pid);
        kill(pid, SIGINT);
    }
}

int main(int argc, char *argv[])
{
    int status, limit;

    if (argc < 3)
        return 1;

    if (sscanf(argv[1], "%d", &limit) != 1 || limit <= 0)
        return 1;

    signal(SIGALRM, alarmHandler);

    pid = fork();

    if (pid < 0)
        return 1;

    if (pid == 0) {
        execvp(argv[2], &argv[2]);
        perror("execvp");
        exit(1);
    } else {
        alarm(limit);

        while (waitpid(pid, &status, 0) == -1) {
            if (errno != EINTR)
                return 1;
        }

        alarm(0);

        printf("[%d] child process %d exit\n",
               getpid(), pid);
    }

    return 0;
}

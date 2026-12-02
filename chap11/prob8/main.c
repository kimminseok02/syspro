#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <setjmp.h>
#include <signal.h>

jmp_buf env;

void p1(void);
void intHandler(int signo);

int main(void)
{
    if (setjmp(env) != 0) {
        printf("Return due to interrupt\n");
        exit(0);
    } else {
        printf("First pass\n");
    }

    signal(SIGINT, intHandler);

    p1();

    return 0;
}

void p1(void)
{
    while (1) {
        printf("Loop\n");
        sleep(1);
    }
}

void intHandler(int signo)
{
    printf("Interrupt\n");
    longjmp(env, 1);
}

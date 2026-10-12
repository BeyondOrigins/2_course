#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <signal.h>

int main() {
    pid_t pid, rec_pid;
    int number = 0;

    pid  = getpid();
    // signal(SIGUSR1, sigfunc);

    printf("Sender pid = %d\n", (int)pid);
    printf("Input reciver PID: "),
    scanf("%d", &rec_pid);

    printf("Input decimal integer number: ");
    scanf("%d", &number);
    int result = 0;
    unsigned int mask = 1;
    int len = sizeof(number)*8;
    for(int i = 0; i < len; ++i) {
      // sleep(1);
      unsigned int bit = number & mask;
      if(bit) {
        printf("1");
        kill(rec_pid, SIGUSR1);
      } else {
        printf("0");
        kill(rec_pid, SIGUSR2);
      }
      fflush(stdout);
      result |= bit;
      mask <<= 1;
    }
    printf("\nResult = %d\n", result);
    kill(rec_pid, SIGINT);
    return 0;
}

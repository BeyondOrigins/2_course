#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

int result = 0;       // Накопитель числа
int bit_position = 0; // Позиция бита для занесения информации
int bit_value = 0;    // Значение текущего бита
pid_t send_pid;       // PID передатчика данных

void sigfunc(int sig) {
  if((sig != SIGUSR1)&&(sig != SIGUSR2)&&(sig != SIGINT)) {
    return;
  }
  // В противном случае обработка отклика
  if(sig == SIGUSR1) {
    bit_value = 1;
    printf("1");
  } else if(sig == SIGUSR2) {
    bit_value = 0;
    printf("0");
  } if(sig == SIGINT) {
    printf("\nResult = %d\n", result);
    exit(0);
  }
  fflush(stdout);
  result |= (bit_value << bit_position);
  ++bit_position;
  kill(send_pid, SIGUSR1);
}

int main() {
    pid_t pid;
    int a = 0;

    pid  = getpid();

    printf("Reciver pid = %d\n", (int)pid);
    printf("Inpit sender PID: "),
    scanf("%d", &send_pid);
    signal(SIGUSR1, sigfunc);
    signal(SIGUSR2, sigfunc);
    signal(SIGINT, sigfunc);
    while(1);
    return 0;
}

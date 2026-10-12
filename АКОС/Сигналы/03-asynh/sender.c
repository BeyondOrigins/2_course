#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

int number = 0;       // Исходное число
int result = 0;       // Накопитель числа
int bit_position = 0; // Позиция бита для занесения информации
int bit_value = 0;    // Значение текущего бита
int count = sizeof(int)*8; // Счетчик оставшихся разрядов
unsigned int mask = 1;  // Маска разряда
pid_t rec_pid;        // PID приемника

void sigfunc(int sig) {
  if((sig != SIGUSR1)) {
    return;
  }
  // В противном случае обработка отклика
  if(sig == SIGUSR1) { // Отклик о приеме очередного бита
    if(count != 0) {
      // Формирование и пересылка очередного бита
      if((number & mask) == 0) {
        bit_value = 0;
        kill(rec_pid, SIGUSR2);
      } else {
        bit_value = 1;
        kill(rec_pid, SIGUSR1);
      }
      printf("%u", bit_value);
      // fflush(stdout);
      result |= (bit_value << bit_position);
      ++bit_position;
      mask <<= 1;
      --count;
    } else {
      printf("\nResult = %d\n", result);
      kill(rec_pid, SIGINT);
      exit(0);
    }
  }
}

int main() {
    pid_t pid  = getpid();
    signal(SIGUSR1, sigfunc);

    printf("Sender pid = %d\n", (int)pid);
    printf("Input reciver PID: "),
    scanf("%d", &rec_pid);

    printf("Input decimal integer number: ");
    scanf("%d", &number);

    kill(pid, SIGUSR1);
    while(1);

    return 0;
}

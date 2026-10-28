reader.c
```c
int main() {
	char buf[20];
	mkfifo("myfifo", 0666); // создаём FIFO, если его ещё нет
	int fd = open("myfifo", O_RDONLY); // открываем на чтение
	read(fd, buf, 7); // читаем строку
	printf("Got: %s\n", buf);
	close(fd);
	unlink("myfifo"); // удаляем файл FIFO
	return 0;
}
```

writer.c
```c
int main() {
	mkfifo("myfifo", 0666); // создаём FIFO (файл-канал)
	int fd = open("myfifo", O_WRONLY); // открываем на запись
	printf("desciprtor: %i\n", fd);
	write(fd, "Hello!", 7); // пишем строку (с '\0')
	close(fd);
	return 0;
}
```

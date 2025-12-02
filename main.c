#include "get_next_line_bonus.h"

int main(void)
{
	// int fd1;

	// int i = 0;

	// char buffer[20];
	// printf("%u\n", FOPEN_MAX);

	// while(i < 50)
	// {
	// 	fd1 = open("main.c", O_RDONLY);
	// 	read(fd1,buffer, 10);
	// 	printf("%s\n", buffer);
	// 	printf("%s\n", get_next_line(fd1));
	// 	printf("FD: %d\n", fd1);
	// 	i++;
	// }
	// read(50,buffer, 10);
	// printf("%s\n", buffer);

	int fd = open("a", O_RDONLY);
	int fd2 = open("b", O_RDONLY);

	printf("%s", get_next_line(fd));
	printf("%s", get_next_line(fd2));
	printf("%s", get_next_line(fd));
	printf("%s", get_next_line(fd2));
}
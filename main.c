#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>

int main(void)
{
	int i = 0;
	int fd = open("hello.txt", O_RDONLY);
	printf("%s", get_next_line(fd));
	while(i < 12)
	{
		printf("%s", get_next_line(fd));
		i++;
	}
	return (0);
}

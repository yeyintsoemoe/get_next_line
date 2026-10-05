# include "get_next_line.h"
# include <fcntl.h>
# include <stdlib.h>
# include <stdio.h>

int main(void)
{
	char *line;
	int fd = open("file.txt", O_RDONLY);
	if (fd == -1)
	{
		perror("open");
		return 1;
	}

	line = get_next_line(fd);
	while (fd)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close (fd);
	return (0);
}

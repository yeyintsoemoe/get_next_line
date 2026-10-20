#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	int		n;
	char	*line;

	fd = open("t.txt", O_RDONLY);
	if (fd < 0)
		return (printf("cannot open t.txt\n"), 1);
	n = 1;
	line = get_next_line(fd);
	while (line)
	{
		printf("[%d] %s", n++, line);
		free(line);
		line = get_next_line(fd);
	}
	printf("\n-- reached EOF after %d line(s) --\n", n - 1);
	close(fd);
	return (0);
}

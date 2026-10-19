#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "get_next_line.h"

/*
** Usage:
**   ./gnl_test <file>        pretty print, one line per call
**   ./gnl_test <file> raw    print lines exactly as returned (for cmp)
**   ./gnl_test -             read from stdin
**   ./gnl_test bad           call get_next_line(-1)
*/

static void	print_pretty(int n, const char *line)
{
	size_t	i;

	printf("[%d] |", n);
	i = 0;
	while (line[i])
	{
		if (line[i] == '\n')
			printf("\\n");
		else
			putchar(line[i]);
		i++;
	}
	printf("|");
	if (i == 0 || line[i - 1] != '\n')
		printf("  <-- no trailing \\n");
	printf("\n");
}

int	main(int argc, char **argv)
{
	int		fd;
	int		n;
	int		raw;
	char	*line;

	raw = (argc > 2 && strcmp(argv[2], "raw") == 0);
	fd = 0;
	if (argc > 1 && strcmp(argv[1], "bad") == 0)
		fd = -1;
	else if (argc > 1 && strcmp(argv[1], "-") != 0)
		fd = open(argv[1], O_RDONLY);
	n = 1;
	line = get_next_line(fd);
	while (line)
	{
		if (raw)
			write(1, line, strlen(line));
		else
			print_pretty(n, line);
		free(line);
		n++;
		line = get_next_line(fd);
	}
	if (!raw)
		printf("-- got NULL after %d line(s) --\n", n - 1);
	line = get_next_line(fd);
	if (line)
	{
		fprintf(stderr, "FAIL: line returned after NULL\n");
		free(line);
	}
	if (fd > 2)
		close(fd);
	return (0);
}

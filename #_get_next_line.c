/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoe <ymoe@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 17:39:28 by ymoe              #+#    #+#             */
/*   Updated: 2026/10/19 17:41:40 by ymoe             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

/*
 * Find the first newline and copy one complete line for the caller.
 * The newline is included when present; this also supports a final line
 * without a newline.  The extra byte in the allocation stores '\0'.
 */
static char	*extract_line(char *stash)
{
	char	*line;
	size_t	len;
	size_t	i;

	if (!stash || stash[0] == '\0')
		return (NULL);
	len = 0;
	while (stash[len] && stash[len] != '\n')
		len++;
	if (stash[len] == '\n')
		len++;
	line = malloc((len + 1) * sizeof(char));
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = stash[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

/*
 * Remove the line just returned and preserve unread characters after '\n'.
 * The old stash is freed because ft_strdup creates the new owned copy.
 * If there is no newline, the final line has been consumed completely.
 */
static char	*trim_stash(char *stash)
{
	size_t	i;
	char	*remaining;

	if (stash == NULL)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] != '\n')
	{
		free(stash);
		return (NULL);
	}
	remaining = ft_strdup(stash + i + 1);
	free(stash);
	return (remaining);
}

/*
 * Read at most BUFFER_SIZE bytes until a newline or EOF is reached.
 * A static stash may contain a partial line, so each read is appended.
 * The previous stash is freed after ft_strjoin transfers ownership to the
 * newly allocated string, preventing leaks when BUFFER_SIZE is small.
 */
static char	*read_to_stash(int fd, char *stash)
{
	char	*buf;
	char	*joined;
	ssize_t	bytes;

	buf = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buf)
		return (NULL);
	bytes = 1;
	while ((stash && !ft_strchr(stash, '\n')) && bytes > 0)
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes == -1)
		{
			free(buf);
			free(stash);
			return (NULL);
		}
		buf[bytes] = '\0';
		joined = ft_strjoin(stash, buf);
		free(stash);
		stash = joined;
	}
	free(buf);
	return (stash);
}

/*
 * Return one line per call and retain unread data between calls.
 * Invalid descriptors and non-positive BUFFER_SIZE values return NULL.
 * EOF also returns NULL after the final line has been consumed.
 */
char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (stash == NULL)
		stash = ft_strdup("");
	if (!stash)
		return (NULL);
	stash = read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	stash = trim_stash(stash);
	return (line);
}

/*
int	main(int argc, char **argv)
{
	int		fd;
	char	*line;

	if (argc < 2)
		return (1);
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		write(1, line, ft_strlen(line));
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
*/

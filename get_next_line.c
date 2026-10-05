/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoe <ymoe@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 20:19:12 by ymoe              #+#    #+#             */
/*   Updated: 2026/10/05 23:24:58 by ymoe             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	char	*line;
	size_t	len;

	len = 0;
	len = read_line(fd);
	line = malloc ((len + 1) * sizeof(char));
	if (!line)
		return (NULL);

}

static size_t	read_line(int fd, char )
{
	int		n;
	char	buf[BUFFER_SIZE + 1];
	char	*position;

	n = read(fd, buf, BUFFER_SIZE);
	while (n > 0)
	{
		buf[n] = '\0';
		// find \n
		position = ft_strchr(buf, '\n');
		// allocate the searched buffers

		// concat new buffers until \n.
		// free these after returning or starting for next line.
		n = read(fd, buf, BUFFER_SIZE);
	}
	if ( n <= 0)
		return (NULL);
}

static char *allocate()
{

}

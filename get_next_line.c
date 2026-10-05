/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoe <ymoe@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 20:19:12 by ymoe              #+#    #+#             */
/*   Updated: 2026/10/04 00:05:25 by ymoe             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char *get_next_line(int fd)
{
	int		n;
	char	buf[BUFFER_SIZE + 1];

	n = read(fd, buf, BUFFER_SIZE);
	buf[n] = '\0';
	while (n > 0)
	{
			// find \n
		n = read(fd, buf, BUFFER_SIZE);
	}


}

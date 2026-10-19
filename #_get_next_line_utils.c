/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   #_get_next_line_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoe <ymoe@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 21:58:19 by ymoe              #+#    #+#             */
/*   Updated: 2026/10/19 22:31:35 by ymoe             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "#_get_next_line.h"

/* Copy both strings into the already allocated destination buffer. */
static char	*join(char const *s1, char const *s2, char *joined)
{
	char const	*str1;
	char const	*str2;
	int			i;

	str1 = s1;
	str2 = s2;
	i = 0;
	while (*str1 != '\0')
	{
		joined[i] = *str1;
		i++;
		str1++;
	}
	while (*str2 != '\0')
	{
		joined[i] = *str2;
		i++;
		str2++;
	}
	joined[i] = '\0';
	return (joined);
}

/*
 * Allocate space for both strings and the final '\0'.
 * This helper grows the persistent stash after every read.
 */
char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*joined;
	size_t	len1;
	size_t	len2;
	size_t	total;

	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	total = len1 + len2;
	joined = malloc((total * sizeof(char)) + 1);
	if (joined == NULL)
		return (NULL);
	joined = join(s1, s2, joined);
	return (joined);
}

/*
 * Find a character without reading past '\0'.
 * get_next_line uses this to detect when a complete line is available.
 */
char	*ft_strchr(const char *s, char c)
{
	const char	*str;

	str = s;
	while (*str != '\0')
	{
		if (*str == c)
			return ((char *)str);
		str++;
	}
	return (NULL);
}

/* Count characters before the terminating '\0' for safe allocation sizes. */
size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len] != '\0')
		len++;
	return (len);
}

/*
 * Duplicate a string into caller-owned memory.
 * Used for the initial stash and for the unread remainder after a newline.
 */
char	*ft_strdup(const char *s1)
{
	char		*ptr;
	size_t		len;
	size_t		i;

	len = ft_strlen(s1);
	i = 0;
	ptr = malloc((len * sizeof(char)) + 1);
	if (ptr == NULL)
		return (NULL);
	while (i < len)
	{
		ptr[i] = s1[i];
		i++;
	}
	ptr[i] = '\0';
	return (ptr);
}

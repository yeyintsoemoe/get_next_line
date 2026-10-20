/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoe <ymoe@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 17:55:04 by ymoe              #+#    #+#             */
/*   Updated: 2026/10/20 17:55:05 by ymoe             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strdup(const char *s1)
{
	char		*ptr;
	size_t		len;
	size_t		i;

	if (!s1)
		return (NULL);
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

char	*ft_strchr(const char *s, int c)
{
	const char			*str;
	unsigned char		a;

	if (!s)
		return (NULL);
	str = s;
	a = c;
	while (*str != '\0')
	{
		if (*(unsigned char *)str == a)
			return ((char *)str);
		str++;
	}
	if (a == '\0')
		return ((char *)str);
	return (NULL);
}

size_t	ft_strlen(const char *str)
{
	int	count;

	if (!str)
		return (0);
	count = 0;
	while (str[count] != '\0')
	{
		count++;
	}
	return (count);
}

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

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*joined;
	size_t	len1;
	size_t	len2;
	size_t	total;

	if (!s1 || !s2)
		return (NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	total = len1 + len2;
	joined = malloc((total * sizeof(char)) + 1);
	if (joined == NULL)
		return (NULL);
	joined = join(s1, s2, joined);
	return (joined);
}

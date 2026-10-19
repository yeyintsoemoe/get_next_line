/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoe <ymoe@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 20:19:31 by ymoe              #+#    #+#             */
/*   Updated: 2026/10/19 17:41:42 by ymoe             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

/*
 * Use the tester's -D BUFFER_SIZE value when provided; otherwise use 1024.
 * This prevents a macro redefinition warning treated as an error by -Werror.
 */
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

# include <unistd.h>
# include <stdlib.h>

char	*get_next_line(int fd);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strchr(const char *s, char c);
char	*ft_strdup(const char *s1);
size_t	ft_strlen(const char *s);

#endif

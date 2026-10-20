/* ************************************************************************** */
/*  STUDY COPY - detailed comments for learning. DO NOT SUBMIT THIS FILE.     */
/* ************************************************************************** */

#include "get_next_line.h"

/*
** join: static helper (only visible in this file) that does the copying.
** `joined` is already allocated by ft_strjoin; we just fill it in.
** Split out so ft_strjoin stays short enough for the Norm.
*/
static char	*join(char const *s1, char const *s2, char *joined)
{
	char const	*str1;
	char const	*str2;
	int			i;

	/* Walk with separate pointers so s1 and s2 keep pointing to their
	** starts (not strictly needed here, but keeps the intent clear). */
	str1 = s1;
	str2 = s2;
	/* i is the write position in `joined`. It keeps growing across BOTH
	** loops, so s2 lands right after the end of s1. */
	i = 0;
	/* Copy s1 character by character until its '\0'. */
	while (*str1 != '\0')
	{
		joined[i] = *str1;
		i++;
		str1++;
	}
	/* Copy s2 right after it. */
	while (*str2 != '\0')
	{
		joined[i] = *str2;
		i++;
		str2++;
	}
	/* Neither loop copies the '\0', so terminate the result ourselves. */
	joined[i] = '\0';
	return (joined);
}

/*
** ft_strjoin: returns a NEW string containing s1 followed by s2.
** It does NOT free s1 or s2: whoever called it owns them and must free
** them (read_to_stash frees the old stash right after calling this).
** Returns NULL if malloc fails.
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
	/* total characters + 1 for the final '\0'. */
	joined = malloc((total * sizeof(char)) + 1);
	if (joined == NULL)
		return (NULL);
	joined = join(s1, s2, joined);
	return (joined);
}

/*
** ft_strchr: returns a pointer to the first `c` in s, or NULL if absent.
** We only use it as a yes/no question: "is there a '\n' in the stash?"
** The pointer result is truthy when found and NULL (false) when not.
** Note: this version never searches for '\0' itself (unlike real strchr),
** which is fine because we only ever look for '\n'.
*/
char	*ft_strchr(const char *s, char c)
{
	const char	*str;

	str = s;
	/* Stop at '\0' so we never read past the end of the string. */
	while (*str != '\0')
	{
		if (*str == c)
			/* The cast drops the const, as the real strchr does. */
			return ((char *)str);
		str++;
	}
	return (NULL);
}

/*
** ft_strlen: number of characters before the '\0' (the '\0' isn't counted).
** Crashes on NULL, which is why get_next_line makes sure the stash is
** never NULL when it reaches the join.
*/
size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len] != '\0')
		len++;
	return (len);
}

/*
** ft_strdup: returns a NEW copy of s1 in heap memory the caller must free.
** Used for the initial empty stash (ft_strdup("")) and for the leftover
** text after a newline in trim_stash.
*/
char	*ft_strdup(const char *s1)
{
	char		*ptr;
	size_t		len;
	size_t		i;

	len = ft_strlen(s1);
	i = 0;
	/* len characters + 1 for the '\0'. For "" that's a 1-byte allocation,
	** which is why a leaked empty stash showed up as "1 bytes" in valgrind. */
	ptr = malloc((len * sizeof(char)) + 1);
	if (ptr == NULL)
		return (NULL);
	while (i < len)
	{
		ptr[i] = s1[i];
		i++;
	}
	/* Copy loop stops before the '\0', so add it. */
	ptr[i] = '\0';
	return (ptr);
}

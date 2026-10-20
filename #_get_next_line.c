/* ************************************************************************** */
/*  STUDY COPY - detailed comments for learning. DO NOT SUBMIT THIS FILE.     */
/*  (Inline comments inside functions can break the 42 Norm / 25-line limit.) */
/* ************************************************************************** */

#include "get_next_line.h"

/*
** THE BIG IDEA
** ------------
** read() gives us BUFFER_SIZE bytes at a time, which almost never lines up
** with where a line ends. So we keep a "stash": everything we've read from
** the file that we haven't handed back to the caller yet.
** The stash is `static`, so it survives between calls to get_next_line().
**
** Each call does three things:
**   1. read_to_stash : read until the stash contains a '\n' (or EOF)
**   2. extract_line  : copy everything up to and including the first '\n'
**   3. trim_stash    : throw away that line, keep what comes after it
**
** EXAMPLE: file = "ab\ncd", BUFFER_SIZE = 3
**   call 1: stash ""      -> read "ab\n" -> stash "ab\n"
**           line = "ab\n"  -> stash becomes "" (nothing after '\n')
**   call 2: stash ""      -> read "cd"   -> stash "cd" (no '\n' yet)
**                         -> read returns 0 (EOF), loop ends
**           line = "cd"    -> trim: no '\n' -> free stash, stash = NULL
**   call 3: stash NULL -> becomes "" -> read returns 0 -> extract_line
**           sees empty stash and returns NULL. We're done.
*/

/*
** extract_line: build the string we return to the caller.
** Does NOT modify the stash; it only copies from it.
*/
static char	*extract_line(char *stash)
{
	char	*line;
	size_t	len;
	size_t	i;

	/* Empty stash = nothing left to return. This is how we signal EOF:
	** returning NULL tells the caller "no more lines". */
	if (!stash || stash[0] == '\0')
		return (NULL);
	len = 0;
	/* Walk forward until we hit the end of the string or a newline.
	** Checking stash[len] first avoids reading past the '\0'. */
	while (stash[len] && stash[len] != '\n')
		len++;
	/* If we stopped on a '\n', count it too: the returned line must keep
	** its newline. If we stopped on '\0' instead, this is the last line
	** of a file with no trailing newline, so there's nothing to add. */
	if (stash[len] == '\n')
		len++;
	/* +1 for the terminating '\0' that C strings need. */
	line = malloc((len + 1) * sizeof(char));
	if (!line)
		return (NULL);
	i = 0;
	/* Copy exactly `len` characters (the newline included, if any). */
	while (i < len)
	{
		line[i] = stash[i];
		i++;
	}
	/* malloc doesn't zero memory, so we must terminate it ourselves. */
	line[i] = '\0';
	return (line);
}

/*
** trim_stash: keep only what comes AFTER the first '\n'.
** Takes ownership of `stash`: it frees it and returns a fresh string
** (or NULL), so the caller must do `stash = trim_stash(stash);`.
*/
static char	*trim_stash(char *stash)
{
	size_t	i;
	char	*remaining;

	if (stash == NULL)
		return (NULL);
	i = 0;
	/* Find the first newline (same scan as in extract_line). */
	while (stash[i] && stash[i] != '\n')
		i++;
	/* We stopped on '\0', not '\n': the line we just returned was the whole
	** stash (last line, no trailing newline). Nothing remains, so free the
	** stash and return NULL. Next call starts fresh. */
	if (stash[i] != '\n')
	{
		free(stash);
		return (NULL);
	}
	/* stash + i is the '\n'; stash + i + 1 is the first character AFTER it.
	** ft_strdup copies that tail into brand-new memory. If the '\n' was the
	** last character, the tail is "" (still a valid 1-byte string). */
	remaining = ft_strdup(stash + i + 1);
	/* The old stash still holds the line we already returned. Free it, or
	** we leak on every single call. */
	free(stash);
	return (remaining);
}

/*
** read_to_stash: keep calling read() and appending to the stash until it
** contains a '\n' or the file ends.
** Takes ownership of `stash` and returns the (possibly new) stash.
** Returns NULL on a read error or a malloc failure.
*/
static char	*read_to_stash(int fd, char *stash)
{
	char	*buf;
	char	*joined;
	ssize_t	bytes;

	/* Heap, not stack: BUFFER_SIZE can be 10000000, which would overflow
	** the stack (about 8 MB). +1 leaves room for a '\0'. */
	buf = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buf)
		return (NULL);
	/* Any value > 0 so the loop is allowed to start. It's overwritten by
	** the first read() before it's ever used for anything else. */
	bytes = 1;
	/* Loop condition, left to right:
	**  - stash:               becomes NULL if a join fails; stop then, so
	**                         we never call ft_strchr(NULL, ...)
	**  - !ft_strchr(...'\n'): stop as soon as a full line is in the stash.
	**                         Checked BEFORE the first read, because a
	**                         previous call may have left a full line behind
	**  - bytes > 0:           stop at EOF (0) */
	while ((stash && !ft_strchr(stash, '\n')) && bytes > 0)
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		/* -1 means read() failed. Free everything we own and report it. */
		if (bytes == -1)
		{
			free(buf);
			free(stash);
			return (NULL);
		}
		/* read() does not add a '\0'; we do, so buf is a valid C string.
		** At EOF bytes is 0, so buf becomes "" and the join below adds
		** nothing. That's why EOF needs no special branch. */
		buf[bytes] = '\0';
		/* ft_strjoin allocates a NEW string = stash + buf. It does not
		** free anything, so WE free the old stash right after. */
		joined = ft_strjoin(stash, buf);
		free(stash);
		/* If the join failed, joined is NULL and so is stash now; the
		** loop condition then ends the loop and we return NULL below. */
		stash = joined;
	}
	/* buf was only a temporary reading area; the data is in the stash. */
	free(buf);
	return (stash);
}

/*
** get_next_line: returns the next line from fd, or NULL at EOF / on error.
** The caller must free() every non-NULL line.
*/
char	*get_next_line(int fd)
{
	/* `static` = this variable is created once and keeps its value between
	** calls. That's how leftover data survives from one call to the next.
	** It starts as NULL (statics are zero-initialized). */
	static char	*stash;
	char		*line;

	/* Reject impossible input before allocating anything. */
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	/* First call (or the first call after EOF cleanup): start with an
	** empty string, so ft_strchr / ft_strjoin never see NULL. */
	if (stash == NULL)
		stash = ft_strdup("");
	if (!stash)
		return (NULL);
	/* Step 1: make sure the stash holds at least one full line (or the
	** last partial line). On error it frees the stash and returns NULL. */
	stash = read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	/* Step 2: copy the first line out. The stash is unchanged. */
	line = extract_line(stash);
	/* Step 3: drop that line from the stash and keep the rest for next
	** time. The old stash is freed inside trim_stash. */
	stash = trim_stash(stash);
	return (line);
}

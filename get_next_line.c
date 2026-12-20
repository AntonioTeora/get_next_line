/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 42                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 20:00 by 42                 #+#    #+#             */
/*   Updated: 2026/12/20 20:00 by 42                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*g_stash;

size_t	gnl_strlen(char *str);
char	*gnl_join(char *s1, char *s2);
char	*gnl_substr(char *str, size_t start, size_t len);

static char	*gnl_read_chunk(int fd, char *stash, char *buffer, ssize_t *size)
{
	*size = read(fd, buffer, BUFFER_SIZE);
	if (*size < 0)
	{
		free(stash);
		return (NULL);
	}
	if (*size == 0)
		return (stash);
	buffer[*size] = '\0';
	stash = gnl_join(stash, buffer);
	return (stash);
}

static char	*gnl_read(int fd, char *stash)
{
	char	*buffer;
	ssize_t	size;
	size_t	i;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
	{
		free(stash);
		return (NULL);
	}
	size = 1;
	while (size > 0)
	{
		i = 0;
		while (stash && stash[i] && stash[i] != '\n')
			i++;
		if (stash && stash[i] == '\n')
			break ;
		stash = gnl_read_chunk(fd, stash, buffer, &size);
		if (!stash)
			break ;
	}
	free(buffer);
	return (stash);
}

static char	*gnl_prepare_remaining(char **stash, char *line, size_t len)
{
	char	*remaining;
	size_t	total;

	total = gnl_strlen(*stash);
	remaining = NULL;
	if (total > len)
		remaining = gnl_substr(*stash, len, total - len);
	if (total > len && !remaining)
	{
		free(line);
		free(*stash);
		*stash = NULL;
		return (NULL);
	}
	return (remaining);
}

static char	*gnl_extract(char **stash)
{
	char	*line;
	char	*remaining;
	size_t	len;

	len = 0;
	while ((*stash)[len] && (*stash)[len] != '\n')
		len++;
	if ((*stash)[len] == '\n')
		len++;
	line = gnl_substr(*stash, 0, len);
	if (!line)
	{
		free(*stash);
		*stash = NULL;
		return (NULL);
	}
	remaining = gnl_prepare_remaining(stash, line, len);
	if (!*stash)
		return (NULL);
	free(*stash);
	*stash = remaining;
	return (line);
}

char	*get_next_line(int fd)
{
	char	*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	g_stash = gnl_read(fd, g_stash);
	if (!g_stash)
		return (NULL);
	line = gnl_extract(&g_stash);
	return (line);
}

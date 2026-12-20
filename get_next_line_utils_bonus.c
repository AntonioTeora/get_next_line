/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 42                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 20:00 by 42                 #+#    #+#             */
/*   Updated: 2026/12/20 20:00 by 42                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	gnl_strlen_bonus(char *str)
{
	size_t	i;

	i = 0;
	while (str && str[i])
		i++;
	return (i);
}

char	*gnl_join_bonus(char *s1, char *s2)
{
	char	*joined;
	size_t	i;
	size_t	j;

	i = gnl_strlen_bonus(s1);
	j = gnl_strlen_bonus(s2);
	joined = malloc(i + j + 1);
	if (!joined)
	{
		free(s1);
		return (NULL);
	}
	i = 0;
	j = 0;
	while (s1 && s1[i])
		joined[j++] = s1[i++];
	i = 0;
	while (s2 && s2[i])
		joined[j++] = s2[i++];
	joined[j] = '\0';
	free(s1);
	return (joined);
}

char	*gnl_substr_bonus(char *str, size_t start, size_t len)
{
	char	*sub;
	size_t	i;

	if (!str || start > gnl_strlen_bonus(str))
		return (NULL);
	sub = malloc(len + 1);
	if (!sub)
		return (NULL);
	i = 0;
	while (i < len && str[start + i])
	{
		sub[i] = str[start + i];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}

char	*gnl_read_chunk_bonus(int fd, char *stash, char *buffer, ssize_t *size)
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
	stash = gnl_join_bonus(stash, buffer);
	return (stash);
}

char	*gnl_read_bonus(int fd, char *stash)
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
		stash = gnl_read_chunk_bonus(fd, stash, buffer, &size);
		if (!stash)
			break ;
	}
	free(buffer);
	return (stash);
}

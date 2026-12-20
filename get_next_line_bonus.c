/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: 42                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 20:00 by 42                 #+#    #+#             */
/*   Updated: 2026/12/20 20:00 by 42                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static t_gnl_node	*g_nodes;

size_t	gnl_strlen_bonus(char *str);
char	*gnl_join_bonus(char *s1, char *s2);
char	*gnl_substr_bonus(char *str, size_t start, size_t len);
char	*gnl_read_bonus(int fd, char *stash);

static t_gnl_node	*gnl_get_node(int fd)
{
	t_gnl_node	*node;

	node = g_nodes;
	while (node)
	{
		if (node->fd == fd)
			return (node);
		node = node->next;
	}
	node = malloc(sizeof(*node));
	if (!node)
		return (NULL);
	node->fd = fd;
	node->stash = NULL;
	node->next = g_nodes;
	g_nodes = node;
	return (node);
}

static void	gnl_remove_node(int fd)
{
	t_gnl_node	*node;
	t_gnl_node	*previous;

	node = g_nodes;
	previous = NULL;
	while (node)
	{
		if (node->fd == fd)
		{
			if (previous)
				previous->next = node->next;
			else
				g_nodes = node->next;
			free(node->stash);
			free(node);
			return ;
		}
		previous = node;
		node = node->next;
	}
}

static char	*gnl_prepare_remaining_bonus(char **stash, char *line, size_t len)
{
	char	*remaining;
	size_t	total;

	total = gnl_strlen_bonus(*stash);
	remaining = NULL;
	if (total > len)
		remaining = gnl_substr_bonus(*stash, len, total - len);
	if (total > len && !remaining)
	{
		free(line);
		free(*stash);
		*stash = NULL;
		return (NULL);
	}
	return (remaining);
}

static char	*gnl_extract_bonus(char **stash)
{
	char	*line;
	char	*remaining;
	size_t	len;

	len = 0;
	while ((*stash)[len] && (*stash)[len] != '\n')
		len++;
	if ((*stash)[len] == '\n')
		len++;
	line = gnl_substr_bonus(*stash, 0, len);
	if (!line)
	{
		free(*stash);
		*stash = NULL;
		return (NULL);
	}
	remaining = gnl_prepare_remaining_bonus(stash, line, len);
	if (!*stash)
		return (NULL);
	free(*stash);
	*stash = remaining;
	return (line);
}

char	*get_next_line_bonus(int fd)
{
	t_gnl_node	*node;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	node = gnl_get_node(fd);
	if (!node)
		return (NULL);
	node->stash = gnl_read_bonus(fd, node->stash);
	if (!node->stash)
	{
		gnl_remove_node(fd);
		return (NULL);
	}
	line = gnl_extract_bonus(&node->stash);
	if (!line)
	{
		gnl_remove_node(fd);
		return (NULL);
	}
	if (!node->stash)
		gnl_remove_node(fd);
	return (line);
}
